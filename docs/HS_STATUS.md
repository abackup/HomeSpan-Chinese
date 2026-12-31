# HomeSpan 状态和 HomeSpan 状态 LED

除了跟踪你在 HomeSpan 程序中实现的所有 HomeKit 配件、服务和特征之外，HomeSpan 也会跟踪自己的全局运行状态（例如正在连接 WiFi、正在通过 OTA 更新等）。  当前 HomeSpan 状态以 **HS_STATUS** 类型的 *枚举* 表示，既可以直接从程序中读取，也可以通过设备上实现的 *可选* 状态 LED 的不同闪烁模式直观地显示。  此 LED 可以是简单的模拟单色 LED，也可以是可寻址的像素 LED。许多厂商的 ESP32 开发板上都会集成其中一种或两种 LED，但如果需要，你也可以使用单独的 LED。

要启用 HomeSpan 的状态 LED 功能，只需根据所用 LED 的具体类型，在 HomeSpan 程序开头附近调用 `homeSpan.setStatusPin()` 或任何相关函数。  关于启用不同类型状态 LED 的各种可用选项，请参阅 [API 参考](Reference.md)。

若要从程序中读取状态，请调用 `homeSpan.getStatus()`。  此函数以 `std::pair<HS_STATUS, uint32_t>` 的形式返回一个值 *对*，其中第一个元素表示 HomeSpan 当前的 *状态*，第二个元素表示自 HomeSpan 进入该状态以来的 *持续时间*（以秒为单位）。  每当 HomeSpan 状态发生改变时，此持续时间便会重置为零，也可以通过调用 `homeSpan.resetStatusDuration()` 手动重置。

例如，将以下代码添加到程序的主 `loop()` 中，将监控 HomeSpan 的状态，并在设备尚未配对时每隔 30 秒输出一条警告：

```C++
void loop(){

  homeSpan.poll();

  auto [ status, duration] = homeSpan.getStatus();        // using "auto" is an easy way to read the data from a function that returns a std::pair
  if(status==HS_PAIRING_NEEDED && duration > 30){         // check that current status has been HS_PAIRING_NEEDED for more than 30 second  
    Serial.printf("Warning: HomeSpan is not paired.\n");  // print warning message
    homeSpan.resetStatusDuration();                       // re-start the status duration timer
  }  
}
```

除了直接读取 HomeSpan 状态，还可以使用 `homeSpan.setStatusCallback(void (*func)(HS_STATUS status))` 方法创建一个可选回调函数 *func*，HomeSpan 会在自身状态发生变化时调用此函数。[^setup]  HomeSpan 将一个类型为 **HS_STATUS** 的参数 *status* 传递给 *func*，你可以在回调函数中读取它。  为了便于使用，HomeSpan 还提供了便利函数 `const char* homeSpan.statusString(HS_STATUS s)`，为每种 **HS_STATUS** 类型返回一个预定义字符串。

[^setup]: 请注意，HomeSpan 启动时状态初始化为 *HS_INITIAL_SETUP*，而这一操作本身 *不会* 触发回调。  只有当 HomeSpan 首次从初始状态 *HS_INITIAL_SETUP* 切换至其他状态时才会触发回调，此后每次状态变化都会触发。

例如，下面的代码创建一个可选回调函数，每当 HomeSpan 状态发生变化时，便打印其当前状态：


```C++
#include "HomeSpan.h"

void setup(){
  homeSpan.setStatusCallback(statusUpdate);   // set callback function
  ...
  homeSpan.begin();
  ...
}

// create a callback function that simply prints the pre-defined character string on the Serial Monitor whenever the HomeSpan status changes

void statusUpdate(HS_STATUS status){
  Serial.printf("\n*** HOMESPAN STATUS CHANGE: %s\n",homeSpan.statusString(status));
}
```

当然，也可以在 *func* 中创建其他所需消息或采取任何所需操作，而无需使用 HomeSpan 的预定义字符串。  请注意，HomeSpan 回调还可以接受匿名 *lambda 函数* 作为参数。  例如，下面这一行代码将创建一个回调，每当 HomeSpan 状态发生变化时，便向 Web 日志输出红色格式的日志消息：

```C++
void setup(){
  ...
  homeSpan.setStatusCallback([](HS_STATUS status){WEBLOG("<span style\=\"color:red\">HOMESPAN STATUS: %s</span>",homeSpan.statusString(status));});
  ...
}
```

### HomeSpan 状态类型表

下表列出了所有可能的 HomeSpan **HS_STATUS** 类型、每种类型的预定义字符串（由 `statusString()` 返回），以及启用可选的 HomeSpan 状态 LED 时 HomeSpan 对应状态类型所显示的闪烁模式示意图。  单击任意条目查看更多详细信息。  请注意，所有示意图均缩放为显示每种模式的前 6 秒，这应该始终足以清楚地展示其模式（闪烁次数、持续时间等）。

