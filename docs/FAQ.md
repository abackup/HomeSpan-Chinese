# 常见问题

*常见问题的解答，以及对各类值得关注的话题的讨论。*

#### 如何设置我的 WiFi SSID 和密码（即 WiFi 凭据）？

* 虽然商用 HomeKit 设备可以自动从 iPhone 获取 WiFi 凭据，但 Apple 并未在 HomeSpan 使用的非商业版 HomeKit 中提供此机制。  因此，需要通过以下四种方法之一将 WiFi 凭据添加到 HomeSpan 设备中：

  * 在 Arduino IDE 内，只需使用 HomeSpan 命令行接口，在串口监视器中输入 'W'。  HomeSpan 将提示你输入 WiFi SSID 和密码。  只需执行一次此操作，因为 HomeSpan 将你提供的 WiFi 凭据存储在设备的非易失性存储（NVS）中，供每次设备启动时使用。  完整说明请参阅 [HomeSpan CLI](CLI.md)。
  
  * 作为替代方案，特别是在 HomeSpan 设备未连接至计算机时，可以启动 HomeSpan 的临时 WiFi 设置网络，并直接将 WiFi 凭据输入 HomeSpan 提供的临时网页表单。  与上述方法相似，此操作也只需执行一次，因为 HomeSpan 同样会保存通过此方法输入的 WiFi 凭据。  详见 [HomeSpan 用户指南](UserGuide.md#setting-homespans-wifi-credentials-and-setup-code)。

  * 如果确实需要，可以使用 HomeSpan 的 `setWifiCredentials()` 方法直接在程序中以编程方式设置 WiFi 凭据。  不过，**不**建议这样做，因为将敏感密码硬编码到程序中会带来安全风险，通常不是好的做法。  详见 [HomeSpan API 参考](Reference.md)。

  * 最后，对于高级用户，HomeSpan 提供了 API 钩子 `setApFunction()`，可以创建用于输入 WiFi 凭据的自定义方法。  详见 [HomeSpan API 参考](Reference.md)。

#### 将 HomeSpan 设备与 HomeKit 配对所使用的设置代码是什么？

* HomeSpan 的默认设置代码是 466-37-726。  可以（并且应该）使用 HomeSpan 命令行接口将此默认值更改为每台设备独有的保密代码。  只需在串口监视器中输入 'S \<code\>'，或者在使用 HomeSpan 的临时 WiFi 设置网络配置 WiFi 凭据之初，指定所需的设置代码。  也可以使用 HomeSpan 的 `setPairingCode()` 方法在程序中以编程方式设置代码。  不过，将设置代码硬编码到程序中通常被视为安全风险，也不符合 Apple 的 HomeKit 指南。

#### 能否在同一个 HomeKit 网络中使用多台 HomeSpan 设备？

* 可以。多个 ESP32 各自运行独立的 HomeSpan 实例，即可在同一个 HomeKit 网络中使用，前提是每台设备都有唯一的*设备 ID*、唯一的*主机名*和唯一的*显示名称*。  通常，*设备 ID* 由 HomeSpan 在启动时随机生成，因此不同设备之间会自动保持唯一。  另外，除非覆盖默认*主机名*的后缀，否则不同设备的主机名也将保持唯一，因为 HomeSpan 将*设备 ID* 用作*主机名*的后缀。  唯一需要确保的是为每台设备分配不同的*显示名称*。  具体操作详见 [HomeSpan API 参考](Reference.md)。

#### HomeSpan 是否必须使用 HomeKit 家庭中枢，例如 HomePod 或 Apple TV？

* 是的。如果希望 HomeSpan 能够发送通知，例如接触传感器被打开时的状态更新，或温度传感器的更新，就必须使用 HomeKit 家庭中枢。  如果设备只能通过“家庭”App 操作（即没有本地控制按钮），而且不产生任何状态消息，则*可能*不需要 HomeKit 家庭中枢。  请注意，如果希望离开本地 WiFi 网络后通过互联网控制设备，也需要 HomeKit 家庭中枢。  这些要求和条件并非 HomeSpan 特有，而是由于 Apple 更新了 HomeKit 架构（自 iOS 16.4 起），适用于所有商用 HomeKit 设备。

#### HomeSpan 是否支持视频流和音频流？

* 不支持。HomeSpan 不支持流媒体服务，例如音频流管理（Audio Stream Management）、数据流传输管理（Data Stream Transport Management）或摄像头 RTP 管理（Camera RTP Management）。  HomeSpan 支持的所有服务的完整列表请参阅 [HomeSpan 服务与特征](ServiceList.md)。

#### HomeSpan 能否在 PlatformIO 中使用？

* HomeSpan 并未明确支持 PlatformIO，但已有多位用户报告成功在 PlatformIO 中使用 HomeSpan 库。

#### HomeSpan 能否在 ESP8266 设备上运行？

* 不能。HomeSpan 专门为 ESP32 编写，不能在 ESP8266 设备上运行，不过 ESP8266 可以用作远程 [SpanCast](https://github.com/HomeSpan/SpanCast) 设备。

#### 如何读取 [OTA](OTA.md) 文档中提到的 HomeSpan MDNS 广播？

* HomeSpan 使用 MDNS（多播 DNS）广播希望与 HomeSpan 配对的控制器所需的各种 HAP 信息。  Apple 使用 *Bonjour* 一词指代 MDNS，并最初在 Safari 中提供了 Bonjour“浏览器”，但后来已经停用。  不过，还有多种可在 Mac 和 iPhone 上运行的免费 MDNS 浏览器，例如 [Discovery - DNS-SD Browser](https://apps.apple.com/us/app/discovery-dns-sd-browser/id1381004916?mt=12)。  你可以在名为 *_hap._tcp.* 的 MDNS 服务下找到所有 HomeSpan 设备以及可能拥有的其他 HomeKit 设备。  HomeSpan 广播的字段包含 HAP（HAP-R2，表 6-7）要求的全部数据元素以及 HomeSpan 的三个附加字段：

  * *hspn* - 用于编译程序的 HomeSpan 库版本号
  * *sketch* - 程序版本号，由 `homeSpan.setSketchVersion(const char *)` 指定，如果没有指定版本，则为 *n/a*
  * *ota* - *yes* 或 *no*，取决于是否使用 `homeSpan.enableOTA()` 方法为程序启用了 OTA 

#### HomeSpan 是否支持电视服务？

* 支持。  尽管 Apple 未公开相关文档，且其并非 HAP-R2 的正式组成部分，HomeSpan 也支持 HomeKit 电视控制功能。  详见 [电视服务](TVServices.md)。

#### 能否通过蓝牙使用 HomeSpan？

* 不能。  HomeSpan 不支持 Apple HAP-R2 协议中通过蓝牙实现 HomeKit 连接的方式。  但如果需要，仍可使用设备上的蓝牙无线模块进行与 HomeKit 无关的其他连接。

#### 能否使用以太网连接代替 WiFi 连接来使用 HomeSpan？

* 可以，前提是使用 HomeSpan 2.0.0 或更新版本，并且所使用的以太网开发板受 Arduino-ESP32 库支持。  用户需负责为其特定以太网开发板指定恰当的参数，在程序的 `setup()` 部分调用 Arduino 库的 `ETH.begin()` 函数来建立以太网连接。  启动时，如果 HomeSpan 检测到以太网接口设备已正确配置并被发现（即使以太网线尚未插入），它将自动切换至“以太网模式”，使用以太网代替 WiFi 与家庭网络进行所有双向通信。

#### HomeSpan 是否支持 SPI 和 I2C？

* 支持。标准 Arduino 库 `SPI.h` 和 `Wire.h` 均可在 HomeSpan 环境中正常工作。  通常，从 SPI 或 I2C 设备读取数据的代码在 HomeSpan 服务的 `loop()` 方法中实现，而任何初始化工作都在该服务的构造函数中完成。  示例请参阅 [TemperatureSensorI2C](https://github.com/HomeSpan/TempSensorI2C)。

#### 能否为 HomeSpan 添加 Web 服务器？

* 可以，前提是使用标准 ESP32-Arduino 库（例如 `WebServer.h`）实现 Web 服务器。关于如何轻松将 Web 服务器集成到 HomeSpan 中，请参阅 [ProgrammableHub](../examples/Other%20Examples/ProgrammableHub) 示例。  此项目还涵盖各类其他高级主题，包括 TCP 槽位管理、动态创建配件以及将任意数据保存到 ESP32 的 NVS 中。

#### 能否向 HomeSpan 添加*自定义*服务和特征？

* 可以。HomeSpan 包含两个易用的宏，可用于定义 HAP-R2 中规定的内容之外的自定义服务和特征。  详情及演示如何操作的示例请参阅 [HomeSpan API 参考](Reference.md#custom-characteristics-and-custom-services-macros)。  请注意，创建的任何新特征都会被“家庭”App *完全忽略*。  同样，创建的任何新服务都会在“家庭”App 中显示于标有“不支持”的卡片上。  Apple ***并未***提供任何机制来扩展“家庭”App 本身的功能。  不过，自定义服务和特征可用于专门为这些额外功能设计的第三方应用程序。  例如，*Eve for HomeKit* App 不仅能正确处理 HAP-R2 中定义的所有服务和特征，*还*能处理多种专为 Eve 产品设计的附加服务和特征。  如果知道这些附加服务和特征的 UUID 代码，就可以将其添加到 HomeKit 中，并像使用 HAP-R2 服务和特征一样在 Eve App 内使用它们。

#### HomeSpan 是否可用于商业设备？

* 不能，创建商业设备需要 MFi 许可。HomeSpan 使用 Apple 的 HAP-R2 规范开发，此规范由 Apple 提供给[不会分发或销售的非商业设备](https://developers.apple.com/homekit/faq/)。  虽然我认为商业版规范在功能上相同，但 HAP-R2 和 MFi 的配对协议之间有一个细微但关键的区别。请注意，当配对 HomeSpan 设备（或任何基于 HAP-R2 的设备，例如 Apple HAP-R2 ADK、Espressif 非商业版 ADK、HomeBridge 等）时，iPhone 上的“家庭”App 会将设备标记为未经认证，并要求你授权继续配对。该设备未经认证的警告消息不会出现在商业设备上，推测原因是 Apple 向获许可方提供了 iPhone 可以识别的专用 MFi 授权代码。

#### 为什么“家庭”App 显示不支持门铃服务？

* 尽管 HAP-R2 中未对此作出说明，但门铃服务似乎是设计用于与其他服务（例如锁具机构）配合使用的。  如果添加第二个服务，“家庭”App 将显示适当的卡片（例如门锁），门铃则成为第二项服务。  不过，仍然可以独立使用门铃服务 --- 即使“家庭”App 显示不支持，按下设备上的按钮也会按预期正确触发 HomePod 的铃声。

#### 如何在程序中读取当前日期和时间？

* 使用 `homeSpan.enableWebLog()` 启用 HomeSpan Web 日志时，HomeSpan 可自动获取本地时区的当前日期和时间。请注意，即使不启用 Web 日志本身，也可使用此命令设置日期和时间（操作详情参阅 [HomeSpan API 参考](Reference.md)）。  获取日期和时间后，可以在需要时使用 Arduino-ESP32 内置的 `getLocalTime(struct tm *info)` 命令，将当前日期和时间填充至 *info*。  请注意，*info* 采用[标准 Unix](https://man7.org/linux/man-pages/man0/time.h.0p.html) `struct tm` 格式，可轻松按如下方式解析：

```C++
struct tm myTime;        // create a tm structure
getLocalTime(&myTime);   // populate the tm structure with current date and time

// print the individual elements of the tm structure (see standard Unix tm structure for details)

Serial.printf("Current Date = %02d/%02d/%04d\n", myTime.tm_mon+1, myTime.tm_mday, myTime.tm_year+1900);
Serial.printf("Current Time = %02d:%02d:%02d\n", myTime.tm_hour, myTime.tm_min, myTime.tm_sec);
```
#### 编译时出现 "Sketch Too Big"（程序过大）错误

* 由于 Arduino-ESP32 开发板管理器的体积增大，HomeSpan 程序已无法放入默认（Default）分区方案，因为该方案仅为 App 分区分配 1.3MB。  必须使用更大的分区方案来编译 HomeSpan 程序，例如提供 1.9MB 分区的 Minimal SPIFFS。  可以在 Arduino IDE 的 Tools（工具）菜单中选择此分区方案（或任何具有足够大的 App 或 OTA 分区、可容纳你的程序的其他方案）。

* 请注意，无法通过 OTA 更改远程设备上的分区方案。  设备必须通过 USB 连接至计算机。  如果在 Arduino IDE 中更改分区表，并通过 OTA 将程序上传至远程设备，远程设备将忽略更改分区表的请求；如果程序对于远程设备上的原分区表来说过大，则不会保存新程序。  要解决此问题，需要通过 USB 将设备连接至计算机，更改分区表，然后上传。更改分区表后，即可断开连接并再次使用 OTA。
  
---


[↩️](../README.md#resources) 返回欢迎页面
