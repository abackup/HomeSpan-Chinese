# HomeSpan API 参考

在 Arduino 程序中包含 *HomeSpan.h* 即可使用 HomeSpan 库，如下所示：

```C++
#include "HomeSpan.h"
```

## *homeSpan*

运行时，HomeSpan 将创建名为 `homeSpan`（类型为 *class Span*）的全局**对象**，支持以下方法：

* `void begin(Category catID, const char *displayName, const char *hostNameBase, const char *modelName)` 
  * 初始化 HomeSpan
  * **必须**在每个程序的开头、调用其他 HomeSpan 函数之前调用。通常位于 Arduino 的 `setup()` 方法顶部附近，但应在 `Serial.begin()` **之后**，以便将初始化诊断信息输出到串口监视器
  * 所有参数均为**可选**
    * *catID* - HomeSpan 为与 HomeKit 配对而广播的 HAP 类别。默认值为 Category::Lighting。完整列表见 [HomeSpan 配件类别](Categories.md)
    * *displayName* - HomeSpan 广播的 MDNS 显示名称。默认值为 "HomeSpan Server"
    * *hostNameBase* - HomeSpan 广播的完整 MDNS 主机名为 *hostNameBase-DeviceID*.local，其中 DeviceID 是 HomeSpan 自动生成的唯一 6 字节代码。默认值为 "HomeSpan"
    * *modelName* - HomeSpan 为与 HomeKit 配对而广播的 HAP 型号名称。默认值为 "HomeSpan-ESP32"
  * 示例：`homeSpan.begin(Category::Fans, "Living Room Ceiling Fan");`

 * `void poll()`
   * 检查 HAP 请求、本地命令和设备活动
   * **必须**在每个程序中反复调用，通常位于 Arduino 的 `loop()` 方法顶部（*除非*改用下文所述的 `autoPoll()`）

---

以下**可选**的 `homeSpan` 方法可以覆盖 `begin()` 中使用的各种 HomeSpan 初始化参数，因此**应当**在 `begin()` 之前调用，以使其生效。
返回类型为 `Span&` 的方法会返回 `homeSpan` 自身的引用，因此可以链式调用（例如 `homeSpan.setControlPin(21).setStatusPin(13);`）。如果*未*调用某个方法，HomeSpan 将使用下文所示的默认参数：

* `Span& setControlPin(uint8_t pin, triggerType=PushButton::TRIGGER_ON_LOW)`
  * 设置 ESP32 用作 HomeSpan 控制按钮的 *pin* 引脚
  * 如果未调用此方法，HomeSpan 将认为没有控制按钮
  * 可选的第二个参数 *triggerType* 用于配置控制按钮，具体如下：
    * `PushButton::TRIGGER_ON_LOW` - 当 *pin* 被驱动为 LOW 时触发
      * 适用于将 *pin* 连接到 GROUND 的按钮（未指定 *triggerType* 时的默认设置）
    * `PushButton::TRIGGER_ON_HIGH` - 当 *pin* 被驱动为 HIGH 时触发
      * 适用于将 *pin* 连接到 VCC（通常为 3.3V）的按钮
    * `PushButton::TRIGGER_ON_TOUCH` - 使用设备的触摸传感外设在 *pin* 被触摸时触发
      * ESP32-C3 不支持
  * 或者，可以将 *triggerType* 设置为任何形式为 `boolean(int arg)` 的用户自定义函数，以将任意设备用作控制按钮。详情见下文 **SpanButton**

* `Span& setControlTimes(uint32_t comTime, uint32_t resTime)`
  * 允许用户覆盖 HomeSpan 控制按钮的默认长按时间，如下所示：
    * *comTime* - 触发 HomeSpan 进入或退出设备命令模式所需的长按时间（毫秒）
    * *resTime* - 触发恢复出厂设置所需的长按时间（毫秒）
  * HomeSpan 的默认设置要求长按控制按钮 3000ms 才能进入/退出设备命令模式，长按 10000ms 才能触发恢复出厂设置
  * 如果指定的 *resTime* 不大于 *comTime*，HomeSpan 将忽略该请求

* `int getControlPin()`
   * 返回 `setControlPin(pin)` 所设置的 HomeSpan 控制按钮引脚编号，未设置引脚时返回 -1

* `Span& setStatusPin(uint8_t pin)`
  * 设置 ESP32 用作 HomeSpan 状态 LED 的 *pin* 引脚
  * 假定普通 LED 将连接到 *pin*
  * 如果既未调用此方法，也未调用任何等效方法，HomeSpan 将认为没有状态 LED
  
* `Span& setStatusPixel(uint8_t pin, float h=0, float s=100, float v=100)`
  * 设置 ESP32 用作 HomeSpan 状态 LED 的 *pin* 引脚
  * 此方法是上述 `setStatusPin()` 的*替代*方法
  * 假定 RGB NeoPixel（或等效设备）将连接到 *pin*
  * 非常适合内置 NeoPixel LED 的 ESP32 开发板，也可以添加外部 NeoPixel
  * 用户可以选择提供以下 HSV 值，指定 HomeSpan 使用 NeoPixel 时的颜色：
    * h = 色相，范围 0-360
    * s = 饱和度百分比，范围 0-100
    * v = 亮度百分比，范围 0-100
  * 未指定时默认使用*红色*
  * 示例：`homeSpan.setStatusPixel(8,120,100,20)` 使用连接至引脚 8 的 NeoPixel，将状态 LED 设置为浅绿色 
  * 如果既未调用此方法，也未调用任何等效方法，HomeSpan 将认为没有状态 LED

* `Span& setStatusDevice(Blinkable *sDev)`
  * 将状态 LED 设置为用户指定的 Blinkable 设备 *sDev*
  * 此方法是上述 `setStatusPin()` 或 `setStatusPixel()` 的*替代*方法
  * 有关创建通用 Blinkable 设备的详细信息，见 [Blinkable](Blinkable.md)
  * 适用于将连接到引脚扩展器或其他专用驱动器的 LED 用作状态 LED 的情况
  * 如果既未调用此方法，也未调用任何等效方法，HomeSpan 将认为没有状态 LED

* `Span& setStatusAutoOff(uint16_t duration)`
  * 将状态 LED 设置为在 *duration* 秒后自动关闭
  * 每当 HomeSpan 启用新的闪烁模式时，状态 LED 将自动开启，并重置持续时间计时器
  * 如果 *duration* 设为零，则禁用自动关闭功能（状态 LED 将一直保持开启）
  
* `int getStatusPin()`
   * 返回 `setStatusPin(pin)` 所设置的状态 LED 引脚编号，未设置引脚时返回 -1

* `Span& setApSSID(const char *ssid)`
  * 设置 HomeSpan 设置接入点的 SSID（网络名称）（默认值="HomeSpan-Setup"）
  
* `Span& setApPassword(const char *pwd)`
  * 设置 HomeSpan 设置接入点的密码（默认值="homespan"）
  
* `Span& setApTimeout(uint16_t nSec)`
  * 设置 HomeSpan 设置接入点激活后超时关闭前的持续时间（秒）（默认值=300 秒）
  
* `Span& setCommandTimeout(uint16_t nSec)`
  * 设置 HomeSpan 最终用户命令模式激活后超时退出前的持续时间（秒）（默认值=120 秒）
  
* `Span& setLogLevel(int level)`
  * 设置诊断消息的日志级别，其中：
    * 0 = HomeSpan 顶层状态消息，以及用户在程序中指定的任何 `LOG0()` 消息（默认）
    * 1 = 所有 HomeSpan 状态消息，以及用户在程序中指定的任何 `LOG1()` 消息
    * 2 = 所有 HomeSpan 状态消息、所有进出 HomeSpan 设备的 HAP 通信数据包，以及用户在程序中指定的所有 `LOG1()` 和 `LOG2()` 消息
    * -1 = 抑制所有 HomeSpan 状态消息，包括用户在程序中指定的所有 `LOG0()`、`LOG1()` 和 `LOG2()` 消息，从而将串口释放用于其他用途
  * 日志级别设置不会影响程序中可能使用的任何 `Serial.print()` 或 `Serial.printf()` 语句。如果希望通过设置 HomeSpan 日志级别控制输出，请使用某个 `LOG()` 宏代替 `Serial.print()` 或 `Serial.printf()`
  * 日志级别设置不会影响 ESP32 操作系统本身输出的任何 ESP32 诊断消息。要抑制这些消息，请确保编译程序时将 Arduino IDE 的 Tools 菜单中的 *Core Debug Level* 设置为 "None"
  * 注意，也可以在运行时通过 [HomeSpan CLI](CLI.md) 使用 'L' 命令更改日志级别
  * 完整详情见 [消息日志](Logging.md)

* `int getLogLevel()`
  * 返回 `setLogLevel(level)` 所设置的当前日志级别
  
* `Span& setPortNum(uint16_t port)`
  * 设置 HomeKit 和 HomeSpan 之间进行通信的 TCP 端口号（默认值=80）
  
* `Span& setHostNameSuffix(const char *suffix)`
  * 设置 HomeSpan 添加到 *hostNameBase* 以创建完整 hostName 的后缀
  * 如果未指定，HomeSpan 默认添加连字符 "-"，后接 HomeSpan 设备的 6 字节配件 ID
  * 允许将 *suffix* 设置为空字符串 ""
  * 示例：`homeSpan.begin(Category::Fans, "Living Room Ceiling Fan", "LivingRoomFan");` 将产生形如 *LivingRoomFan-A1B2C3D4E5F6.local* 的默认 *hostName*。调用 `homeSpan.setHostNameSuffix("v2")`，且在 `homeSpan.begin()` 之前执行，将得到 *hostName* 为 *LivingRoomFanv2.local*
  
* `Span& setQRID(const char *id)`
  * 将用于通过 [二维码](QRCodes.md) 为设备配对的设置 ID 从 HomeSpan 默认值改为 *id*
  * HomeSpan 默认值为 "HSPN"，除非通过 [HomeSpan CLI](CLI.md) 使用 'Q' 命令对设备进行永久更改
  * *id* 必须恰好为 4 个字母数字字符（0-9、A-Z 和 a-z）。否则将静默忽略更改设置 ID 的请求，改用默认值
  
---

以下**可选**的 `homeSpan` 方法可启用其他功能，并进一步自定义 HomeSpan 环境。除非另有说明，**应当**在 `begin()` 之前调用，以使其生效：