|HomeSpan 状态 (HS_STATUS)|状态字符串|状态 LED 闪烁模式|
|---|---|---|
|<details><summary>HS_INITIAL_SETUP</summary><i>HomeSpan 正在运行程序 setup() 部分的代码</details>|HomeSpan Initializing（HomeSpan 正在初始化）|<img src="images/ledPatterns/off.svg" width=300>|
|<details><summary>HS_WIFI_NEEDED</summary><i>尚未设置/存储 WiFi 凭据，且没有可用的以太网接口</details>|WiFi Credentials Needed（需要 WiFi 凭据）|<img src="images/ledPatterns/slowSingleBlink.svg" width=300>|
|<details><summary>HS_WIFI_SCANNING</summary><i>HomeSpan 正在扫描（或重新扫描）WiFi 网络接入点</details>|WiFi Scanning Started（WiFi 扫描已启动）|<img src="images/ledPatterns/longTripleBlink.svg" width=300>|
|<details><summary>HS_WIFI_CONNECTING</summary><i>HomeSpan 正尝试连接到所存储的 WiFi 凭据中指定的 WiFi 网络</details>|WiFi Connecting（WiFi 正在连接）|<img src="images/ledPatterns/slowFlashing.svg" width=300>|
|<details><summary>HS_ETH_CONNECTING</summary><i>HomeSpan 正尝试通过已配置的以太网接口连接到以太网网络</details>|Ethernet Connecting（以太网正在连接）|<img src="images/ledPatterns/slowFlashing.svg" width=300>|
|<details><summary>HS_PAIRING_NEEDED</summary><i>HomeSpan 已连接网络，但设备尚未与 HomeKit 配对</details>|Device not yet Paired（设备尚未配对）|<img src="images/ledPatterns/slowDoubleBlink.svg" width=300>|
|<details><summary>HS_PAIRED</summary><i>HomeSpan 已连接网络且设备已与 HomeKit 配对，但没有活动的 HomeKit 连接</details>|Paired and waiting for HomeKit（已配对，正在等待 HomeKit）|<img src="images/ledPatterns/slowDoubleBlinkInverted.svg" width=300>|
|<details><summary>HS_CONNECTED</summary><i>HomeSpan 已连接网络，设备已与 HomeKit 配对，并且至少有一个活动的 HomeKit 连接</details>|Device is Connected to HomeKit（设备已连接 HomeKit）|<img src="images/ledPatterns/on.svg" width=300>|
|<details><summary>HS_ENTERING_CONFIG_MODE</summary><i>用户已请求设备进入命令模式</details>|Entering Command Mode（正在进入命令模式）|<img src="images/ledPatterns/rapidFlashing.svg" width=300>|
|<details><summary>HS_CONFIG_MODE_EXIT</summary><i>HomeSpan 处于命令模式，并指定“退出命令模式”为选项</details>|1. Exit Command Mode（1. 退出命令模式）|<img src="images/ledPatterns/fastBlink1.svg" width=300>|
|<details><summary>HS_CONFIG_MODE_REBOOT</summary><i>HomeSpan 处于命令模式，并指定“重启”为选项</details>|2. Reboot Device（2. 重启设备）|<img src="images/ledPatterns/fastBlink2.svg" width=300>|
|<details><summary>HS_CONFIG_MODE_LAUNCH_AP</summary><i>HomeSpan 处于命令模式，并指定“启动接入点”为选项</details>|3. Launch Access Point（3. 启动接入点）|<img src="images/ledPatterns/fastBlink3.svg" width=300>|
|<details><summary>HS_CONFIG_MODE_UNPAIR</summary><i>HomeSpan 处于命令模式，并指定“取消设备配对”为选项</details>|4. Unpair Device（4. 取消设备配对）|<img src="images/ledPatterns/fastBlink4.svg" width=300>|
|<details><summary>HS_CONFIG_MODE_ERASE_WIFI</summary><i>HomeSpan 处于命令模式，并指定“清除 WiFi 凭据”为选项</details>|5. Erase WiFi Credentials（5. 清除 WiFi 凭据）|<img src="images/ledPatterns/fastBlink5.svg" width=300>|
|<details><summary>HS_CONFIG_MODE_EXIT_SELECTED</summary><i>用户已选择“退出命令模式”</details>|Exiting Command Mode...（正在退出命令模式...）|<img src="images/ledPatterns/rapidFlashing.svg" width=300>|
|<details><summary>HS_CONFIG_MODE_REBOOT_SELECTED</summary><i>用户已从命令模式中选择“重启”</details>|Rebooting Device...（正在重启设备...）|<img src="images/ledPatterns/rapidFlashing.svg" width=300>|
|<details><summary>HS_CONFIG_MODE_LAUNCH_AP_SELECTED</summary><i>用户已从命令模式中选择“启动接入点”</details>|Launching Access Point...（正在启动接入点...）|<img src="images/ledPatterns/rapidFlashing.svg" width=300>|
|<details><summary>HS_CONFIG_MODE_UNPAIR_SELECTED</summary><i>用户已从命令模式中选择“取消设备配对”</details>|Unpairing Device...（正在取消设备配对...）|<img src="images/ledPatterns/rapidFlashing.svg" width=300>|
|<details><summary>HS_CONFIG_MODE_ERASE_WIFI_SELECTED</summary><i>用户已从命令模式中选择“清除 WiFi 凭据”</details>|Erasing WiFi Credentials...（正在清除 WiFi 凭据...）|<img src="images/ledPatterns/rapidFlashing.svg" width=300>|
|<details><summary>HS_REBOOTING</summary><i>HomeSpan 正在重启设备</details>|REBOOTING（正在重启）|<img src="images/ledPatterns/off.svg" width=300>|
|<details><summary>HS_FACTORY_RESET</summary><i>HomeSpan 正在对设备执行恢复出厂设置操作</details>|Performing Factory Reset...（正在恢复出厂设置...）|<img src="images/ledPatterns/off.svg" width=300>|
|<details><summary>HS_AP_STARTED</summary><i>HomeSpan 设置接入点已启动，但尚无客户端连接</details>|Access Point Started（接入点已启动）|<img src="images/ledPatterns/rapidDoubleBlink.svg" width=300>|
|<details><summary>HS_AP_CONNECTED</summary><i>HomeSpan 设置接入点正在运行，并有一个客户端连接</details>|Access Point Connected（接入点已连接）|<img src="images/ledPatterns/mediumDoubleBlink.svg" width=300>|
|<details><summary>HS_AP_TERMINATED</summary><i>HomeSpan 设置接入点已终止运行</details>|Access Point Terminated（接入点已终止运行）|<img src="images/ledPatterns/rapidFlashing.svg" width=300>|
|<details><summary>HS_OTA_STARTED</summary><i>HomeSpan 正在接收无线软件更新（OTA）</details>|OTA Update Started（OTA 更新已启动）|<img src="images/ledPatterns/mediumTripleBlink.svg" width=300>|

