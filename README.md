个人翻译的 [HomeSpan 2.1.8](https://github.com/HomeSpan/HomeSpan)（家庭互联框架），请前往原文 [下载](https://github.com/HomeSpan/HomeSpan/releases) 体验。

# 欢迎！

欢迎使用 HomeSpan - 一个强大且极其易于使用的 Arduino 库，完全在 [Arduino IDE](http://www.arduino.cc) 内创建你自己的基于 [ESP32](https://www.espressif.com/en/products/modules/esp32) 的 HomeKit 设备。

HomeSpan 实现了以微控制器为中心的 Apple HomeKit 附件协议规范版本 R2 ([HAP-R2](../master/docs/HAP-R2.pdf))，专为在 Arduino IDE 中运行的乐鑫 ESP32 微控制器设计。HomeSpan 通过家庭无线网络与 HomeKit 配对，无需任何外部网桥。通过 HomeSpan，你可以使用 ESP32 I/O 的全部功能来创建自定义控制软件和/或硬件，并能以 iPhone、iPad 或 Mac 上的“家庭”应用或 Siri 自动操作外部设备。

### 要求

|组件 | 要求 | 参见注释 |
|---|:---:|:---:|
|当前 HomeSpan 生产版本 | **2.1.9** | - |
|支持的芯片 | **ESP32、S2、S3、C3 、C5和 C6** | [^8266] |
|最低要求 [Arduino-ESP32 核心](https://github.com/espressif/arduino-esp32) | **3.3.9** | [^fail] |
|最新核心已使用 HomeSpan 进行全面测试 | **4.0.0** | [^tested] |
|最小 Flash 分区大小 | **1.9MB** | - |
|推荐分区方案 | **最小 SPIFFS（1.9MB APP，带 OTA）** | [^partition] |
| HomeKit 中心 | **HomePod 或 Apple TV** | [^homehub] |

[^8266]:HomeSpan 无法在 ESP-8266 上运行；不过，HomeSpan 的配套库 [SpanCast](https://github.com/HomeSpan/SpanCast) 确实提供了全面支持，允许 ESP-8266 设备作为远程传感器供 HomeSpan 使用。

[^fail]: HomeSpan 的当前正式版无法在任何低于最低要求版本的 Arduino-ESP32 核心版本下编译。不过，HomeSpan 的早期版本可以在更早版本的 Arduino-ESP32 核心版本下编译和运行。每个版本的 [HomeSpan 分支](https://github.com/HomeSpan/HomeSpan/branches/all) 下的 README 文件详细说明了该版本可以使用哪个核心版本。

[^tested]: 更高版本可能可以正常运行，但尚未测试。注意：HomeSpan 不支持使用 Arduino-ESP32 核心的 alpha、beta 或预发布候选版本——测试仅在核心的正式版上进行。

[^homehub]: Apple 的 HomeKit 架构[需要使用 Home Hub](https://support.apple.com/en-us/HT207057)（HomePod 或 Apple TV）才能完整正常运行任何 HomeKit 设备，包括基于 HomeSpan 的设备。***不支持在没有 Home Hub 的情况下使用 HomeSpan。***

[^partition]: 此建议假设 ESP 设备具有 4MB 闪存。对于具有 8MB 或更多闪存的设备，您可以选择任何提供至少 1.9MB APP 空间和 1.9MB OTA 空间（如果使用 OTA）的分区方案。

### HomeSpan 亮点

- 提供自然、直观且**非常**易于使用的框架
- 利用独特*以服务为中心*的方法创建 HomeKit 设备
- 充分利用广受欢迎的 Arduino IDE
- 完全符合 HAP-R2 标准
- 数十种集成 HomeKit 服务
- 支持附件模式和桥接模式
- 支持通过与设置码或二维码配对
- 支持与家庭无线网络和以太网连接
- 支持 IPv4 和 IPv6 地址的双栈使用

### 针对 HomeSpan 开发人员

- Arduino 串行监视器的广泛使用
  - 实时、易于理解的诊断
  - 对每个底层 HomeKit 操作、数据请求和数据响应完全透明
  - 具有各种信息、调试和配置命令的命令行界面
- 内置数据库验证，确保配置满足所有 HAP 要求
- 利用 ESP32 的 16 通道 PWM 外设的专用类，可轻松控制：
  - LED 亮度（包括自动淡化）
  - 伺服电机
- 集成按钮和拨动开关功能，支持单击、双击和长按：
  - 将 ESP32 引脚连接到地或 VCC 的物理按钮
  - 连接到 ESP32 引脚的触摸板/传感器（用于支持触摸板的 ESP32 设备）
- 集成对 ESP32 片上远程控制外设的访问，可轻松生成红外和射频信号
- 控制单线和双线可寻址 RGB 和 RGBW LED 和 LED 灯带的专用类
- 专门用于控制步进电机的类，可以在后台平稳运行，而不会干扰 HomeSpan 设备
- 专用配套库，支持在 ESP32 设备之间通过 ESP-NOW 实现无缝的点对点通信
- 用于用户定义的日志消息的集成网络日志
- 带有大量注释的教程示例，将带你体验从 HomeSpan 的基础知识到高级 HomeKit 主题
- 展示 HomeSpan 实现的其他示例和项目
- 一套完整的文档，全面解释了 HomeSpan 的各种 API

### 针对 HomeSpan 终端用户

- 嵌入式无线网络接入点和网络界面，允许最终用户（非开发人员）：
  - 使用自己的家庭无线凭据设置 HomeSpan
  - 创建自己的 HomeKit 配对设置代码
- 状态指示灯和控制按钮，允许最终用户：
  - 强制解除设备与 HomeKit 的配对
  - 执行恢复出厂设置
  - 启动无线网络接入点
- 独立、详细的最终用户指南

## ❗最新更新 - HomeSpan 2.1.8（2026 年4 月 26 日）
 
 ### 新功能

* **更新了 HomeSpan 状态逻辑和功能，以改进诊断**
  * 新增 *HS_STATUS* 枚举类型 **HS_CONNECTED**
    * 反映 HomeSpan 已连接到 WiFi 或以太网、已与 HomeKit 配对，并且与 HomeKit 保持一个或多个安全连接的完整运行状态
    * 在此状态下，状态 LED 常亮
  * 修改了 *HS_STATUS* 枚举类型 **HS_PAIRED**
    * 反映 HomeSpan 已连接到 WiFi 或以太网、已与 HomeKit 配对，但尚未与 HomeKit 建立任何安全连接的潜在“无响应”状态
    * 在此状态下，状态 LED 反向双闪
  * 新增 `std::pair<HS_STATUS,uint32_t> homeSpan.getStatus()` 方法
    * 返回包含以下内容的 *std::pair*：
      * 当前 HomeSpan 状态（*HS_STATUS* 枚举类型）
      * 自 HomeSpan 首次变为该状态以来的持续时间（以秒为单位）
    * 此线程安全方法允许用户从主 `loop()` 循环中主动轮询 HomeSpan 状态和持续时间，作为使用 `homeSpan.setStatusCallback()`（仅在 HomeSpan 状态更改时调用）的替代方案
  * 新增 `void homeSpan.resetStatusDuration()` 方法
    * 此线程安全方法允许用户将当前 HomeSpan 状态持续时间重置为零
  * 完全重写 HomeSpan 状态文档
    * 演示如何使用上述新方法
    * 提供示例，说明如果设备长时间失去安全的 HomeKit 连接，如何使用 `homeSpan.getStatus()` 重启 HomeSpan
    * 添加表格，以图形方式显示每个 HomeSpan 状态的所有状态 LED 指示灯模式
    * 在 HomeSpan 主 README.md 页面中添加指向此文档的直接链接
  * 有关详细信息，请参阅[HomeSpan 状态和状态 LED](docs/HS_STATUS.md)。

* **Web 日志输出改进**
  * 新增**客户端连接表**（输出类似于 's' CLI 命令）
    * 用于诊断 HomeSpan 是否与 HomeKit 建立了任何活动的安全连接
  * 添加了描述性类名，以便与自定义样式表一起使用
    * *body* - 背景和标题文本（为了向后兼容，可以使用 *bod1*）
    * *infoTable* - 提供设备常规信息的顶部表格（为了向后兼容，可以使用 *tab1*）
    * *clientTable* - 新增的列出所有活动客户端连接的表格（为了向后兼容，可以使用 *tab2*）
    * *logTable* - 列出所有单独的 Web 日志条目的底部表格（为了向后兼容，也可以使用 *tab2*）
  * 有关详细信息，请参阅[消息日志](docs/Logging.md)。
 
* **新增了从程序中以编程方式检索 Base64 编码的配对数据的功能**
  * 新增了以下两个方法：
    * `const char* homeSpan.getPairingInfo(char **buf)`
      * 为 *buf* 分配内存，并填充 HomeSpan 的设备配对数据
      * 返回 *buf*，不再需要时必须使用 `free(buf)` 释放内存
    * `const char* Controller::getPairingInfo(char **buf)`
      * 为 *buf* 分配内存，并填充 Controller 的配对数据
      * 返回 *buf*，不再需要时必须使用 `free(buf)` 释放内存
  * 使用这些方法可以复制克隆设备所需的“P”CLI 命令提供的完全相同的配件和控制器配对数据
  * 有关这些方法和克隆的详细信息，请参阅[API 参考](docs/Reference.md)。[配对数据](docs/Cloning.md)页面提供了完整的示例

* **新增 `boolean homeSpan.usingEthernet()` 方法**
  * 如果正在使用以太网接口，则返回 true；如果正在使用 WiFi，则返回 false
* **新增 `homeSpan.setControlTimes(uint32_t comTime, uint32_t resTime)` 方法**
  * 允许用户自定义控制按钮触发命令模式或恢复出厂设置所需的按住时间
* **将 `setVal()` 的超出范围警告重定向到 WEBLOG 而不是 LOG0，以便这些警告同时显示在串口监视器和 Web 日志中**
* **更新 `CUSTOM_CHAR()` 逻辑，以便根据宏中指定的范围和名称自动设置 HAP 范围和 HAP 描述**

有关此版本中包含的所有更改和错误修复的详细信息，请参阅 [发布](https://github.com/HomeSpan/HomeSpan/releases) 更新。


[HomeSpan 更新明细](updatelist.md)

# HomeSpan 资源<a name="resources"></a>

HomeSpan 包括以下文档：

- [HomeSpan 入门](docs/GettingStarted.md) - 设置开发 HomeSpan 设备所需的软件和硬件
- [HomeSpan API 概述](docs/Overview.md) - HomeSpan API 概述，包括开发第一个 HomeSpan 示例的分步指南
- [HomeSpan 教程](docs/Tutorials.md) - HomeSpan 的示例指南
- [HomeSpan 服务和特性](docs/ServiceList.md) - HomeSpan 支持的所有 HAP 服务和特性的列表
- [HomeSpan 附件类别](docs/Categories.md) - HomeSpan 定义的所有 HAP 附件类别的列表
- [HomeSpan 命令行界面](docs/CLI.md) - 配置 HomeSpan 设备的无线凭据，修改其设置代码，监控和更新其状态，并从 Arduino IDE 串行监视器访问详细的实时设备诊断
- [HomeSpan 无线和以太网连接](docs/Networks.md) - HomeSpan 无线网络和以太网连接选项的高级讨论
- [HomeSpan 用户指南](docs/UserGuide.md) - 有关如何配置已编程的 HomeSpan 设备的无线凭据、修改其设置代码以及将设备与 HomeKit 配对的交钥匙式说明。不需要电脑！
- [HomeSpan API 参考](docs/Reference.md) - HomeSpan 库 API 的完整指南
- [HomeSpan 状态和状态 LED](docs/HS_STATUS.md) - 如何以编程方式读取 HomeSpan 的状态并解释状态 LED 的闪烁模式
- [HomeSpan 二维码](docs/QRCodes.md) - 创建并使用二维码来配对 HomeSpan 设备
- [HomeSpan OTA](docs/OTA.md) - 直接从 Arduino IDE 无线更新示例，无需串行连接
- [HomeSpan 看门狗定时器](docs/WDT.md) - 可选的保护功能，如果您的示例长时间挂起或冻结，可以触发自动重启
- [HomeSpan PWM](docs/PWM.md) - 使用 ESP32 的片载 PWM 外设集成控制标准 LED 和伺服电机
- [HomeSpan 射频控制](docs/RMT.md) - 使用 ESP32 的片载 RMT 外设，轻松生成射频和红外遥控信号
- [HomeSpan 灯带](docs/Pixels.md) - 可寻址的单线和双线 RGB 和 RGBW LED 和 LED 灯带的集成控制
- [HomeSpan 控制步进电机](docs/Stepper.md) - 步进电机集成控制，包括 PWM 微步进
- [HomeSpan 电视服务](docs/TVServices.md) - 如何使用 HomeKit 未记录的电视服务和特性
- [HomeSpan 消息日志记录](docs/Logging.md) - 如何生成在 Arduino 串行监视器上显示的日志消息，以及可选地发布到集成的网络日志页面
- [HomeSpan TLV8 特性](docs/TLV8.md) - 用于创建 TLV8 对象以与基于 TLV8 的特性一起使用的类和方法
- [HomeSpan 设备复制](docs/Cloning.md) - 将损坏的设备无缝更换为新设备，而无需重新配对和丢失 HomeKit 自动化
- [HomeSpan 项目](https://github.com/topics/homespan) - HomePan 库的实际应用
- [HomeSpan FAQ](docs/FAQ.md) - 常见问题解答
- [常见问题的解决方案](docs/Solutions.md) - 解决使用/编译 HomeSpan 时的一些常见问题
- [HomeSpan 推荐示例](https://github.com/abackup/HomeSpanReferenceSketches-Chinese) - 一系列独立的参考示例，展示了一些更复杂的 HomeKit 服务，如恒温器和灌溉系统

请注意，所有文档都是受版本控制的，并与每个分支相关联。*master* 分支通常指向最新版本。当可用时，该 *dev* 分支将包含正在开发的代码。

### 配套库

专为配合 HomeSpan 使用而设计的独立库。以下链接指向各自的存储库，其中包含完整的文档和示例：

* [HomeSpan SpanCast](https://github.com/HomeSpan/SpanCast) —— 利用 ESP-NOW 技术，在 ESP32 设备之间实现点对点、双向通信。另请参阅“教程”（Tutorials）页面中的 [RemoteSensors](docs/Tutorials.md#remotesensors) 示例。

# 外部资源

除了 HomeSpan 资源之外，刚接触 HomeKit 编程的开发人员可能会发现 Apple 的 HomeKit 附件协议规范非商业版本 R2 ([HAP-R2](../master/docs/HAP-R2.pdf)) 的第 8 章和第 9 章非常有用。不幸的是， Apple 不再提供这份文件（也许是因为它最后一次更新是在 2019 年 7 月，现在已经有些过时了）。但是，你可以在网络上的其他地方找到此文档的副本。请注意，Apple 并未将 HAP-R2 文档替换为用于非商业版本的任何其他版本，并且 Apple 的开源 [HomeKit ADK](https://github.com/apple/HomeKitADK) 仅反映了原始的 HAP-R2 规格（而不是用于商业设备的 HomeKit 中提供的所有最新服务和特性）。

---

### Matter 和 Thread

由于 HomeSpan 完全围绕 HAP-R2 构建，因此没有计划使 HomeSpan 与 Matter 兼容。此外，Apple 和乐鑫都发布了供公众使用的 Matter SDK，因此无需再额外开发 Matter SDK。

### 反馈或问题？

请将 HomeSpan 的错误报告或其他问题提交至 [Issues](https://github.com/HomeSpan/HomeSpan/issues) 页面。请将有关 HomeSpan 的所有其他问题（使用、功能、规格、示例等）或你对新功能的任何想法、建议或有关 HomeSpan 或 HomeKit 的任何反馈发布到 [Discussion](https://github.com/HomeSpan/HomeSpan/discussions) 页面。对于与特定 HomeSpan 问题或与功能无关的更一般的问题或反馈，你可以直接 [homespan@icloud.com](mailto:homespan@icloud.com) 给我发电子邮件。

### 关于作者

HomeSpan 由 Gregg Berman 开发并持续维护和支持。它最初是为了解决无法用 Siri 操作射频控制的厨房通风罩的麻烦问题。我希望你会发现它很有用，而且使用起来很有趣。

这是我的第二个大型开源项目——我的第一个项目是设计一个开源系统，用于操作铁路模型，仅使用 Arduino Uno 和 Arduino Motor Shield 来生成数字命令和控制 (DCC) 信号。虽然我已经多年没有参与铁路模型爱好的建设，但展示我的原始系统（称为 DCC++）的视频，以及它如何工作的详细教程，仍然可以在 [DCC++ YouTube 频道](https://www.youtube.com/@dcc2840/videos) 上找到。