* `int enableOTA(boolean auth=true, boolean safeLoad=true)`
  * 启用 HomeSpan 设备的 [无线（OTA）更新](OTA.md)，否则该功能处于禁用状态
  * HomeSpan OTA 需要授权密码，除非指定 *auth* 且将其设置为 *false*
  * 新 HomeSpan 设备的默认 OTA 密码为 "homespan-ota"
  * 可以通过 [HomeSpan CLI](CLI.md) 使用 'O' 命令更改
  * 请注意，启用 OTA 会使 HAP 控制器连接数减少 1
  * OTA 安全加载功能默认启用，除非指定第二个参数并设为 *false*。HomeSpan OTA 安全加载会检查上传到现有 HomeSpan 设备的程序是否也是 HomeSpan 程序，并且是否启用了 OTA。详情见 [HomeSpan OTA 安全加载](OTA.md#ota-safe-load)
  * 如果成功启用 OTA，则返回 0，否则返回 -1 并将错误报告至串口监视器

* `int enableOTA(const char *pwd, boolean safeLoad=true)`
  * `enableOTA()` 的另一种形式，允许通过程序将 OTA 密码更改为指定的明文 *pwd*，其长度必须在 1 到 32 个字符之间
  * 指定的明文密码会自动转换为 SHA256 哈希值（默认），或 MD5 哈希值（适用于运行 Arduino-ESP32 Core 版本*早于* 3.3.2 的旧版系统），供程序的 OTA 上传使用 
  * 此命令使 HomeSpan 忽略之前使用 'O' 命令保存的哈希密码，但不会以其他方式更改它 
  * 除了将 *pwd* 设置为所需的明文 OTA 密码，也可以按下述方式以预先计算的哈希格式指定密码：
    * 如果 pwd 以 "0x" 开头，后面恰好有 64 个十六进制数字，HomeSpan 将其解释为 SHA256 哈希值
    * 如果 pwd 以 "0x" 开头，后面恰好有 32 个十六进制数字，HomeSpan 将其解释为 MD5 哈希值
  * 运行 Arduino-ESP32 Core 3.3.2 或更高版本的设备使用 SHA256，较早版本采用 MD5 
  * 如果成功启用 OTA，此命令返回 0，否则返回 -1 并将错误报告至串口监视器

* `void markSketchOK()`
  * 将当前运行分区的 OTA 状态标记为 *VALID*
  * 启用 HomeSpan OTA 回滚机制后，必须在程序中调用，以避免设备下次重启时引导加载程序自动回滚到程序的旧版本
  * 要启用 HomeSpan OTA 回滚机制，请将 `#include "SpanRollback.h"` 添加到程序顶部
  * 详情见 [HomeSpan OTA 回滚](OTA.md#ota-rollback) 

* `Span& enableAutoStartAP()`
  * 如果启动时**未**找到 WiFi 凭据，则自动启动 WiFi 接入点
  * 要使 `setApTimeout()` 等更改 HomeSpan 接入点行为的方法生效，必须在调用 `enableAutoStartAP()` 之前调用  
  
* `Span& setApFunction(void (*func)())`
  * 将 HomeSpan 内置的 WiFi 接入点替换为用户自定义函数 *func*
  * *func* 的类型必须为 *void*，且不带参数
  * 每当接入点启动时，都将调用 *func* 代替 HomeSpan 内置的 WiFi 接入点：
    * 通过 CLI 输入 'A'，或
    * 通过控制按钮选择命令模式选项 3，或
    * 如果设置了 `enableAutoStartAP()` 且没有保存 WiFi 凭据，则在启动时自动运行
  * 确定所需网络的 SSID 和密码后，*func* 必须调用 `setWifiCredentials()` 来保存并使用这些值
  * 建议 *func* 使用 `ESP.restart()` 重启设备并结束。重启后 HomeSpan 会使用刚保存的 SSID 和密码
  
* `Span& setWifiCredentials(const char *ssid, const char *pwd)`
  * 设置 HomeSpan 将连接的 WiFi 网络的 SSID（*ssid*）和密码（*pwd*）
  * *ssid* 和 *pwd* 将自动保存在 HomeSpan 的非易失性存储（NVS）中，以便设备重启时读取
  * 注意，如果保存的值超出允许字符数上限（ssid=32；pwd=64），则会被截断
  * :warning: 安全警告：此函数旨在允许高级用户通过 `setApFunction(func)` 指定的自定义接入点函数*动态*设置设备的 WiFi 凭据。不建议使用此函数将 WiFi SSID 和密码直接硬编码在程序中。应使用 HomeSpan 提供的更安全的方法，例如在 CLI 中输入 'W' 或启动 HomeSpan 接入点，设置 WiFi 凭据，而无需将其硬编码在程序中

* `Span& setConnectionTimes(uint16_t minTime, uint16_t maxTime, uint8_t nSteps)`
  * 覆盖 HomeSpan 尝试连接 WiFi 网络时默认的逐步增加等待时间的循环模式，其中：
    * *minTime* - HomeSpan 首次尝试连接 WiFi 网络时的最短等待时间（秒）
    * *maxTime* - 首次连接失败后，HomeSpan 在后续连接尝试中的最长等待时间（秒）
    * *nSteps* - HomeSpan 在每次重新尝试连接时，在 *minTime* 和 *maxTime* 之间设置逐步增加的中间等待时间的步数
  * 示例：`homeSpan.setConnectionTimes(5,60,3);` 会让 HomeSpan 首次尝试连接 WiFi 网络时等待 5 秒，随后 3 次尝试分别等待 11、26 和最后的 60 秒。如果 HomeSpan 仍未连接，则不断重复此模式
  * 如果 *minTime* 或 *nSteps* 设为零，或者 *maxTime* 不严格大于 *minTime*，HomeSpan 将忽略该请求，并向串口监视器报告警告消息
  * 注意，这是一个可选方法。若未调用，HomeSpan 使用默认参数 {5,60,5}，连接尝试之间的等待时间依次为 5、8、14、22、36 和 60 秒

* `Span& setWifiBegin(void (*func)(const char *ssid, const char *pwd))`
  * 设置一个**替代**的用户自定义函数 *func*，使 HomeSpan 在使用指定凭据 SSID=*ssid* 和密码=*pwd* 尝试连接 WiFi 网络时调用该函数，**而不是**按默认行为仅调用 `WiFi.begin(ssid, pwd)`
  * 提供定义替代函数 *func* 的能力，以便用户使用其他类型的调用来建立 WiFi 连接（例如连接企业网络），或在连接建立时调用其他功能（例如更改 WiFi 功率）
  * 注意，每当 HomeSpan 尝试连接 WiFi 网络时都会调用 *func*，包括反复等待期间以及断开连接后的重连
  * 函数 *func* 的类型必须为 *void*，且接受两个参数，HomeSpan 将向其传递以前保存为 HomeSpan WiFi 凭据的 SSID 和密码，或通过上述 `setWifiCredentials()` 在程序中明确设置的值
    * *func* 不一定要使用这些信息，但必须能够接收数据
  * 示例：`homeSpan.setWifiBegin(myWifi)`（其中 *myWifi* 定义如下）可解决某些 ESP32 开发板的问题：除非在调用 `WiFi.begin()` 后立即将 WiFi 无线电功率调低，否则无法连接 WiFi 网络：

```C++
 void myWifi(const char *ssid, const char *pwd){
   WiFi.begin(ssid,pwd);                 // don't forget to call WiFi.begin(), if still needed, in your alternative function
   WiFi.setTxPower(WIFI_POWER_8_5dBm);   // set power immediately after as required for some ESP32 boards
}
```

* `Span& enableWiFiRescan(uint16_t iTime=1, uint16_t pTime=0, int thresh=3)`
  * 当配置 HomeSpan 连接由多个接入点广播的 WiFi SSID（例如网状网络）时，HomeSpan 会连接该 SSID 下 RSSI 信号最强的接入点
  * 连接后，HomeSpan 将一直“附着”于该特定接入点，除非失去整个网络的连接，或被有意断开。此时它会尝试再次连接广播原 SSID 的最强接入点
  * 调用 `enableWiFiRescan()` 后，HomeSpan 可在正常运行期间在后台定期重新扫描所有具有原 SSID 的接入点，并在找到 RSSI 信号更强的接入点时自动断开并重新连接，从而进一步优化 WiFi 连接，其中：
    * *iTime* - HomeSpan 首次连接接入点后到重新扫描检查是否存在更强接入点的等待时间（分钟）
    * *pTime* - HomeSpan 首次扫描后到执行后续重新扫描前的等待时间
    * *thresh* - 新扫描到的接入点信号强度必须高于 HomeSpan 当前连接的接入点的阈值差（RSSI 单位），才能触发断开/重新连接。这可以防止 HomeSpan 在 RSSI 强度非常接近的两个接入点间来回切换
  * 示例：`homeSpan.enableWiFiRescan(2, 5, 3)` 使 HomeSpan 在首次连接 2 分钟后重新扫描所有接入点，随后每 5 分钟扫描一次；如果任意一次重新扫描发现另一个接入点的 RSSI 信号比当前接入点强 3 个单位或更多，则断开当前接入点并连接更强的接入点
  * HomeSpan 默认不执行任何后台重新扫描，除非通过在程序中调用 `homeSpan.enableWiFiRescan()` 显式启用
    * 如果 *iTime* 设为零，则禁用重新扫描
    * 如果 *iTime* 大于零，但 *pTime* 设为零，则只在连接后 *iTime* 分钟进行一次重新扫描，此后不再扫描

* `Span& addBssidName(String bssid, string name)`
  * 为任意 WiFi 接入点创建易于识别的显示名称，HomeSpan 可在需要时（在串口监视器和 Web 日志中）连同 BSSID 一起显示该名称，其中：
    * *bssid* - 接入点的 6 字节 BSSID MAC 地址，格式为 "XX:XX:XX:XX:XX:XX"
    * *name* - 接入点的易于识别的显示名称
  * 当 HomeSpan 连接到包含多个共享相同 SSID 的接入点的网状 WiFi 网络，并且希望跟踪当前使用哪个接入点而无需记住每个接入点的 BSSID 时，此功能尤其有用
  * 示例：`homeSpan.addBssidName("3A:98:B5:EF:BF:69","Kitchen").addBssidName("3A:98:B5:DB:54:86","Basement");` 分别为 BSSID 为 "3A:98:B5:EF:BF:69" 和 "3A:98:B5:DB:54:86" 的接入点创建显示名称 "Kitchen" 和 "Basement"

* `Span& setVerboseWifiReconnect(bool verbose)`
  * 尝试连接 WiFi 时，HomeSpan 通常会将 "Trying to connect to..." 消息记录到串口监视器和 Web 日志
  * 将 *verbose* 设为 *false* 调用此方法可抑制这些消息
  * 再次调用此方法并将 *verbose* 设为 *true* 可重新启用这些消息（默认行为）

* `Span& setConnectionCallback(void (*func)(int count))`
  * 设置一个可选的用户自定义回调函数 *func*，每次建立 WiFi 或以太网连接，或断开后重新建立连接时，HomeSpan 都会调用它。函数 *func* 必须为 *void* 类型，接受一个 *int* 参数 *count*，HomeSpan 会向其中传递建立或重新建立 WiFi 或以太网连接的次数（即首次连接时 *count*=1；第一次断开后重连时 *count*=2，依此类推）
  * 注意，HomeSpan 在从路由器获取到 IP 地址后即认为连接已建立。如果启用了 IPv6，HomeSpan 通常会在几秒内从路由器收到多个 IP 地址。HomeSpan 仅在收到*第一个* IP 地址时调用一次 *func*（无论是 IPv4 还是 IPv6）。在收到路由器可能发送的其他 IP 地址时*不会*调用 *func*
  * 有关 HomeSpan 对 IPv4 和 IPv6 地址的使用，详情见 [WiFi 和以太网连接](Networks.md)

* `Span& useEthernet()`
  * 强制 HomeSpan 使用以太网而不是 WiFi，即使在调用 `homeSpan.begin()` 之前尚未调用 ETH，或者没有找到以太网卡

* `boolean usingEthernet()`
  * 如果使用以太网则返回 true，如果使用 WiFi 则返回 false

* `Span& setEthernetTimeout(uint16_t nSec)`
  * 启用自动故障切换，如果持续 *nSec* 秒未检测到以太网连接，则禁用以太网接口并切换到 WiFi
  * 调用该函数后立即开始超时倒计时，并在已建立或重新建立的以太网连接每次丢失时重新启动倒计时
  
* `Span& setPairCallback(void (*func)(boolean status))`
  * 设置可选的用户自定义回调函数 *func*，HomeSpan 在完成与控制器的配对（*status=true*）或取消配对（*status=false*）时调用
  *   此单次调用 *func* 的机制适用于希望在设备首次配对或之后取消配对时触发额外操作的用户
  *   注意，启动时**不会**调用此 *func*，不应仅用它判断设备是否已配对或取消配对。仅在配对状态改变时调用
  *   函数 *func* 的类型必须为 *void*，接受一个 *boolean* 参数

* `Span& setControllerCallback(void (*func)())`
  * 设置可选的用户自定义回调函数 *func*，每次添加、移除或更新控制器时 HomeSpan 都会调用，即使配对状态未发生变化
  * 注意，此方法不同于 `setPairCallback()`，后者仅在设备配对状态发生变化时调用，例如初始配对时添加第一个控制器或取消配对时移除最后一个控制器
  * 函数 *func* 的类型必须为 *void*，且不带参数
  * 有关如何读取每个已配对控制器的配对数据，见 `controllerListBegin()` 和 `controllerListEnd()` 方法（*仅在某些高级用例中需要*）

* `std::pair< HS_STATUS, uint32_t > getStatus()`
  * 返回包含以下内容的 std::pair：
    * 枚举类型 [HS_STATUS](HS_STATUS.md) 表示的当前 HomeSpan 状态
    * HomeSpan 上次切换到该状态以来的持续时间（秒）

* `void resetStatusDuration()`
  * 将上述 `getStatus()` 返回的持续时间计时器重置为零

* `Span& setStatusCallback(void (*func)(HS_STATUS status))`
  * 设置可选的用户自定义回调函数 *func*，当 HomeSpan 的运行状态（例如连接 WiFi、需要配对等）变化导致（可选）状态 LED 的闪烁模式改变时调用
  * 如果设置了 *func*，无论是否定义了状态 LED，都会调用
  * 这允许用户使用其他方式反映 HomeSpan 当前状态的变化，例如将消息输出到内置 LCD 或电子墨水屏
  * 函数 *func* 的类型必须为 *void*，并接受一个枚举类型为 [HS_STATUS](HS_STATUS.md) 的参数

* `char* statusString(HS_STATUS s)`
  * 返回预定义的字符串消息，表示 *s*，其类型必须为枚举 [HS_STATUS](HS_STATUS.md)
  * 通常与上述 `setStatusCallback()` 配合使用

* `Span& setPollingCallback(void (*func)())`
  * 设置可选的用户自定义回调函数 *func*，HomeSpan 完成首次执行 `poll()` 函数时*仅调用一次*
  * 函数 *func* 的类型必须为 *void*，且不带参数

* `Span& setGetCharacteristicsCallback(void (*func)(const char *getCharList))`
  * 设置可选的用户自定义回调函数 *func*，每当 HomeSpan 收到来自 HomeKit 的 *GET /characteristics* 请求时调用
    * 每当在 iPhone 或 Mac 上打开“家庭”App 时，HomeKit 通常都会向每个已配对设备发送此请求
  * 注意，HomeSpan 会在读取所请求的特征并将其值发送回 HomeKit **之前**调用 *func*
    * 当 HomeSpan 必须通过一个单独的高开销过程读取传感器类特征的当前状态，且只需要在有需求时调用，而非在服务的 `loop()` 方法内持续更新时，这一回调很有用
  * 函数 *func* 的类型必须为 *void*，且接受一个 *const char \** 类型的参数，HomeSpan 通过此参数传入 HomeKit 在 HTTP GET 请求中提供的特征 AID/IID 对列表
    * *getCharList* 可用于确定 HTTP GET 请求是否包含任何指定特征的 AID/IID 对
    * 这允许用户根据 HomeKit 请求了哪些特征来处理回调
    * 见 `SpanCharacteristic::foundIn(const char *getCharList)`

* `Span& setPairingCode(const char *s)`
  * 将配对设置代码设置为 *s*，其**必须**恰好为八位数字（无连字符）
  * 示例：`homeSpan.setPairingCode("46637726");`
  * 配对设置代码的哈希版本将保存至设备的非易失性存储中，覆盖目前存储的配对设置代码
  * 此方法静默运行，除非 *s* 包含无效代码；此时将向串口监视器报告致命错误，*不会*保存代码，并停止程序
  * :warning: 安全警告：将设备的配对设置代码硬编码到程序中属于安全风险，因此**不**建议这样做。应使用 HomeSpan 提供的更安全的方法，例如在 CLI 中输入 'S \<code\>' 或启动 HomeSpan 接入点设置配对设置代码，而无需将其硬编码在程序中

* `Span& setSketchVersion(const char *sVer)`
  * 将 HomeSpan 程序的版本设置为 *sVer*，可以是任何任意字符串
  * 如果未指定，HomeSpan 将使用 "n/a" 作为默认版本文本
  * 启动时，HomeSpan 会在 Arduino IDE 的串口监视器中显示程序版本
  * HomeSpan 还将程序版本及用于编译该程序的 HomeSpan 库版本纳入 HAP MDNS 广播。HAP *不*使用这些数据。此数据仅供参考，可帮助识别通过 [OTA](OTA.md) 更新而非连接至计算机的设备所运行的程序版本

* `const char *getSketchVersion()`
  * 返回 HomeSpan 程序的版本（使用上述 `setSketchVersion(const char *sVer)` 设置的值），未设置则返回 "n/a"
  * 可在程序中的任何位置调用

* `Span& setCompileTime(const char *compTime)`
  * 将 HomeSpan 程序的编译时间设置为 *compTime*，可以是任意字符串
  * 若未指定，HomeSpan 将使用编译器在编译程序时提供的 `__DATE__` 和 `__TIME__` 宏生成 compTime 字符串
  * 启动时，HomeSpan 在 Arduino IDE 串口监视器中显示程序编译时间

* `Span& enableWebLog(uint16_t maxEntries, const char *timeServerURL, const char *timeZone, const char *logURL)`
  * 启用一个滚动 Web 日志，显示用户通过 `WEBLOG()` 宏创建的最近 *maxEntries* 条记录。参数以及未指定时的默认值如下：
    * *maxEntries* - 要保存的（最新）记录的最大数量。未指定时默认为 0，此时 Web 日志只显示状态而无日志记录
    * *timeServerURL* - 时间服务器的 URL，HomeSpan 将在启动并建立 WiFi 连接后使用该服务器设置时钟。指定时间服务器时，HomeSpan 将额外保留一个套接字连接。若未指定，默认为 NULL，此时 HomeSpan 跳过设置设备时钟
    * *timeZone* - 指定用于设置时钟的时区。只使用 POSIX.1 格式，不支持 *Time Zone Database*（时区数据库）或 *tzdata*。根据 [GNU libc 的 TZ 文档](https://www.gnu.org/software/libc/manual/html_node/TZ-Variable.html)，*偏移量表示必须**加到本地时间上**才能得到协调世界时的时间值*。"UTC+5:00" 表示本地时间 + 5 小时得出 UTC。GNU libc 文档提供了一些示例，包括如何指定北美东部标准时间（EST）和东部夏令时间（EDT），以及 EDT 的开始和结束日期。如果 *serverURL=NULL*，则忽略此字段；如果 *serverURL!=NULL*，则必须填写此字段
    * *logURL* - 本设备 Web 日志页面的 URL。若未指定，默认为 "status"。如果将 *logURL* 设置为 NULL，HomeSpan 将使用 *timeServerURL* 和 *timeZone* 参数设置时钟，但*不会*响应任何 HTTP 请求提供 Web 日志页面。不过，Web 日志数据仍会在内部累积，生成的 HTML 可随时通过调用 `homeSpan.getWebLog()` 方法访问（见下文）  
  * 示例：`homeSpan.enableWebLog(50,"pool.ntp.org","UTC-1:00","myLog");` 在 URL *http<nolink>://HomeSpan-\[DEVICE-ID\].local:\[TCP-PORT\]/myLog* 创建 Web 日志，显示使用 WEBLOG() 宏生成的最近 50 条日志消息。启动时（建立 WiFi 连接后），HomeSpan 将尝试调用服务器 "pool.ntp.org" 设置设备时钟，并将时间调整为比 UTC 快 1 小时。
  * 尝试连接 *timeServerURL* 时，HomeSpan 等待响应 120 秒。此过程在后台完成，尝试设置时间时不会阻碍 HomeSpan 正常运行。若过了 120 秒的超时期限仍未收到响应，HomeSpan 将认为服务器无法访问并跳过时钟设置。使用 `setTimeServerTimeout()` 将 120 秒的超时期限改为其他值
  * 完整详情见 [消息日志](Logging.md)

* `Span& setTimeServerTimeout(uint32_t tSec)`
  * 将 `enableWebLog()` 尝试从互联网时间服务器设置设备时钟时所使用的默认 120 秒超时期限更改为 *tSec* 秒

* `Span& setWebLogCSS(const char *css)`
  * 将 HomeSpan Web 日志的格式设置为 *css* 指定的自定义样式表
  * 有关如何构建 *css*，详情见 [消息日志](Logging.md)

* `Span& setWebLogFavicon(const char *faviconURL)`
  * 为 HomeSpan Web 日志添加网站图标（favicon），其中 *faviconURL* 指向包含网站图标的托管 **PNG** 图像文件
  * 如果未指定，*faviconURL* 默认为托管在此仓库 master 分支中的 [docs/images/HomeSpanLogo.png](images/HomeSpanLogo.png)
  * 更多详情见 [消息日志](Logging.md)

* `Span& setWebLogCallback(void (*func)(String &htmlText))`
  * 设置可选的用户自定义回调函数 *func*，HomeSpan 每次生成 Web 日志时都会调用
  * 允许用户通过设置以引用方式传递给 *func* 的 String *htmlText*，将额外的自定义数据添加至 Web 日志的初始表格中
  * 函数 *func* 的类型必须为 *void*，接受一个类型为 *String \&* 的参数
  * 有关如何构建 *htmlText*，详情见 [消息日志](Logging.md)

* `void getWebLog(void (*f)(const char *htmlBuf, void *args), void *userData)`
   * 调用时，HomeSpan 将当前 Web 日志 HTML 文本以及任何可选指定的 *userData* 直接以*流式*方式传递给用户定义的函数 *f()*，该函数返回 *void*，并接受以下两个参数：
     *  *htmlBuf* - 指向 Web 日志页面的部分 HTML 文本的指针
     *  *args* - 传递 *userData* 参数
   *  如果不需要用户自定义数据，请将 *userData* 设置为 NULL
   * 为避免创建单个大型文本缓冲区，HomeSpan 将 Web 日志的 HTML 分成 1024 字节的块，并反复调用 *f()*，直至流式传输所有 HTML；然后最后一次调用 *f()* 时将 *htmlBuf* 设置为 NULL，向用户表明已到达 HTML 文本的末尾
   * 此命令主要用于将 Web 日志页面重定向到用户自定义过程，以采用其他方式处理、显示或传输
   * 更多详情见 [消息日志](Logging.md)

* `void assumeTimeAcquired()`
  * 调用此方法会告知 HomeSpan 假定你已经通过自己的代码获取时间
  * 适用于启用 Web 日志时不希望指定 *timeServerURL*，而倾向于手动获取时间的情况
    * 注意，如果启用 Web 日志时未指定 *timeServerURL*，除非调用此方法，否则 Web 日志记录的时间将显示 "Unknown"   
  
* `void processSerialCommand(const char *CLIcommand)`
  * 处理 *CLIcommand*，就如同在串口监视器中输入该命令一样
  * 允许通过程序访问所有 CLI 命令，包括用户定义的任何自定义命令
  * 无论设备是否连接到计算机，此方法均可运行
  * 示例：`homeSpan.processSerialCommand("A");` 启动 HomeSpan 设置接入点
  * 示例：`homeSpan.processSerialCommand("Q HUB3");` 将 HomeKit 二维码的设置 ID 改为 "HUB3"

* `Span& setRebootCallback(void (*func)(uint8_t count), uint32_t upTime)`
  * 设置可选的用户自定义回调函数 *func*，重启后已经过 *upTime* 毫秒时调用（仅一次），未指定时默认 *upTime*=5000 ms
  * 函数 *func* 的类型必须为 *void*，接受一个 *uint8_t* 类型的参数
  * HomeSpan 传递给 *func* 的参数 *count* 表示当前重启前发生的“短”重启的次数，即经过 *upTime* 毫秒**之前**发生的任何重启
  * 这允许用户快速开关设备电源指定次数，向程序提供通用输入，通常用于重置远程设备的某方面功能
  * 使用 Lambda 函数的示例：
    * `homeSpan.setRebootCallback( [](uint8_t c) {if(c==3) homeSpan.processSerialCommand("X");} );`
    * 如果设备恰好进行了 3 次“短”重启（每次重启持续不到 5 秒），HomeSpan 就会运行清除 WiFi 数据的 'X' 串口命令
    * 注意，产生 3 次短重启实际上需要开关电源（或按下复位按钮）总共 4 次，因为最后一次需要让程序继续运行而不重启

* `Span& setSerialInputDisable(boolean val)`
   * 如果 *val* 为 true，则禁止 HomeSpan 从串口读取输入
   * 如果 *val* 为 false，则重新启用 HomeSpan 从串口读取输入
   * 适用于需要利用主要 USB 串口读取外部串行外设的数据，而不是读取来自 Arduino 串口监视器的输入的情况

 * `boolean getSerialInputDisable()`
   * 如果当前禁止 HomeSpan 从串口读取数据，则返回 *true*
   * 如果 HomeSpan 正常运行并将读取输入 Arduino 串口监视器的任何 CLI 命令，则返回 *false*

---

以下**可选**的 `homeSpan` 方法为更高级的使用场景提供了额外的运行时功能： 

* `void deleteStoredValues()`
  * 从 NVS 中删除所有已存储特征的值设置
  * 功能与在 CLI 中输入 'V' 相同

* `boolean deleteAccessory(uint32_t aid)`
  * 若找到配件 ID 为 *aid* 的配件，则删除该配件
  * 如果成功（找到匹配项），返回 true；如果指定的 *aid* 与任何现有配件均不匹配，则返回 false
  * 允许在运行期间动态更改配件数据库（即在 Arduino `setup()` 完成*之后*更改配置）
  * 删除某个配件将自动删除其中包含的所有服务、特征及其他资源
  * 输出列出所有已删除组件的 1 级日志消息
  * 注意：虽然删除会立即生效，但在更新并重新广播数据库配置编号之前，“家庭”App 等 HomeKit 控制器不会获知这些变化 - 见下文 `updateDatabase()`

* `boolean updateDatabase()`
  * 重新计算数据库配置编号，若发生变化则通过 MDNS 重新广播新编号，以便所有已连接的 HomeKit 控制器（如“家庭”App）请求完整刷新，从而准确反映新配置
  * 配置编号发生变化则返回 true，否则返回 false
  * *仅*在希望运行时（即 Arduino 的 `setup()` 函数完成后）更改设备的配件数据库时才需要 
  * 可在动态添加一个或多个配件（使用 `new SpanAccessory(aid)`）或删除一个或多个配件（使用 `homeSpan.deleteAccessory(aid)`）后随时使用
  * **重要**：删除某个配件后，在同一设备上添加新配件时不能重复使用相同的 *aid*，除非新配件配置有与已删除配件完全相同的服务和特征
  * 注意：如果具有完全在程序 Arduino `setup()` 函数中定义的静态配件数据库，则**不**需要此方法

* `Span& forceNewConfigNumber()`
  * 强制 HomeSpan 在启动时，以及每次从程序调用 `updateDatabase()` 时更新数据库配置编号，无论数据库配置是否发生了变化  

* `Span& resetIID(uint32_t newIID)`
  * 将当前配件的 IID 计数重置为 *newIID*，该值必须大于 0
  * 如果在创建至少一个配件之前调用，则会抛出错误并停止程序
  * 示例：`homeSpan.resetIID(100)` 使 HomeSpan 将当前配件内紧接着定义的下一个服务或特征的 IID 设置为 100，随后递增 IID 计数，使之后定义的所有服务或特征（在同一配件中）的 IID=101、102 等
  * 注意：调用此函数仅影响当前配件的 IID 生成（实例化新配件时计数会重置为 IID=1）

* `const char *getPairingInfo(char **buf)`
  * 为用户提供的空 `char *` **指针**的指针 *buf* 分配内存，并使用与 'P' CLI 命令提供的相同的 base-64 格式填充 HomeSpan 配件设备配对数据
    * 返回指向 *buf* 本身的指针
    * 不再需要 *buf* 时，用户必须调用 `free(buf)` 释放内存 
  * 详情见 [克隆配对数据](Cloning.md)
  
* `const_iterator controllerListBegin()` and `const_iterator controllerListEnd()`
  * 返回指向存储所有控制器配对数据的不透明链表*开头*或*末尾*的*常量迭代器*
  * 应使用 `auto` 关键字定义迭代器，如下所示：`auto myIt=homeSpan.controllerListBegin();`
  * 可使用以下方法从解引用的迭代器读取控制器数据：    
    * `const uint8_t *getID()` 返回指向控制器的 36 字节 ID 的指针
    * `const uint8_t *getLTPK()` 返回指向控制器的 32 字节长期公钥的指针
    * `boolean isAdmin()` 如果控制器具有管理员权限，则返回 true，否则返回 false
    * `const char *getPairingInfo(char **buf)` 为用户提供的空 `char *` **指针**的指针 *buf* 分配内存，并使用与 'P' CLI 命令提供的相同的 base64 格式填充控制器配对数据
      * 返回指向 *buf* 本身的指针
      * 不再需要 *buf* 时，用户必须调用 `free(buf)` 释放内存 
  * 详情见 [克隆配对数据](Cloning.md)
  
* `Span& enableWatchdog(uint16_t nSeconds)`
  * 创建 HomeSpan *任务看门狗*，如果 HomeSpan `poll()` 函数未至少每 *nSeconds* 秒运行一次，则触发设备重启
    * *nSeconds* 必须大于或等于 IDF 宏 `CONFIG_ESP_TASK_WDT_TIMEOUT_S` 指定的 ESP32 默认任务看门狗超时期限（通常为 5 秒）
    * 如果 *nSeconds* 设置的持续时间小于 `CONFIG_ESP_TASK_WDT_TIMEOUT_S`，或者未填写，则超时期限会设置为 `CONFIG_ESP_TASK_WDT_TIMEOUT_S`
  * 启用 HomeSpan 任务看门狗定时器不会改变任何其他任务（包括 ESP32 的 IDLE 任务）是否也订阅任务看门狗定时器的状态
  * HomeSpan 看门狗已使用不同的 *nSeconds* 值启用时，调用 `enableWatchdog(nSeconds)` 会将超时期限更改为新指定的 *nSeconds* 值 
  * 注意，ESP32 任务看门狗定时器仅支持对所有订阅任务看门狗的任务设置同一个超时期限。因此，当 HomeSpan 看门狗启用时，*nSeconds* 将作为也订阅任务看门狗定时器的任何其他任务（包括 ESP32 的任意 IDLE 任务）的新超时期限
  * 详情见 [HomeSpan 看门狗定时器](WDT.md) 页面

* `void disableWatchdog()`
  * 禁用 HomeSpan *任务看门狗*（如果已启用），否则不执行任何操作
  * 不会影响可能也订阅任务看门狗定时器的其他任务
  * 不会影响超时期限
  * 详情见 [HomeSpan 看门狗定时器](WDT.md) 页面

* `void resetWatchdog()`
  * 重置 HomeSpan 看门狗定时器（如果已启用），然后调用 `vTaskDelay(1)` 暂停 1 ms，以让出处理时间给其他相同优先级或更低优先级的任务
  * 用户通常**不**需要调用此方法，因为 HomeSpan 在运行 `poll()` 函数时已经执行了该操作
  * **仅当**启用 HomeSpan 看门狗**并且**向 HomeSpan 程序添加会阻塞 `poll()` 函数或长时间阻止其运行的代码时，才需要此方法
  * 详情见 [HomeSpan 看门狗定时器](WDT.md) 页面

---

以下**可选**的 `homeSpan` 方法用于创建和管理多线程程序：

* `void autoPoll(uint32_t stackSize, uint32_t priority, uint32_t cpu)`

  * 一种*可选*方法，用于创建独立任务在后台反复调用 `poll()`。这使 Arduino `loop()` 方法可以并行运行任意用户自定义代码，而不会与在 `loop()` 中调用 `poll()` 的过程互相阻塞。参数及未指定时的默认值如下：

    * *stackSize* - 轮询任务使用的堆栈大小（字节）。未指定时默认值=8192
    * *priority* - 任务运行的优先级。最小值为 1。最大值通常为 24，但取决于 ESP32 操作系统的配置。如果将其设置为任意较高值（例如 999），则会设置为允许的最大优先级。未指定时默认值=1
    * *cpu* - 指定运行轮询任务的 CPU。有效值为 0 和 1。单 CPU 开发板忽略此参数。未指定时默认值=0
  * 若使用此方法，**必须**将其放置在程序 Arduino `setup()` 方法的最后一行
  * 如果在同一程序中同时使用 `poll()` 和 `autoPoll()`，HomeSpan 将抛出错误并停止 - 请将 `poll()` 放在 Arduino 的 `loop()` 方法中，**或**将 `autoPoll()` 放在 Arduino 的 `setup()` 方法末尾
  * 如果使用此方法，并且不需要向 Arduino 主 `loop()` 添加自己的代码，则可以安全地省略程序中空的 `void loop(){}` 函数定义

* `TaskHandle_t getAutoPollTask()`
  * 返回自动轮询任务的任务句柄，未使用自动轮询时返回 NULL
  
* `homeSpanPAUSE`
  * 调用时，此**宏**等待 HomeSpan 轮询任务当前迭代完成，然后暂停该进程，以便在自己的线程（通常是 Arduino 主 `loop`）中单独调用 HomeSpan 函数
  * 允许安全地使用 `setVal` 和 `getVal` 读取和写入特征值，而无需担心尝试更改特征时 HomeSpan 轮询函数正在运行所产生的竞争条件
  * 暂停持续到调用 `homeSpanPAUSE` 宏的代码块作用域结束，之后 HomeSpan 轮询进程将自动恢复正常运行
  * **警告：**此宏仅应在不同于 HomeSpan 轮询进程的线程中使用。**请勿**在由 HomeSpan 轮询进程管理的任何代码中使用此宏，基本上包括 SpanService 结构内部创建的所有 `update`、`loop` 和其他方法。但是，**可以**从单独线程直接调用这些方法，前提是首先调用 `homeSpanPAUSE` 宏

* `homeSpanRESUME`
  * 如果希望通过 `homeSpanPAUSE` 宏暂停 HomeSpan 轮询后，在到达代码块作用域末尾（此时 HomeSpan 轮询将自动恢复，如上所述）之前提前恢复轮询，请调用这个*可选***宏**
  * 只能在已调用 `homeSpanPAUSE` 宏**之后**调用此宏，并且必须在代码块（或子代码块）的同一作用域内
  * 若试图在调用 `homeSpanPAUSE` 之前使用此宏，或者在代码块作用域之外调用，将出现编译错误
  * 可以多次调用 `homeSpanRESUME`，前提是已调用 `homeSpanPAUSE`。首次调用会重新启动 HomeSpan 轮询进程，后续调用则被忽略

* `std::shared_mutex& getMutex()`
  * 返回对 *shared_mutex* 的引用，`homeSpanPAUSE` 和 `homeSpanRESUME` 宏使用该互斥锁来锁定和解锁 HomeSpan 轮询线程
  * 仅供希望使用自己的逻辑手动锁定和解锁 HomeSpan 轮询线程，而不是简单调用这些宏的高级用户使用

关于如何使用 `autoPoll()` 和 `homeSpanPAUSE` 从单独线程自动切换简单灯泡配件的电源状态的完整示例，可在 Arduino IDE 的 [*File → Examples → HomeSpan → Other Examples → MultiThreading*](../examples/Other%20Examples/MultiThreading) 下找到。

## *SpanAccessory(uint32_t aid)*

创建此**类**的实例，将新的 HAP 配件添加到 HomeSpan HAP 数据库。

* 每个 HomeSpan 程序至少需要一个配件
* 每个程序最多可包含 150 个配件（超过该数量会抛出运行时错误并停止程序）
* 无关联方法
* 参数 *aid* 为可选：
  * 如果指定了值且*不*为零，则配件 ID 设置为 *aid*
  * 如果未指定或等于零，则配件 ID 将设置为上一个实例化配件的 ID 加一，如果这是第一个配件则设置为 1
  * 实例化的第一个配件必须始终具有 ID=1（当未指定 *aid* 时为默认值）
  * 将第一个配件的 *aid* 设置为除了 1 以外的任何值，都会在初始化期间抛出错误
* 必须在实例化任何配件之前调用 `homeSpan.begin()`
* 示例：`new SpanAccessory();`

支持以下方法：

* `uint32_t getAID()`
  * 返回配件 ID（AID）
  
## *SpanService()*

这是所有 HomeSpan 服务派生的**基类**，**不**应直接实例化。要创建新的服务，应实例化 [Service](ServiceList.md) 命名空间中定义的某个 HomeSpan 服务。无需参数。

* 实例化的服务被添加至 HomeSpan HAP 数据库，并与最后实例化的配件关联
* 在实例化配件之前就实例化服务，会在初始化期间抛出错误
* 示例：`new Service::MotionSensor();`

支持以下方法：

* `SpanService *setPrimary()`
  * 指定此服务为配件的主要服务。返回指向服务自身的指针，使该方法在实例化期间可以链式调用 
  * 示例：`(new Service::Fan)->setPrimary();`
  * 请注意，虽然此功能由 Apple 在 HAP-R2 中定义，但似乎已经被弃用，且不再具有任何用途或对“家庭”App 产生任何影响
  
* `SpanService *setHidden()`
  * 指定此服务为配件的隐藏服务。返回指向服务自身的指针，使该方法在实例化期间可以链式调用。
  * 示例：`(new Service::Fan)->setHidden();`
  * 请注意，虽然此功能由 Apple 在 HAP-R2 中定义，但似乎已经被弃用，且不再具有任何用途或对“家庭”App 产生任何影响
  
* `SpanService *addLink(SpanService *svc)`
  * 将 *svc* 添加为关联服务。返回指向调用服务自身的指针，使该方法在实例化期间可以链式调用
  * 注意，关联服务仅适用于特定 HAP 服务。完整详情见 Apple 的 HAP-R2 文档
  * 示例：`(new Service::Faucet)->addLink(new Service::Valve)->addLink(new Service::Valve);`（将两个阀门关联到水龙头）

* `vector<T> getLinks<T=SpanService *>(const char *serviceName=NULL)`
  * 模板函数，返回由指向通过 `addLink()` 添加的服务的指针组成的 vector
    * 如果模板参数 *T* 留空，则返回的 vector 元素为 *SpanService \** 类型
    * 如果指定模板参数 *T*，则返回的 vector 元素将转换为 *T* 类型
  * 如果指定了 *serviceName*，则返回的 vector 仅包含与 *serviceName* 匹配的服务
    * *serviceName* 必须是 HomeSpan 内置服务之一（例如 "Valve"）
    * 如果 *serviceName* 留空或设为 NULL，则所有服务将包含在返回的 vector 中
  * 此函数适用于创建遍历所有关联服务的循环
  * 示例：在包含 *MyValveService* 中定义的关联阀门的水龙头服务内，使用 `for(auto valve : getLinks<MyValveService *>()) { if(valve->active->getVal()) ... }` 检查哪些阀门处于活动状态
  
* `virtual boolean update()`
  * 当 HomeSpan 收到 HomeKit 控制器发出的请求，要求更新与该服务关联的一个或多个特征时，会调用此方法。用户应使用代码重写此方法，通过下文一个或多个 SpanCharacteristic 方法实现所请求的更新。若更新成功，方法**必须**返回 *true*，否则返回 *false*。
  
* `virtual void loop()`
  * 每次执行 `homeSpan.poll()` 时，HomeSpan 都会调用此方法。用户应使用代码重写此方法，监控特征状态变化，并通过下文一个或多个 SpanCharacteristic 方法将需要通知的状态变化通知 HomeKit 控制器。
  
* `virtual void button(int pin, int pressType)`
  * 每当与服务关联的 SpanButton() 对象触发时，HomeSpan 都会调用此方法。用户应使用代码重写此方法，通过下文一个或多个 SpanCharacteristic 方法实现响应 SpanButton() 触发所需的任何操作。
    * *pin* - 与 SpanButton() 对象关联的 ESP32 引脚
    * *pressType* - 
      * 0=单击 (SpanButton::SINGLE)
      * 1=双击 (SpanButton::DOUBLE)
      * 2=长按 (SpanButton::LONG)
  
* `uint32_t getIID()`
  * 返回服务的 IID

* `uint32_t getAID()`
  * 返回该服务所属配件的 AID
    
## *SpanCharacteristic(value [,boolean nvsStore])*

这是所有 HomeSpan 特征派生的**基类**，**不**应直接实例化。要创建新的特征，应实例化 [Characteristic](ServiceList.md) 命名空间中定义的某个 HomeSpan 特征。

* 实例化的特征被添加至 HomeSpan HAP 数据库，并与最后实例化的服务关联
* 在实例化服务之前实例化特征，会在初始化期间抛出错误
* 可选的第一个参数允许你使用以下格式在启动时设置特征的初始 *value*：
  * 对于 NUMERIC 特征，*value* 可以是任何整数或小数数值类型，例如 `boolean`、`int`、`uint64_t`、`double` 等。HomeSpan 会自动将 *value* 转换为具有指定特征对应数值精度的变量
  * 对于 STRING 特征，*value* 必须为 `char *` 类型或引号括起的 UTF-8 字符串字面量
  * 对于 TLV8 特征，*value* 必须为 `TLV8` 类型
  * 对于 DATA 特征，*value* 必须是以大括号括起的形式为 `{uint8_t *data, size_t len}` 的*二元组*，其中 *len* 指定字节数组 *data* 的大小
* 如果未指定 *value*，HomeSpan 将为特征提供合理的默认值
* 对于数值型特征，如果 *value* 超出特征的最小值/最大值范围，则抛出运行时警告，其中最小值/最大值为 HAP 默认值或通过调用 `setRange()` 设置的任何新值
* 如果第二个可选参数设置为 `true`，则指示 HomeSpan 将该特征值的更新保存在设备的非易失性存储（NVS）中，以便设备断电后在启动时恢复。如果未指定，*nvsStore* 将默认为 `false`（不存储）
* 示例：
  * `new Characteristic::Brightness();`           亮度初始化为默认值
  * `new Characteristic::Brightness(50);`         亮度初始化为 50
  * `new Characteristic::Brightness(50,true);`    亮度初始化为 50；值的更新会保存到 NVS，并从中恢复

#### 数值型特征（例如 *int*、*float*……）支持以下方法：

* `type T getVal<T>()`
  * 一种模板方法，在将数值型特征转换为指定的 *T* 类型（例如 *int*、*double* 等）后，返回其**当前**值。如果省略模板参数，则将值转换为 *int*。
  * 指定模板参数的示例：`double temp = Characteristic::CurrentTemperature->getVal<double>();`
  * 省略模板参数的示例：`int tilt = Characteristic::CurrentTiltAngle->getVal();`

* `type T getNewVal<T>()`
  * 一种模板方法，返回 HomeKit 控制器请求将特征更新到的所需**新**值。类型转换规则与 `getVal<>()` 相同
  * 仅在 **SpanService** 的 `update()` 循环内部调用时适用（若在 `update()` 循环之外调用，返回值与调用 `getVal<>()` 相同）
  
* `void setVal(value [,boolean notify])`
  * 将数值型特征的值设置为 *value*；如果 *notify* 设置为 true，则通知所有 HomeKit 控制器该变化。*notify* 标志为可选，若未指定，将设置为 true。将 *notify* 标志设置为 false，可以在不通知任何 HomeKit 控制器的情况下更新特征，适用于 HomeKit 自动调整的特征（例如倒计时），但在“家庭”App 关闭后重新打开时，这些特征的值将从配件请求
  * 适用于任何整数、布尔或浮点类型的数值 *value*，不过 HomeSpan 会将 *value* 转换为每个特征的适当类型（例如在整数型特征上调用 `setValue(5.5)`，会使 *value*=5）
  * 若 *value* 超出特征的最小值/最大值范围，则向串口监视器和 Web 日志（启用时）抛出运行时警告，其中最小值/最大值范围是 HAP 默认值，或通过之前调用 `setRange()` 设置的任何新的最小值/最大值范围
  * 注意，*value* **不**受限于步长增量；例如，对浮点型特征调用 `setVal(43.5)` 是完全有效的，即使之前已经调用了 `setRange(0,100,5)`，尽管 43.5 并不与指定的步长对齐。“家庭”App 将正确保留 43.5 的值，但在使用滑块图形（例如设置恒温器温度）时，会将其舍入到最接近的步长增量（在本例中为 45）
  * 如果在 **SpanService** 的 `update()` 例程内部调用，*且*特征的 `isUpdated()` 为 *true*（即同时通过“家庭”App 正在更新），则会抛出运行时警告，*除非*你是在响应来自 HomeKit 的*写入响应*请求时更改特征值（通常仅用于某些 TLV 型特征）
  * 注意，即使特征没有事件通知（EV）权限，也可以使用此方法更新特征值，在这种情况下，HomeSpan 存储的值会更新，但*不会*通知“家庭”App 值的变化

* `SpanCharacteristic *setRange(min, max, step)`
  * 使用指定的 *min*、*max* 和 *step* 参数覆盖特征的默认 HAP 范围
  * *step* 可选；如果未指定（或设置为非正数），则步长保持不变
  * 适用于任何整数或浮点类型的参数，不过 HomeSpan 会将参数重新转换为每个特征的适当类型（例如对整数型特征调用 `setRange(50.5,70.3,0.5)`，会使 *min*=50、*max*=70、*step*=0）
  * 在不支持范围更改的特征上调用时会抛出错误
  * 返回指向特征自身的指针，以便在实例化期间链式调用方法
  * 示例：`(new Characteristic::Brightness(50))->setRange(10,100,5);`
  
* `SpanCharacteristic *setValidValues(int n, [int v1, int v2 ...])`
  * 对于具有特定枚举有效值的特征，使用包含 *n* 个值 *v1*、*v2* 等的变长列表覆盖其默认 HAP 有效值
  * 仅适用于 UINT8、UINT16、UINT32 和 INT 格式的特征
    * 如果在任何其他格式的特征上调用此方法，则抛出警告消息，并忽略该请求
  * 返回指向特征自身的指针，以便在实例化期间链式调用方法
  * 示例：`(new Characteristic::SecuritySystemTargetState())->setValidValues(3,0,1,3);` 创建了长度=3 且包含值 0、1 和 3 的新有效值列表。这会告知 HomeKit，SecuritySystemTargetState 值 2（夜间布防）无效，不应在“家庭”App 中显示为选项

#### 字符串型特征（即以空字符结尾的 C 风格字符数组）支持以下方法：

* `char *getString()`
  * 等效于 `getVal()`，但仅用于字符串特征（即以空字符结尾的字符数组）
  
* `char *getNewString()`
  * 等效于 `getNewVal()`，但仅用于字符串特征（即以空字符结尾的字符数组）

* `void setString(const char *value [,boolean notify])`
  * 等效于 `setVal(value)`，但仅用于字符串特征（即以空字符结尾的字符数组）

* `SpanCharacteristic *setMaxStringLength(uint8_t n)`
  * 将字符串特征允许的最大长度从 HAP 默认值（64）更改为 *n*
  * 注意，“家庭”App 似乎可以正确处理超过 64 个字符的字符串，无需重设最大长度
  * HomeSpan 包含此方法仅为与 HAP 保持完整一致 - 可能并不需要
  * 返回指向特征自身的指针，以便在实例化期间链式调用方法

#### DATA（即字节数组）特征支持以下方法：

* `size_t getData(uint8_t *data, size_t len)`
  * 类似于 `getVal()`，但仅用于字节数组特征
  * 将特征当前值中“编码”的所有字节填充到指定长度为 *len* 的字节数组 *data* 中
  * 返回特征中编码的总字节数
  * 如果 *len* 小于编码的总字节数，则不会提取任何数据（即 *data* 不会修改），并抛出警告消息，指出 *data* 数组的大小不足以提取特征中编码的所有字节
  * 将 *data* 设置为 NULL 时，返回编码的总字节数而不提取任何数据。这可用于在提取数据之前帮助创建足够大小的 *data* 数组
  * 注意：字节数组特征以 base-64 字符串形式编码并传输。HomeSpan 自动执行该格式与指定字节数组之间的所有编码和解码。但在使用 'i' CLI 命令输出到串口监视器时，字节数组特征的值会以其 base-64 字符串格式显示（仅显示前 32 个字符），因为 base-64 是实际与 HomeKit 之间传输的表示形式
  * 如果特征中存储的值不是 base-64 格式，则抛出警告消息
  
* `size_t getNewData(uint8_t *data, size_t len)`
  * 类似于 `getData()`，但根据 HomeKit 控制器请求将特征更新到的所需**新**值，将字节填充到指定大小为 *len* 的字节数组 *data* 中

* `void setData(uint8_t *data, size_t len [,boolean notify])`
  * 类似于 `setVal()`，但仅用于字节数组特征
  * 通过将其“填充”为字节数组 *data* 的 *len* 字节来更新特征

#### TLV8（结构化数据）特征支持以下方法：

* `size_t getTLV(TLV8 &tlv)`
  * 类似于 `getVal()`，但仅用于 TLV8 特征
  * 使用来自特征当前值的 TLV8 记录填充 TLV8 结构 *tlv*
  * 返回特征中编码的总字节数
  * 如果 *tlv8* 不为空，则特征中的 TLV8 记录会追加到任何现有记录中
  * 与 DATA 特征类似，TLV8 特征以 base-64 字符串形式存储和传输
  * 如果特征中存储的值不是 base-64 格式，或似乎不包含 TLV8 记录，则抛出警告消息 
  
* `size_t getNewTLV(TLV8 &tlv)`
  * 类似于 `getTLV()`，但根据 HomeKit 控制器请求将特征更新到的所需**新**值，使用 TLV8 记录填充 TLV8 结构 *tlv*

* `void setTLV(TLV8 &tlv [,boolean notify])`
  * 类似于 `setVal()`，但仅用于 TLV8 特征
  * 通过将 TLV8 结构 *tlv* 打包到字节数组中，再以 base-64 编码为字符串存储来更新特征
  
* `NULL_TLV`
  * 这不是方法，而是定义为空 TLV8 对象的 HomeSpan 静态常量。可在需要空 TLV8 对象的地方用作占位符，比如想使用 *nvsStore=true* 实例化 TLV8 特征但暂时不想设置 TLV8 的值时
  * 示例：`new Characteristic::DisplayOrder(NULL_TLV,true);`

* 有关如何使用 HomeSpan TLV8 库读取/处理/创建 TLV8 对象的完整详情，见 [TLV8 特征](TLV8.md) 页面。

#### 所有特征均支持以下方法：

* `boolean updated()`
  * 如果 HomeKit 控制器已请求更新特征的值则返回 *true*，否则返回 *false*。请求设置的值本身可通过 `getNewVal<>()` 或 `getNewString()` 获取

* `int timeVal()`
  * 返回自上次更新特征值以来经过的时间（毫秒），无论更新是通过 `setVal()`、`setString()` 还是 HomeKit 控制器成功执行的更新请求实现的

* `SpanCharacteristic *setPerms(uint8_t perms)`
  * 将特征的默认权限更改为 *perms*，其中 *perms* 为 HAP-R2 表 6-4 所述的权限相加列表。有效值为 PR、PW、EV、AA、TW、HD 和 WR
  * 返回指向特征自身的指针，以便在实例化期间链式调用方法
  * 示例：`(new Characteristic::IsConfigured(1))->setPerms(PW+PR+EV);`
  
* `SpanCharacteristic *addPerms(uint8_t perms)`
  * 向特征的默认权限中添加新权限 *perms*，其中 *perms* 为 HAP-R2 表 6-4 所述的权限相加列表。有效值为 PR、PW、EV、AA、TW、HD 和 WR
  * 返回指向特征自身的指针，以便在实例化期间链式调用方法
  * 示例：`(new Characteristic::IsConfigured(1))->addPerms(PW);`

* `SpanCharacteristic *removePerms(uint8_t perms)`
  * 从特征的默认权限中移除权限 *perms*，其中 *perms* 为 HAP-R2 表 6-4 所述的权限相加列表。有效值为 PR、PW、EV、AA、TW、HD 和 WR
  * 返回指向特征自身的指针，以便在实例化期间链式调用方法
  * 示例：`(new Characteristic::ConfiguredName("HDMI 1"))->removePerms(PW);`

* `SpanCharacteristic *setDescription(const char *desc)`
  * 添加或更新特征的 HAP 描述字段 *desc*，如 HAP-R2 表 6-3 所述
  * 此字段通常用于修改 HomeSpan 创建自定义特征时自动生成的默认描述字段
  * Eve App 在显示其无法识别的自定义特征（即既非 Apple 也非 Eve 的特征）时需要描述字段
  * 除此之外，对于 Apple 特征，“家庭”App 似乎不会以任何方式使用此字段
  * 返回指向特征自身的指针，以便在实例化期间链式调用方法
  * 示例：`(new Characteristic::MyCustomChar())->setDescription("Tuner Frequency");`

* `SpanCharacteristic *setUnit(const char *unit)`
  * 添加或更新特征的单位定义 *unit*，如 HAP-R2 表 6-6 所述
  * 可识别的值为："celsius"、"percentage"、"arcdegrees"、"lux" 和 "seconds"
  * 单位定义为可选，仅供 Eve App 用于修改显示其无法识别的自定义特征（即既非 Apple 也非 Eve 的特征）时显示的标签
  * 返回指向特征自身的指针，以便在实例化期间链式调用方法
  * 示例：`(new Characteristic::MyCustomChar())->setUnit("percentage");`

* `uint32_t getIID()`
  * 返回特征的 IID

* `uint32_t getAID()`
  * 返回特征所属配件的 AID

* `boolean foundIn(const char *getCharList)`
  * 如果在 *getCharList* 中找到该特征的 AID/IID 对，则返回 *true*，否则返回 *false*
  * *getCharList* 通常由 HomeSpan 传递给在 *homeSpan.setGetCharacteristicsCallback()* 中指定的可选用户自定义回调函数
  
### *SpanButton(int pin, uint16_t longTime, uint16_t singleTime, uint16_t doubleTime, boolean (\*triggerType)(int))*

创建此**类**的实例会将按钮处理程序附加到指定的 ESP32 *pin* 引脚。

* 实例化的按钮与最后实例化的服务关联
* 在实例化服务之前实例化按钮，会在初始化期间抛出错误

第一个参数是必需的，其余参数是可选的：

* *pin* - 按钮连接到的 ESP32 引脚 
* *longTime* - 触发长按所需的按钮最短持续按住时间（毫秒）（默认值=2000 ms）
* *singleTime* - 触发单击所需的按钮最短按下时间（毫秒）（默认值=5 ms）
* *doubleTime* - 被认定为双击的两次单击之间允许的最长时间（毫秒）（默认值=200 ms）
* *triggerType* - 指向一个布尔函数的指针，该函数接受一个 *int* 参数，并根据传入 *int* 参数的 *pin* 引脚编号上是否触发了“按下”事件返回 `true` 或 `false`。为便于使用，你可以直接从以下内置函数中选择：
  * `SpanButton::TRIGGER_ON_LOW` - *pin* 被驱动为 LOW 时触发。适用于将 *pin* 连接到 GROUND 的按钮（未指定 *triggerType* 时的默认设置）

  * `SpanButton::TRIGGER_ON_HIGH` - *pin* 被驱动为 HIGH 时触发。适用于将 *pin* 连接到 VCC（通常为 3.3V）的按钮
  * `SpanButton::TRIGGER_ON_TOUCH`- 使用设备的触摸传感外设在连接到 *pin* 的传感器被触摸时触发（ESP32-C3 设备不支持）

选择任一内置函数时（或未指定 *triggerType* 并使用默认设置时），SpanButton 将在实例化时按需自动配置 *pin*。

或者，你可以将 *triggerType* 设置为任何形式为 `boolean(int arg)` 的用户自定义函数，并提供自己的逻辑来确定指定的 *pin* 是否已发生触发，该引脚将作为 *arg* 传递给你的函数。此时，*arg* 可以表示实际设备引脚，也可以仅为函数使用的任意 *int*，例如多路复用器上的虚拟引脚编号。注意：如果为 *triggerType* 指定自己的函数，则必须在程序中包含初始化逻辑或配置 *triggerType* 所使用的资源（例如引脚多路复用器）所需的代码。

为方便起见，还提供了 *SpanButton()* 构造函数的另一种形式：
  * `SpanButton(int pin, boolean (*triggerType)(int), uint16_t longTime=2000, uint16_t singleTime=5, uint16_t doubleTime=200)`
    * 允许仅设置 *pin* 和 *triggerType*，其他参数保留默认值

#### 触发规则 ###
* 如果按下按钮并持续按住，则每隔 longTime ms 就会触发一次长按，直至释放按钮
* 如果按钮按下时间大于 singleTime ms 但小于 longTime ms 后释放，则触发单击，除非在 doubleTime ms 内再次按下并且再次按住至少 singleTime ms，在此情况下将触发双击；直到释放按钮才会发生其他事件
* 如果 singleTime>longTime，则只能触发长按
* 如果 doubleTime=0，则无法触发双击

#### 使用方法 ####
当与某服务关联的任意 SpanButton 触发事件时，HomeSpan 自动调用该服务的 `button(int pin, int pressType)` 方法，其中 *pin* 是按钮连接到的 ESP32 引脚，而 *pressType* 是一个整数，也可用下列枚举常量表示：
  * 0=单击 (`SpanButton::SINGLE`)
  * 1=双击 (`SpanButton::DOUBLE`)
  * 2=长按 (`SpanButton::LONG`)  

如果用户未重写包含一个或多个按钮的服务的虚拟 button() 方法，HomeSpan 将在初始化期间报告警告，但不是错误；这些按钮的触发事件将直接被忽略。

使用一个或多个触摸传感器时，HomeSpan 会在实例化第一个类型为 `SpanButton::TRIGGER_ON_TOUCH` 的 SpanButton 时读取基准传感器值，从而自动校准触发阈值。对于 ESP32 设备，由于传感器值*低于*阈值时发生触发，因此阈值设为基准值的 50%。对于 ESP32-S2 和 ESP32-S3 设备，由于传感器值*高于*阈值时发生触发，因此阈值设为基准值的 200%。通常 HomeSpan 的自动校准可以准确检测触摸传感器的 SINGLE、DOUBLE 和 LONG 按下类型。不过，若需要，也可以使用以下类级别的方法设置自己的阈值：

 * `void SpanButton::setTouchThreshold(uint32_t thresh)`
   * 将高于（对于 ESP32 设备）或低于（对于 ESP32-S2 和 ESP32-S3 设备）即会触发触摸传感器的阈值设置为 *thresh*
   * 指定的阈值被视为全局值，并用于类型为 `SpanButton::TRIGGER_ON_TOUCH` 的*所有* SpanButton 实例
   * 此方法可在创建 SpanButton 之前或之后调用

注意，Arduino-ESP32 Core 和 ESP-IDF 还包含其他函数，如有需要，可以使用它们更精细地调整 ESP32 触摸传感外设的逻辑。

### *SpanToggle(int pin, boolean (\*triggerType)(int)=PushButton::TRIGGER_ON_LOW, uint16_32 toggleTime=5)*

创建此**类**的实例会将拨动开关处理程序附加到指定的 ESP32 *pin* 引脚。这是 *SpanButton* 的子类，因此继承其所有功能。例如，可以将 *triggerType* 设置为 PushButton::TRIGGER_ON_HIGH，创建自己的触发函数等。不过，HomeSpan 并非在按钮被“按下”时调用 `button(int pin, int pressType)`，而是在开关从一个位置“拨动”到另一个位置时调用相同的 `button()` 方法。此时，传入 `button()` 的参数 *pressType* 有另一套枚举值：
  * 3=开关闭合 (`SpanToggle::CLOSED`)
  * 4=开关断开 (`SpanToggle::OPEN`)

注意，构造函数中没有 *singleTime*、*longTime* 或 *doubleTime* 参数，因为拨动开关无法单击、双击或长按。作为替代，构造函数支持单个参数 *toggleTime*（未指定时默认值=5ms），用于设置开关需置于闭合位置以触发 `button()` 方法调用的最短时间。这相当于为拨动开关“去抖”。

SpanToggle 还支持以下附加方法：

 * `int position()`
   * 返回拨动开关的当前位置（即 SpanToggle::CLOSED 或 SpanToggle::OPEN）
   * 等效于传递给 `button()` 方法的 *pressType* 参数，但可以在程序中的任意位置调用
   * 适用于在启动时读取触点开关的初始状态，从而相应设置 Characteristic::ContactSensorState 的初始值
   * 示例：`sensorState=new Characteristic::ContactSensorState(toggleSwitch->position()==SpanToggle::OPEN);`

### *SpanUserCommand(char c, const char \*desc, void (\*f)(const char \*buf [,void \*obj]) [,void \*userObject])* <a name="spanusercommandchar-c-const-char-s-void-fconst-char-v"></a>

创建此**类**的实例会在 HomeSpan 命令行界面（CLI）中添加用户自定义命令，其中：

  * *c* 为用户自定义命令的单字母名称
  * *desc* 为用户自定义命令的描述，在用户向 CLI 输入 '?' 时显示
  * *f* 是指向调用该命令时执行的用户自定义函数的指针。*f* 允许采用的形式为：
    1. `void f(const char *buf)`，或
    1. `void f(const char *buf, void *obj)`
  * *userObject* 是指向任意对象的指针，使用 *f* 的第二种形式时，HomeSpan 将其作为第二个参数传递给函数 *f*。注意，使用第一种形式的 *f* 时包含 *userObject* 会产生错误；同样，使用第二种形式的 *f* 时省略 *userObject* 也会产生错误
  * 提示：*f* 的第一种形式在内部声明为 `std::function<void(const char *buf)>`，因此用户可以选择将 *f* 定义为*带变量捕获*的内联 Lambda 函数（除非另有说明，所有其他 HomeSpan 回调，包括上面 *f* 的第二种形式，均允许使用 Lambda 函数，但*不*允许任何变量捕获）
    * 示例：`new SpanUserCommand('N',"<name> - rename NeoPixel",[this](const char *buf){cfgName.setString(buf+1);});` 

要通过 CLI 调用自定义命令，请在单字母名称 *c* 前加上 '@'。这样 HomeSpan 就可以将用户自定义命令与内置命令区分开。例如：

```C++
new SpanUserCommand('s', "save current configuration", saveConfig);
...
void saveConfig(const char *buf){ ... };
```

这会向 CLI 添加描述为 "save current configuration" 的新命令 '@s'，调用时会执行用户自定义函数 `void saveConfig(const char *buf)`。参数 *buf* 指向在 CLI 中 '@' 之后输入的所有字符所组成的数组。这允许用户通过 CLI 向用户自定义函数传递参数。例如，在 CLI 中输入 '@s123' 后，调用 saveConfig 时将 *buf* 设置为 "s123"。

采用第二种参数形式时，HomeSpan 将另一个对象传递给函数 *f*。例如：

```C++
struct myConfigurations[10];
new SpanUserCommand('s', "<n> save current configuration for specified index, n", saveConfig, myConfigurations);
...
void saveConfig(const char *buf, void *obj){ ... do something with myConfigurations ... };
```

可以用于在仅使用 '@s' 命令调用时保存 *myArray* 中的所有元素，或者根据命令中添加的索引只保存一个元素，例如使用 '@s34' 保存 *myArray* 中的第 34 个元素。用户需要在函数 *f* 内创建所有必要的逻辑，以解析和处理通过 *buf* 传递的完整命令文本，以及处理通过 *obj 传递的任何内容。

要创建多个用户自定义命令，只需创建多个 SpanUserCommand 实例，每个都拥有自己的单字母名称。注意，在 SpanUserCommand 的某个实例中重复使用相同的单字母名称，会覆盖之前使用该字母的任何实例。

## 自定义特征和自定义服务宏 <a name="custom-characteristics-and-custom-services-macros"></a>

### *CUSTOM_CHAR(name,uuid,perms,format,defaultValue,minValue,maxValue,staticRange)*
### *CUSTOM_CHAR_STRING(name,uuid,perms,defaultValue)*
### *CUSTOM_CHAR_DATA(name,uuid,perms)*
### *CUSTOM_CHAR_TLV8(name,uuid,perms)*

创建可以添加到任何服务中的自定义特征。“家庭”App 通常忽略自定义特征，但其他第三方应用（比如 *Eve for HomeKit*）可能会使用它们。第一种形式应用于创建数值型特征（例如 UINT8、BOOL 等）；第二种形式用于 STRING 型特征；第三种形式用于 DATA 型（即字节数组）特征；第四种形式用于 TLV8 型（即*结构化*字节数组）特征。参数如下（注意，不应在任何宏参数中使用引号，应用于 STRING 型特征的 *defaultValue* 除外）：

* *name* - 自定义特征的名称。它将被添加至 Characteristic 命名空间，因此可采用与任何 HomeSpan 特征相同的方式访问。对于非 ASCII 字符，使用 UTF-8 编码的字符串。
* *uuid* - 制造商定义的特征 UUID。必须是以下两种形式之一：
  * *恰好* 36 个字符，格式为 XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX，其中 *X* 代表有效的十六进制数字，或者
  * 一个格式为 XXXXXXXX 的单独十六进制数，*不超过 8 位*，且无前导零
* *perms* - 权限相加列表。有效值为 PR、PW、EV、AA、TW、HD 和 WR（例如 PR+PW+EV）
* *format* - 对于数值型特征，指定数字格式。有效值为 BOOL、UINT8、UINT16、UNIT32、UINT64、INT 和 FLOAT。不适用于 STRING、DATA 或 TLV8 特征宏
* *defaultValue* - 指定未在实例化期间定义特征值时的默认值。不适用于 DATA 或 TLV7 特征宏。
* *minValue* - 指定有效值的默认最小范围，可能可以通过调用 `setRange()` 覆盖。不适用于 STRING、DATA 或 TLV8 特征宏
* *maxValue* - 指定有效值的默认最大范围，可能可以通过调用 `setRange()` 覆盖。不适用于 STRING、DATA 或 TLV8 特征宏
* *staticRange* - 如果 *minValue* 和 *maxValue* 为静态值，无法通过调用 `setRange()` 覆盖，则设置为 *true*。如果允许调用 `setRange()`，则设为 *false*。不适用于 STRING、DATA 或 TLV8 特征宏

作为示例，下面第一行创建了名为 "Voltage" 的自定义特征，其 UUID 代码可以被 *Eve for HomeKit* App 识别。参数表明该特征为只读（PR），且启用了通知（EV）。允许值的默认范围为 0-240，默认值为 120。范围*可以*通过后续调用 `setRange()` 覆盖。下面第二行创建了一个自定义的只读 String 型特征：

```C++
CUSTOM_CHAR(Voltage, E863F10A-079E-48FF-8F27-9C2605A29F52, PR+EV, UINT16, 120, 0, 240, false);
CUSTOM_CHAR_STRING(UserTag, AAAAAAAA-BBBB-AAAA-AAAA-AAAAAAAAAAAA, PR, "Tag 123");
...
new Service::LightBulb();
  new Characteristic::Name("Low-Voltage Lamp");
  new Characteristic::On(0);
  new Characteristic::Brightness(50);
  new Characteristic::Voltage(12);      // adds Voltage Characteristic and sets initial value to 12 volts
  new Characteristic::UserTag();        // adds UserTag Characteristic and retains default initial value of "Tag 123"
```

请注意，自定义特征必须在全局级别创建（即不能在 `setup()` 内部），并且需要在调用 `homeSpan.begin()` 之前创建

> 高级提示 1：遇到无法识别的自定义特征时，*Eve for HomeKit* 会提供一个*通用控件*，允许你与在 HomeSpan 中创建的任何自定义特征交互。特征名称将根据上述 *name* 参数显示，允许范围也会根据 *minValue* 和 *maxValue* 参数设定。你可以通过 `setDescription()` 方法覆盖特征的显示名称，也可以通过 `setRange()` 和 `setUnit()` 方法覆盖其范围和单位。

> 高级提示 2：DATA 格式目前未被“家庭”App 的任何原生特征使用，但它是 HAP-R2 规范的一部分。HomeSpan 包含该格式是因为 *Eve for HomeKit* 等其他应用确实使用这类特征来实现超出“家庭”App 的功能，因此提供给高级用户进行实验。

> 高级提示 3：使用多文件程序时，如果在多个文件中定义同一个自定义特征，编译器会抛出 "redefinition error"（重定义错误）。为避免此错误，并允许在多个文件之间使用相同的自定义特征，请在每个包含之前已定义自定义特征的*重复*定义的文件内，在 `#include "HomeSpan.h"` *之前*添加 `#define CUSTOM_CHAR_HEADER` 这一行。

### *CUSTOM_SERV(name,uuid)*

创建供第三方应用（如 *Eve for HomeKit*）使用的自定义服务。自定义服务会在原生 Apple“家庭”App 中显示为标记 "Not Supported"（不支持）的磁贴，但除此之外该服务会被“家庭”App 安全地忽略。参数如下（注意，两个宏参数均不应加引号）：

* *name* - 自定义服务的名称。它将被添加到 Service 命名空间，以便采用与任何 HomeSpan 服务相同的方式访问。例如，当 *name*="Vent" 时，HomeSpan 将 `Service::Vent` 识别为一个新的服务类
* *uuid* - 制造商定义的服务 UUID。必须*恰好*包含 36 个字符，格式为 XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX，其中 *X* 代表有效的十六进制数字。根据 HAP-R2 第 6.6.1 节中的详细说明，必要时需添加前导零

自定义服务可同时包含自定义特征与标准 HAP 特征，但由于服务本身为自定义服务，即使其中包含某些标准 HAP 特征，“家庭”App 也会忽略整个服务。注意，自定义服务必须在调用 `homeSpan.begin()` 之前创建

关于使用 ***CUSTOM_SERV()*** 和 ***CUSTOM_CHAR()*** 宏创建可由 *Eve for HomeKit* 识别的压力传感器配件的完整示例，可在 Arduino IDE 的 [*File → Examples → HomeSpan → Other Examples → CustomService*](../examples/Other%20Examples/CustomService) 下找到。

## 其他宏

### *SPAN_ACCESSORY(NAME)*

一个“便捷”宏，实现以下在创建配件时非常常用的代码片段：

```C++
new SpanAccessory();
 new Service::AccessoryInformation();
 new Characteristic::Identify();
 new Characteristic::Name(NAME);   // included only in the second form of the macro
```

## 用户可自定义的宏

### *#define REQUIRED VERSION(major,minor,patch)*

如果在主程序中通过 `#include "HomeSpan.h"` 包含 HomeSpan 库*之前*定义了 REQUIRED，则除非包含的版本等于或晚于通过 VERSION 宏指定的版本，否则 HomeSpan 会抛出编译时错误。示例：

```C++
#define REQUIRED VERSION(1,3,0)   // throws a compile-time error unless HomeSpan library used is version 1.3.0 or later
#include "HomeSpan.h"
```

---

[↩️](../README.md#resources) 返回欢迎页面