### 高级用例

* 如果你的 HomeSpan 设备连接了文本显示器，请将代码添加到上述回调函数中，使其向用户显示 HomeSpan 状态消息。
* 不启用 HomeSpan 状态 LED，而是通过在回调函数中添加自定义逻辑，实现自己的 LED 闪烁模式，使用不同颜色等。

### 通过重启解决“家庭”App 中的“无响应”问题

HomeSpan 设备通过 WiFi 或以太网连接到你的网络后，其状态会变为 *HS_PAIRING_NEEDED* 或 *HS_PAIRED*，具体取决于是否已与 HomeKit 配对。  如果状态为 *HS_PAIRING_NEEDED*，则会一直保持此状态，直到你使用 iPhone 上的“家庭”App 将设备与 HomeKit 配对。

如果已经完成配对，你的一个或多个 HomeKit 家庭中枢应该会自动检测到 HomeSpan 设备并发起安全连接请求。  这可能发生在设备首次连接网络后的几秒内，也可能需要一两分钟。  当 HomeSpan 成功验证其从 HomeKit 收到的第一个安全连接请求时，HomeSpan 会将状态更改为 *HS_CONNECTED*。  处于该状态时，你应该能够通过“家庭”App 完全控制设备。

如果出于某种原因，HomeKit 关闭了与设备的所有安全连接，但设备仍连接到你的网络且与 HomeKit 保持配对，则 HomeSpan 会将状态重置为 *HS_PAIRED*。 然后等待 HomeKit 请求建立新的安全连接。

因此，HomeSpan 应仅暂时保持 *HS_PAIRED* 状态。  长时间处于 *HS_PAIRED* 状态并不理想，很可能导致“家庭”App 将你的设备显示为“无响应”。  HomeSpan 无法自行解决此问题，因为 HomeKit 不允许设备主动发起与 HomeKit 家庭中枢的连接。  相反，HomeKit 必须向其在家庭网络中发现的每个设备主动发起所有新连接。

以下代码通过监控 HomeSpan 的状态并检查其是否长时间处于 *HS_PAIRED* 状态，为此问题提供了一种可能解决方案。如果是，则认为出现异常并自行重启，希望在重启并重新连接你的网络后，HomeKit 能够与设备重新建立安全连接：

```C++
void loop(){

  homeSpan.poll();

  auto [ status, duration] = homeSpan.getStatus();        // using "auto" is an easy way to read the data from a function that returns a std::pair
  if(status==HS_PAIRED && duration > 120)                 // check if HomeSpan has been waiting more than 2 minutes for a HomeKit connection
    homeSpan.processSerialCommand("R");                   // if so, force HomeSpan to reboot
}
```

---

[↩️](../README.md#resources) 返回欢迎页面
