# WiFi 和以太网连接

HomeSpan 可以通过 WiFi 或以太网连接至家庭网络。HomeSpan 所支持的所有 ESP32 芯片均内置 WiFi，因此无需额外硬件。只有少数 ESP32 开发板配备以太网接口（如 [Silicognition wESP32](https://wesp32.com)），因此其他开发板使用以太网连接时需要额外的硬件（如 [Adafruit Ethernet FeatherWing](https://www.adafruit.com/product/3201)）。

## HomeSpan WiFi 连接

除非 HomeSpan 检测到你已安装并配置以太网接口（见下文），否则它默认使用 WiFi 连接至家庭网络。  为建立连接，HomeSpan 需要网络的 SSID 和密码（即“WiFi 凭据”），并将这些信息保存在非易失性存储 (NVS) 中，即使断电也不会丢失。  启动时，HomeSpan 会检查 NVS 中是否存有 WiFi 凭据。  如果找到，就使用这些凭据建立 WiFi 连接。  如果没有，HomeSpan 将向串口接口输出消息（如果设备连接了计算机），同时让 HomeSpan 状态 LED 闪烁（如果你添加了该 LED），指示你需要提供 WiFi 凭据。  有以下三种方法：

1. **通过串口监视器输入 WiFi 凭据**

    * 如果设备通过 USB 连接至计算机，可以在串口监视器的命令行界面（即“CLI”）中输入 'W'。  HomeSpan 会扫描周围 WiFi 环境并显示找到的所有网络 SSID。  然后，你可以选择所需的 SSID 或手动输入，并提供其密码。  HomeSpan 会将这些信息存储在 NVS 中，重启，然后使用这些 WiFi 凭据连接至你的网络。

1. **通过 HomeSpan 设置接入点输入 WiFi 凭据**

    * 如果设备未连接至计算机，但你已添加 HomeSpan 控制按钮和 HomeSpan 状态 LED，则可以激活 HomeSpan 命令模式（详见[用户指南](UserGuide.md)），并启动 HomeSpan 设置接入点。这样将在设备上启动一个带有强制门户的 WiFi 接入点，用于提供 HomeSpan 设置网页表单，以便输入家庭网络的 WiFi 凭据。  输入完成后，HomeSpan 使用这些凭据连接至网络；若连接成功，则将凭据保存在 NVS 中，重启并按前述方式继续运行。  需要注意以下几点：

      * 也可以通过在 CLI 中输入 'A' 来启动 HomeSpan 设置接入点。  不过，此方法主要用于测试，因为如果设备已经通过 USB 连接至计算机，直接使用上述 'W' 方法即可
      * 可以使用以下 homeSpan 方法更改 HomeSpan 设置接入点的名称、密码和超时时间：`setApSSID()`、`setApPassword()` 和 `setApTimeout()`（有关所有 homeSpan 方法的详细信息，请参阅 [API 参考](Reference.md)页面）
      * 如果在程序中添加 homeSpan 的 `enableAutoStartAP()` 方法，启动时若在 NVS 中未找到任何 WiFi 凭据，HomeSpan 将*自动*启动设置接入点
      * 如果不喜欢 HomeSpan 设置接入点的外观和使用体验，可以通过在程序中实现 homeSpan 的 `setApFunction()` 方法，自行创建让 HomeSpan 获取 WiFi 凭据的方式
      * Apple 确实有一种更可靠的方法，可让基于 WiFi 的 HomeKit 设备从 iPhone 无缝获取 WiFi 凭据；但 HomeSpan 无法使用，因为 Apple 将该方法限定为仅供获得许可的商业 HomeKit 设备使用
    
1. **在 HomeSpan 程序中硬编码 WiFi 凭据**

    * 如果不喜欢上述任一方法，可以选择使用 homeSpan 的 `setWifiCredentials()` 方法将 WiFi 凭据直接硬编码到程序中，不过出于安全考虑，这并不是推荐做法。

当 HomeSpan 尝试使用 WiFi 凭据连接家庭网络时，会发出请求并等待响应。  如果一定时间后还未连接，它会再次发出请求并等待更久的响应时间。  每次尝试失败后，HomeSpan 会按照指定模式增加等待时间，完成此模式后再循环。  默认模式是先等待 5 秒，然后依次为 8、14、22、36 和 60 秒，再从 5 秒重新开始。  如有需要，可以使用 homeSpan 的 `setConnectionTimes()` 方法创建自己的请求/响应等待时间模式。

连接成功后，如果连接中断，HomeSpan 将自动管理所有重连操作（采用与上文相同的请求/响应等待模式）。  如果启用了 Web 日志记录，所有断开连接和重新连接事件都会记录在日志中。

#### 与 WiFi Mesh 网络配合使用

如果家庭网络使用具有多个共享同一 SSID 的接入点的 Mesh 路由器，HomeSpan 会自动连接 RSSI 信号最强的接入点。  作为可选功能，可以将 homeSpan 的 `enableWiFiRescan()` 方法添加至程序，让 HomeSpan 定期重新扫描 WiFi 网络，检查是否存在具有相同 SSID 且信号更强的接入点。  如果找到，HomeSpan 将断开与当前接入点的连接，并重新连接到信号更强的接入点。  HomeSpan 会在串口监视器和 Web 日志（如已启用）中指示当前所连接的特定接入点的 BSSID（即 6 字节 MAC 地址）。  作为可选功能，可以使用 homeSpan 的 `addBssidName()` 方法将 BSSID 映射到自定义显示名称。  指定后，HomeSpan 会在日志文件中的所有 BSSID 旁显示这些名称，方便追踪当前正在使用的接入点。

#### 与企业级 WiFi 网络或特殊 WiFi 配置配合使用

HomeSpan 内部使用 Arduino-ESP32 库的全局 `WiFi` 对象管理 WiFi 连接，并使用 `WiFi.begin()` 方法发起连接。  此方法假定要连接的是需要 SSID 和密码的标准 WiFi 网络。  如果尝试连接企业级 WiFi 网络，或在连接 WiFi 网络时存在其他特殊配置要求（例如改变 WiFi 天线功率），则可以通过在程序中实现 homeSpan 的 `setWifiBegin()` 方法来创建自定义的 "begin" 函数，让 HomeSpan 改为调用该函数。

#### 连接回调

如果需要在 WiFi 连接建立（或断开后重新建立）时调用其他任何函数，无论是调用一次还是每次都调用，均可在程序中实现 homeSpan 的 `setConnectionCallback()` 方法。

#### WiFi 频段：2.4 GHz 与 5.0 GHz

HomeSpan 支持的所有 ESP32 芯片均包含 2.4 GHz WiFi 射频模块，这是大多数更重视覆盖范围而非速度的物联网设备的默认频段。  不过，ESP32-C5 芯片还包含 5.0 GHz WiFi 射频模块。  要在 ESP32-C5 上启用 5.0 GHz 频段，请将以下内容添加至程序的 `setup()` 函数：

```
WiFi.STA.begin();
WiFi.setBandMode(WIFI_BAND_MODE_5G_ONLY);
```
注意，只有 Arduino-ESP32 Core 3.3.0 或更高版本支持 `setBandMode()`。

## HomeSpan 以太网连接

HomeSpan 利用 Arduino-ESP32 库的全局 `ETH` 对象管理以太网连接，因此支持 Arduino-ESP32 库所支持的任何以太网硬件板。  要建立以太网连接，只需在程序的 `setup()` 部分中调用 `homeSpan.begin()` 之前添加 `ETH.begin()`。  根据正在使用的具体以太网接口或外部扩展板，`ETH.begin()` 函数需要不同的参数。  请查阅以太网接口/扩展板附带的说明，并参考 Espressif 在 Arduino-ESP32 库中提供的以太网示例，为你的硬件板确定正确的参数。

无需在 HomeSpan 程序中添加任何内容来告知它你将使用以太网连接而非 WiFi。  相反，启动时，如果 HomeSpan 检测到某个以太网接口设备已使用 `ETH.begin()` *正确*配置并初始化，HomeSpan 将自动切换至“以太网模式”，并通过以太网而非 WiFi 完成与家庭网络之间的所有通信。  注意，在启动时，HomeSpan 切换至“以太网模式”不要求以太网线缆已经插入路由器。

不过，如果 HomeSpan 因某些原因无法自动检测出已配置的以太网接口，或者使用 `ETH.begin()` 初始化以太网接口的操作是在 Arduino 主 `setup()` 函数之外进行的，则可以在调用 `homeSpan.begin()` 之前调用 `homeSpan.useEthernet()`，强制 HomeSpan 使用以太网模式而非 WiFi。

此外，可以调用 `homeSpan.setEthernetTimeout()`，使 HomeSpan 在指定时间内未检测到以太网连接时，自动从以太网故障切换至 WiFi。  例如，如果启用了以太网接口但网线未插入路由器，就会触发此切换。

#### 连接回调

与 WiFi 连接类似，HomeSpan 会自动处理所有以太网断开连接/重新连接操作（例如拔出以太网线缆后再次插入路由器，或路由器本身重启），并将此类事件记录在 Web 日志中（如果已启用）。  同样，要在以太网连接建立（或断开后重新建立）时运行自定义函数，无论是运行一次还是每次都运行，均可在程序中实现 homeSpan 的 `setConnectionCallback()` 方法。

## IPv6 兼容性

Arduino-ESP32 库及 Espressif IDF 原生支持同时使用 IPv4 和 IPv6 地址，不过除非启用 IPv6 地址，否则任何给定程序默认仅使用 IPv4。[^ipv6]  要在 ESP32 的 WiFi 接口上启用 IPv6 地址，请在程序中添加 `WiFi.enableIPv6()`。  要在 ESP32 的以太网接口上启用 IPv6 地址，请在程序中添加 `ETH.enableIPv6()`。

[^ipv6]:IPv4 地址长度为 4 字节，通常写成以句点分隔的 4 个十进制数字（从 0-255），例如 192.168.1.10。  IPv6 地址长度为 16 字节，通常写成由冒号分隔的 8 组各 2 字节的数字，例如 2001:0db8:85a3:0000:0000:8a2e:0370:7334。  按照惯例，通常省略每个 2 字节组中的前导零，并且可用 "::" 缩写最长的*连续*零值组，例如：2001:db8:85a3::8a2e:370:7334。 

启用 IPv6 地址后，HomeSpan 将自动处理从 IPv4 或 IPv6 地址接收的所有 HTTP 请求。  注意，ESP32 在连接网络时通常只从路由器收到一个 IPv4 地址，但可能收到最多三个 IPv6 地址：一个*链路本地地址*、一个*唯一本地地址*和一个（可选的）*全球地址*。  获取 IPv4 和 IPv6 地址的确切顺序并不确定，设备每次重启并尝试连接至网络时都可能改变。

HomeSpan 在收到第一个 IP 地址（无论 IPv4 还是 IPv6）时就认为网络连接已建立，并且*仅在收到第一个地址时调用一次*通过 `homeSpan.setConnectionCallback()` 设置的用户自定义回调函数。  HomeSpan 在收到任何其他 IP 地址时不会调用回调，但会在每次获取 IP 地址时创建一条 Web 日志记录（同时向串口监视器报告）。[^events]

[^events]:如果需要对网络连接事件进行更高级的回调处理，例如在获取*每个* IP 地址时（而不仅仅是第一个地址）调用某个函数，请使用 Arduino-ESP32 内置的网络事件处理方法：`WiFi.onEvent()` 和 `ETH.onEvent()`，或更通用的 `Network.onEvent()`。

此外，HomeSpan 在串口监视器或 Web 日志中显示设备 IPv4 地址时，也会一并报告其 IPv6 *唯一本地地址*。  如果尚未启用 IPv6 寻址，或者虽已启用但未获取 IPv6 *唯一本地地址*，则 IPv6 地址将显示为 "::"。

---

[↩️](../README.md#resources)返回欢迎页面
