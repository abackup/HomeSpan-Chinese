# HomeSpan 看门狗定时器

ESP32 操作系统支持基于任务的看门狗定时器（TWDT），用于检查订阅任务看门狗的任务（或选定的任意代码段）是否定期运行。  如果没有，经过预先设定的时间后，设备会自动重启。

通常只有后台 IDLE（空闲）进程订阅 TWDT，但 Arduino-ESP32 库默认不会为单核芯片（ESP32-S2、C3 和 C6）启用 IDLE 任务看门狗；对于双核芯片（ESP32 和 ESP32-S3），仅启用与 Core-0 关联的 IDLE 任务看门狗。  Arduino-ESP32 库默认将 TWDT 超时时间设置为 5 秒。

在这些默认设置下，如果你的程序挂起或陷入无限循环，设备将一直卡死，直到你手动复位或重新上电。

幸运的是，可以向 TWDT 添加可选的看门狗，专门检查所有必要的 HomeSpan 任务和函数是否按预期运行。  为此，只需在程序 `setup()` 部分的开头附近调用 homeSpan 方法 `enableWatchdog(uint16_t nSeconds)`。   启用后，如果 HomeSpan 看门狗未被复位，TWDT 将在 *nSeconds* 秒后超时并自动重启设备。  HomeSpan 会在执行到 HomeSpan `poll()` 函数的末尾时自动复位其看门狗。  只要每隔 *nSeconds* 秒内都能执行到 `poll()` 函数末尾，TWDT 就不会触发。  但如果 `poll()` 函数挂起，或者其他进程阻止了 `poll()` 函数的调用，TWDT 将在 *nSeconds* 秒后触发，使设备重启。

将 *nSeconds* 设置为足够长的时间，以便完成整个初始化过程（例如 10-20 秒），即可确保任何 HomeSpan 进程陷入无限循环时，设备都会自行重启。  与 OTA 回滚功能配合使用时尤其有用，可以配置为通过 OTA 上传新程序后，如果程序在启动时挂起，设备将在短时间内重启并回滚至此前可正常运行的程序版本。  如何启用回滚，请参阅 [HomeSpan OTA](OTA.md) 页面。

如果因任何原因需要在 HomeSpan 框架内执行某项功能，导致 `poll()` 任务在较长时间（即超过 *nSeconds*）内不能运行，可以调用 `homeSpan.disableWatchdog()` 临时禁用 HomeSpan 看门狗，以防止重启。  然后，在该功能执行完成后，再次调用 `homeSpan.enableWatchdog(nSeconds)` 重新启用 HomeSpan 看门狗即可。  关于 `enableWatchdog()` 和 `disableWatchdog()` 方法的详细说明，请参阅 [HomeSpan API 参考](Reference.md)。

### 实现说明

* 在内部，HomeSpan 在 `poll()` 函数末尾调用 homeSpan 的 `resetWatchdog()` 方法来复位其看门狗。  HomeSpan 还会在任何设计上会暂时阻塞 `poll()` 函数的其他 HomeSpan 函数末尾嵌入对 `resetWatchdog()` 的调用，例如 HomeSpan 正在等待你将 WiFi 凭据输入串口监视器时、使用控制按钮让 HomeSpan 进入命令模式时，或启动 HomeSpan 设置接入点时。  这些额外嵌入的 `resetWatchdog()` 调用确保 TWDT 不会在这些其他函数运行期间触发，但如果这些函数本身挂起，TWDT 确实会触发并重启设备。
  
* `resetWatchdog()` 方法有两个作用：复位 HomeSpan 看门狗（如果已启用），以及调用 `vTaskDelay(1)`（无论 HomeSpan 看门狗是否已启用）。  调用 `vTaskDelay` 可让 HomeSpan 让出 CPU 1 ms，使其他具有相同或较低优先级的独立任务（例如 IDLE 任务）有机会运行。

* homeSpan 的 `resetWatchdog()` 方法是公共方法，需要时可以在程序中自行调用。  例如，如果程序通过在 Arduino 主 `loop()` 中调用 `homeSpan.poll()` 来运行 HomeSpan 的 `poll()` 函数，并且你在 `loop()` 中添加了运行时间超过 *nSeconds* 秒的代码，那么应该在运行该代码之前调用 `homeSpan.disableWatchdog()`，或者在长时间运行的代码中反复调用 `resetWatchdog()`，调用位置应是只有在代码正常运行时才能到达、代码挂起时无法到达的位置。  这样就可以让 TWDT 监控长时间运行的代码，并在其挂起时触发重启。

* 如果程序不是从 Arduino `loop()` 内调用 `homeSpan.poll()`，而是在 Arduino `setup()` 函数末尾调用 `homeSpan.autoPoll()`，从而在独立运行的任务中启动 HomeSpan 轮询，那么 HomeSpan 轮询任务不会受到任何添加到 Arduino `loop()` 中的代码延迟的影响。

* 不过，即使使用 `homeSpan.autoPoll()` 让 HomeSpan 轮询运行于其自己的任务中，也仍需确保不会在 Arduino `setup()` 函数中添加长时间运行的代码，导致从调用 `homeSpan.enableWatchdog(nSeconds)` 起至首次启动轮询的时间超过 *nSeconds* 秒。  如果确实在 Arduino `setup()` 函数中添加了需要很长时间运行的初始化代码，可以等这些代码完成后再调用 `enableWatchdog(nSeconds)`；更好的方法是仍然在 Arduino `setup()` 函数开头调用 `enableWatchdog(nSeconds)`，然后在长时间运行的代码内定期调用 `resetWatchdog()`。  这样可确保代码挂起时，HomeSpan 看门狗将在 *nSeconds* 秒后触发重启。

* 请注意，为避免触发 HomeSpan 看门狗，HomeSpan `poll()` 函数需要在每个 *nSeconds* 秒的时间间隔内执行到其**末尾**。  这意味着必须确保 `poll()` 函数不会因运行用于实现 HomeSpan 服务结构体（例如 SpanService 构造函数、`update()`、`button()` 和 `loop()` 方法等）的任何代码，或用于实现 HomeSpan 回调函数的任何代码而延迟。  与上述情况类似，如果确实需要向服务结构体或回调函数添加运行时间较长的代码，请务必在代码中定期调用 `homeSpan.resetWatchdog()`，以便受到 HomeSpan 看门狗的适当保护。

* 启用 HomeSpan 看门狗仅能在看门狗未复位时，通过在 *nSeconds* 秒后触发重启，防止*你的程序*无限期挂起。  但是，如果程序包含不会触发看门狗的长时间延迟，HomeSpan 看门狗并不会创建任何形式的“心跳”以保持与 HomeKit 或“家庭”App 的连接。  这意味着即使启用了 HomeSpan 看门狗保护，阻止 HomeSpan `poll()` 函数及时运行的延迟仍将导致 HomeKit 在“家庭”App 中显示令人头疼的“无响应”消息。

* HomeSpan 看门狗作为 ESP32 的*任务*看门狗定时器的一部分实现，它与各种操作系统功能所用的 ESP32 *中断*看门狗定时器（IWDT）完全独立。

---

[↩️](../README.md#resources) 返回欢迎页面
