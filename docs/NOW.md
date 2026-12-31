> [!WARNING]
> **SpanPoint** 类已由 **SpanCast** 取代，后者是一套 *独立的配套库*，可在 HomeSpan 的 [SpanCast 代码仓库](https://github.com/HomeSpan/SpanCast) 获取，相比 SpanPoint 有显著改进。SpanPoint 本身已在代码中标记为 **弃用**，并将在未来版本中从 HomeSpan 移除。  **请改用 SpanCast。**

# SpanPoint: ESP32 设备之间的点对点通信

SpanPoint 是 HomeSpan 对乐鑫 ESP-NOW 协议的易用实现。  SpanPoint 基于 ESP32 设备的 MAC 地址，直接在设备之间对小型、固定大小的消息执行双向点对点通信，而无需中央 WiFi 网络。  SpanPoint 也可以在配置为远程设备的 ESP-8266 上使用。

要在任意两台设备之间建立连接，只需在每台设备上实例化一个 SpanPoint 对象，该对象引用另一台设备的 MAC 地址，并指定各设备预计向对方发送及从对方接收的消息大小（可能不同）。

SpanPoint 会创建管理消息流所需的所有内部数据队列，配置 ESP-NOW 对所有消息通信进行加密，并自动设置 ESP-NOW 用于传输的 WiFi 信道，以满足同样通过中央 WiFi 网络连接到 HomeKit 的任何设备所需的信道。

SpanPoint 是 HomeSpan 主库的一部分，通过在程序开头附近添加 `#include "HomeSpan.h"` 即可使用。  SpanPoint 类及其所有方法的详细说明如下。

## *SpanPoint(const char \*macAddress, int sendSize, int receiveSize [, int queueDepth=1 [, boolean useAPaddress=false]])*

创建此 **类** 的实例后，设备便可向另一 ESP32 设备上的“互补” *SpanPoint* 实例发送消息，和/或从其接收消息。  各参数及其未指定时的默认值如下：

  * *macAddress* - 要发送数据和/或接收数据的 *另一台* 设备的 MAC 地址，采用标准的 6 字节格式 "XX:XX:XX:XX:XX:XX"，其中每个 XX 代表从 00 到 FF 的单个两位十六进制字节
  * *sendSize* - 从此设备向 *另一台* 设备发送的任何消息大小（以字节为单位）。允许范围为 0 到 200，其中数值 0 用于向 SpanPoint 指示你将 **不会** 使用 `send()` 从此设备向 *另一台* 设备传输任何消息
  * *receiveSize* - 此设备从 *另一台* 设备接收的任何消息的大小（以字节为单位）。  允许范围为 0 到 200，其中数值 0 用于向 SpanPoint 指示你将 **不会** 使用 `get()` 读取从 *另一台* 设备传输到此设备的任何消息
  * *queueDepth* - 用于存储此设备已从 *另一台* 设备接收、但尚未使用 `get()` 读取的 *receiveSize* 字节消息的预留队列深度。未指定时默认值=1，应该足以满足大多数应用。  详情见下文的 `get()`
  * *useAPaddress* - SpanPoint 通常通过 ESP32 的 WiFi 工作站 (STA) 接口使用 STA MAC 地址通信。  将 *useAPaddress* 设置为 *true*，可使 SpanPoint 改为通过 ESP32 的 WiFi 接入点 (AP) 接口，使用 AP MAC 地址通信。  使用 ESP-8266 作为远程设备时需要这样做（见下文）。  未指定时默认值为 *false*

在 CLI 中输入 ‘i’，即可在串口监视器中显示程序内所有已实例化的 SpanPoint 对象、上述指定的参数，以及各远程设备应当使用的、用于连接回 HomeSpan 主设备的特定 MAC 地址

> 如果分别在两台设备上创建的 SpanPoint 对象所指定的 MAC 地址指向对方设备，并且一台设备上 SpanPoint 对象的 *sendSize* 和 *receiveSize* 分别与 *另一台* 设备上 SpanPoint 对象的 *receiveSize* 和 *sendSize* 相匹配，则将这两个对象视为“互补”。但有一个例外：无论 *另一台* 设备上的值是什么，总是允许将 *sendSize* 或 *receiveSize* 中的其中一个设置为零

在以下情况下，SpanPoint 会在实例化期间抛出致命错误并停止程序：
  * 指定的 *macAddress* 格式不正确，或
  * *sendSize* 或 *receiveSize* 设置为大于 200 的值，或
  * *sendSize* 和 *receiveSize* 均设置为 0，因为既不传输也不接收数据的 SpanPoint 没有任何用途

**以下 SpanPoint 方法用于在一台设备上的 SpanPoint 对象与 *另一台* 设备上的互补 SpanPoint 对象之间传输和接收消息：**

* `boolean send(const void *data)`

  * 利用 *data* 所指向的数据（可能是标准数据类型，例如 *uint16_t*，或者是用户定义的 *struct*），向 *另一台* 设备传输消息
  * 要传输的 *data* 元素大小必须与创建 SpanPoint 对象时指定的 *sendSize* 参数相匹配
  * 如果传输成功，则返回 **true**；如果传输失败，则返回 **false**。  请注意，只要设备能够根据 MAC 地址找到并连接到 *另一台* 设备，即认为传输成功，而不论另一台设备是否具有相应的 SpanPoint 对象
  
* `boolean get(void *dataBuf)`

  * 检查 SpanPoint 的内部消息队列中是否收到了来自 *另一台* 设备的消息
  * 如果没有可用消息，则此方法返回 **false**，且 *dataBuf* 不变
  * 如果有可用消息，该消息将从内部消息队列中 **移入** *dataBuf*，且该方法返回 **true**
  * 消息大小始终等于创建 SpanPoint 对象时指定的 *receiveSize* 参数，因此请确保 *dataBuf* 足够大，可以存储此类消息

请注意，不论是否调用 `get()` 方法，只要 (a) 内部队列中还有空间，且 (b) 接收到的消息大小与实例化相关 SpanPoint 对象时指定的 *receiveSize* 参数相匹配，SpanPoint 都会将其从 *其他* 设备接收到的任何 SpanPoint 消息存储在内部队列中。  若接收到消息时内部队列已满，则该消息 *不会* 移入队列，而是会在 `get()` 方法能够读取它之前被丢弃。  为避免此情况，请确保调用 `get()` 的频率高于预计接收消息的频率，或者在实例化 SpanPoint 对象时将 *queueDepth* 参数设置为大于 1 的值。

另请注意，无论队列是否已满，如果接收到的消息大小与此 SpanPoint 对象实例指定的 *receiveSize* 参数不匹配，该消息都会被丢弃。  如果 *receiveSize* 大于零，串口监视器还会输出一条有关大小不匹配的非致命运行时警告。

**SpanPoint 支持的其他方法如下：**

* `uint32_t time()`

  * 返回自 SpanPoint 对象上次接收有效消息以来经过的时间（以毫秒为单位）
  * 有效消息是指能够正确解密且大小与 *receiveSize* 参数匹配的消息，与队列是否有空间存储该消息无关
  * 使用 `get()` 读取队列中的消息对已用时间的计算无影响
  * 此方法通常用于检查发送设备的消息是否已超过预期到达时间（这表明该设备可能存在问题）

* `static void setPassword(const char *pwd)`

  * 此 *可选* **类级别** 方法将用于为所有 SpanPoint 对象生成 ESP-NOW 加密密钥的默认口令由 "HomeSpan" 更改为 *pwd*，后者可以是任意长度的字符串
  * 若使用此方法，必须在实例化任何 SpanPoint 对象 *之前* 调用。  示例：`SpanPoint::setPassword("MyPassword");`
  * 所有通过 SpanPoint 通信的设备之间必须使用相同的口令，否则接收设备无法解密收到的消息

* `static void setEncryption(boolean encrypt)`

  * 此 *可选* **类级别** 方法可以根据 *encrypt* 设置为 *true* 还是 *false* 启用或禁用加密
  * 默认情况下通常会启用加密（使用上述密码）
  * 若使用此方法，必须在实例化任何 SpanPoint 对象 *之前* 调用。  示例：`SpanPoint::setEncryption(false);` 禁用所有 SpanPoint 连接的加密
  * 请注意，这是全局设置 - 如果在主设备上禁用了 SpanPoint 加密，则必须在每台远程设备上同样禁用加密，否则设备之间的通信将失败
  * 启用/禁用加密会影响 ESP32 的 ESP-NOW 功能可以支持的 SpanPoint 连接总数：
    * 启用加密时，ESP32 最多支持 7 条 ESP-NOW 链路（即 7 个 SpanPoint 实例）
    * 禁用加密时，ESP32 最多支持 20 条 ESP-NOW 链路（即 20 个 SpanPoint 实例）

* `static void setChannelMask(uint16_t mask)`

  * 此 *可选* **类级别** 方法将默认信道位掩码由 0x3FFE（即 0011 1111 1111 1110）更改为 *mask*
  * 当 SpanPoint 在传输失败后需要重置 ESP-NOW 信道时，使用信道位掩码限制应尝试哪些 ESP32 WiFi 无线电所支持的标准信道（1-13）
  * 在位掩码中将第 *N* 位设置为 1，其中 N=[1,13]，可启用 WiFi 信道 *N*
  * 在位掩码中将第 *N* 位设置为 0，其中 N=[1,13]，可禁用 WiFi 信道 *N*
  * 示例：`SpanPoint::setChannelMask(1<<1 | 1<<6 | 1<<11);` 使 SpanPoint 在发送消息时仅尝试 WiFi 信道 1、6 和 11
  * 若调用此方法所使用的 *mask* 未启用至少一个信道，此方法将抛出致命错误并停止程序
  * 如果在通过中央 WiFi 网络连接到 HomeKit 的完整 HomeSpan 程序中使用此方法，它对 SpanPoint 没有影响，因为在这些情况下，WiFi 信道必须始终保持为中央 WiFi 网络所要求的信道

## 典型用例

使用 SpanPoint 的主要原因之一是能够部署电池供电的设备。  由于 HomeKit 要求始终在线的 WiFi 连接，因此必须使用市电供电。  但 ESP-NOW 不要求始终连接至中央 WiFi 网络，因此让远程传感器等设备仅由电池供电成为可能。  此类电池供电的“远程设备”可以定期进行本地测量，再通过 SpanPoint 消息将结果传输给由市电供电的“主设备”；该主设备运行的是通过中央 WiFi 网络连接到 HomeKit 的完整 HomeSpan 程序。

此类配置的示例可以在 Arduino IDE 中的 [*File → Examples → HomeSpan → Other Examples → RemoteSensors*](../examples/Other%20Examples/RemoteSensors) 找到。  该文件夹包含以下示例程序：

* *MainDevice.ino* - 完整的 HomeSpan 程序，实现了两个温度传感器配件，但不自行测量温度，而是使用 SpanPoint 读取来自其他远程设备、包含温度更新信息的消息
* *RemoteDevice.ino* - 一个轻量级程序，模拟定期进行温度测量，测量结果随后通过 SpanPoint 传输给主设备
* *RemoteTempSensor.ino* - 与 *RemoteDevice.ino* 类似的轻量级程序，但不模拟温度传感器，而是实现对基于 I2C 的实际 Adafruit ADT7410 温度传感器的使用。  此程序还采用了一些电源管理技术以延长电池续航时间，例如降低 CPU 频率和每次测量后进入深度睡眠模式
* *RemoteDevice8266.ino* - 功能与 *RemoteDevice.ino* 类似，但使用原生 ESP-NOW 命令实现，以便在 ESP8266 设备上运行（因为 HomeSpan 和 SpanPoint 均不支持 ESP8266）。  请注意，在 ESP32 上接收来自 ESP8266 数据的“互补” SpanPoint 对象，必须通过将 SpanPoint 构造函数中的 *useAPaddress* 设置为 *true*，配置为使用 ESP32 的 *AP MAC 地址*（而非 *STA MAC 地址*）

另请参阅 [SpanPointLightSwitch 代码仓库](https://github.com/HomeSpan/SpanPointLightSwitch/tree/main)，其中有一个详细示例，展示如何使用 SpanPoint 在实现两个 HomeKit 灯泡配件的 ESP32“中央中枢”设备、控制一个 LED 的远程 ESP32 设备，以及控制另一个 LED 的独立 ESP8266 设备之间进行 *双向通信*。

---

[↩️](../README.md#resources) 返回欢迎页面
