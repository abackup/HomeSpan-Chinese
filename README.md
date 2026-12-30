个人翻译的 [HomeSpan 2.1.9](https://github.com/HomeSpan/HomeSpan)（家庭互联框架）（最新版正在翻译中），请前往原文 [下载](https://github.com/HomeSpan/HomeSpan/releases) 体验。

# 欢迎！

欢迎使用 HomeSpan - 这是一个稳定可靠且极其易用的 Arduino 库，用于创建自己的基于 [ESP32](https://www.espressif.com/en/products/modules/esp32) 的 HomeKit 设备，整个开发过程均可在 [Arduino IDE](http://www.arduino.cc) 中完成。

HomeSpan 针对在 Arduino IDE 环境中运行的 Espressif ESP32 微控制器，提供了面向微控制器的 Apple HomeKit 配件协议规范第 R2 版 ([HAP-R2](../master/docs/HAP-R2.pdf) 的实现。  HomeSpan 可通过家庭 WiFi 网络直接与 HomeKit 配对，无需任何外部网桥或组件。  借助 HomeSpan，你可以充分利用 ESP32 的 I/O 功能，开发自定义控制软件和/或硬件，通过 iPhone、iPad 或 Mac 上的“家庭”App，或者使用 Siri 自动控制外部设备。)，专为在 Arduino IDE 中运行的乐鑫 ESP32 微控制器设计。HomeSpan 通过家庭无线网络与 HomeKit 配对，无需任何外部网桥。

### 要求

|组件 | 要求 | 参见注释 |
|---|:---:|:---:|
|当前 HomeSpan 生产版本 | **2.1.9** | - |
|支持的芯片 | **ESP32、S2、S3、C3 、C5和 C6** | [^8266] |
|最低要求 [Arduino-ESP32 核心](https://github.com/espressif/arduino-esp32) | **3.3.9** | [^fail] |
|已通过 HomeSpan 全面测试的最新核心版本 | **4.0.0** | [^tested] |
|最小闪存分区大小 | **1.9MB** | - |
|推荐分区方案 | **最小 SPIFFS（1.9MB APP，带 OTA）** | [^partition] |
| HomeKit 家庭中枢 | **HomePod 或 Apple TV** | [^homehub] |

[^8266]:HomeSpan 无法在 ESP-8266 上运行，但 HomeSpan 的配套库 [SpanCast](https://github.com/HomeSpan/SpanCast) 完全支持将 ESP-8266 设备用作 HomeSpan 的远程传感器

[^fail]:当前正式发布的 HomeSpan 在低于所列最低版本的任何 Arduino-ESP32 核心中均无法编译。  不过，早期版本的 HomeSpan 可以在较早版本的核心中编译并运行。  每个发行版本对应的 [HomeSpan 分支](https://github.com/HomeSpan/HomeSpan/branches/all) 下的 README 文件均详细说明了该版本可使用的核心版本

[^tested]: 更高版本可能可以正常运行，但（目前）尚未经过测试。  请注意，HomeSpan *不* 支持使用 Arduino-ESP32 核心的 alpha、beta 或预发布候选版本 - 仅对核心的正式发布版本进行测试。

[^homehub]: Apple 的 HomeKit 架构要求[使用家庭中枢](https://support.apple.com/en-us/HT207057)（HomePod 或 Apple TV），才能确保所有 HomeKit 设备（包括基于 HomeSpan 的设备）完整、正常地运行。  ***不支持在没有家庭中枢的情况下使用 HomeSpan。***

[^partition]: 此建议以配备 4MB 闪存的 ESP 设备为前提。  对于配备 8MB 或更多闪存的设备，可以选择任何至少提供 1.9MB APP 空间和 1.9MB OTA 空间（如使用 OTA）的分区方案

### HomeSpan 主要特点

- 提供自然、直观且**非常**易于使用的框架
- 采用独特*以服务为中心*的方法创建 HomeKit 设备
- 充分利用广受欢迎的 Arduino IDE
- 完全符合 HAP-R2 标准
- 数十种集成 HomeKit 服务
- 支持附件模式和桥接模式
- 支持使用设置码或二维码配对
- 支持通过同 WiFi和以太网连接
- 支持 IPv4 和 IPv6 地址的双协议栈

### 面向 HomeSpan 开发者

- 充分利用 Arduino 串口监视器
  - 实时、易于理解的诊断
  - 完整呈现底层的每一项 HomeKit 操作、数据请求和数据响应
  - 提供包含多种信息查询、调试和配置命令的命令行接口
- 内置数据库验证，确保配置满足所有 HAP 要求
- 提供利用 ESP32 的 16 通道 PWM 外设的专用类，便于控制：
  - LED 亮度（包括自动渐变）
  - 舵机
- 集成按钮和拨动开关功能，支持单击、双击和长按：
  - 将 ESP32 引脚连接到地或 VCC 的物理按钮
  - 连接到 ESP32 引脚的触摸板/传感器（用于支持触摸板的 ESP32 设备）
- 集成对 ESP32 片上遥控外设的访问功能，便于生成红外（IR）和射频（RF）信号
- 提供用于控制单线和双线可寻址 RGB LED 及 LED 灯带的专用类
- 提供用于控制步进电机的专用类，使其能够在后台平稳运行而不影响 HomeSpan
- 提供专用配套库，借助 ESP-NOW 实现 ESP32 设备之间无缝的点对点通信
- 集成 Web 日志功能，用于记录用户自定义日志消息
- 提供带有大量注释的教程示例程序，涵盖 HomeSpan 基础知识至 HomeKit 高级主题
- 提供其他示例和项目，展示 HomeSpan 的实际应用
- 提供完整的文档，详细介绍 HomeSpan API 的各个方面

### 面向 HomeSpan 最终用户

- 内置 WiFi 接入点和 Web 界面，使最终用户（非开发者）能够：
  - 使用自己的家庭 WiFi 凭据配置 Homespan
  - 创建自己的 HomeKit 配对设置代码
- 提供状态 LED 和控制按钮，使最终用户能够：
  - 强制解除设备与 HomeKit 的配对
  - 恢复出厂设置
  - 启动 WiFi 接入点
- 独立、详细的最终用户指南

## ❗最新更新 - HomeSpan 2.1.9 (2026年12月27日)

### 新功能

* **隆重推出 SpanCast！**
  * HomeSpan 的全新独立配套库，使用 ESP-NOW 在设备之间实现无缝的点对点通信
  * 与 HomeSpan 现有的 **SpanPoint** 类相比具有显著优势，包括：
    * 完全支持 ESP32 *和* ESP8266 设备
    * 更可靠的 WiFi 同步机制
    * 更多队列管理和单设备加密设置选项
    * **最重要的是 --- 用户*无需*知道任何设备的 MAC 地址，也无需在任何示例程序中硬编码 MAC 地址！**
  * 有关详细信息和完整文档，请参阅 HomeSpan 的 [SpanCast 代码仓库](https://github.com/HomeSpan/SpanCast)
  * 另请参阅新的 [RemoteSensors](docs/Tutorials.md#remotesensors) 示例，该示例演示如何使用 **SpanCast** 创建与 HomeKit 相连的远程模拟空气质量传感器
  * ❗请注意，**SpanPoint** 现已在 HomeSpan 中标记为**弃用**，并将在未来的版本中从库中移除。  请改用 **SpanCast**
  
* **新增在第一种形式的 `SpanUserCommand()`（不包含用户自定义参数的形式）中使用*带变量捕获*的内联 Lambda 函数的能力**
  * 其他 HomeSpan 回调函数，包括第二种形式的 `SpanUserCommand()`（包含用户自定义参数的形式），一直都允许使用 Lambda 函数，但*不支持*任何变量捕获
  * 允许通过 `this` 指针捕获对象，并随后引用对象成员
  * 示例：`new SpanUserCommand('N',"<name> - rename NeoPixel",[this](const char *buf){cfgName.setString(buf+1);});`
  * 详细信息请参阅 [API 参考](docs/Reference.md)

* **新增以太网 → WiFi 自动故障切换机制**
  * 新增可选的 *homeSpan* 方法 `setEthernetTimeout()`，如果正在使用以太网，但在指定时间内未检测到网络连接（例如网线未连接），该方法将自动禁用以太网接口并切换至 WiFi
  * 详细信息请参阅 [API 参考](docs/Reference.md)

### 规范符合性更新

* **审查、测试并更新了教程页面上的每一个示例，以确保符合 iOS 27 中 HomeKit 的重大变更。值得注意的变更包括：**
  * “家庭”App 现在默认将任何包含多个配件的示例程序中的第一个配件视为网桥配件，这意味着所有多配件示例程序都必须配置为网桥。  HomeSpan 已更新：如果示例程序包含多个配件却未配置为网桥，将发出警告
  * “家庭”App 不再为配件卡片创建任何默认名称，也不再将 `homeSpan.begin()` 的第二个参数中指定的设备名称复制为第一个配件的名称。  这大大简化了配件命名，但要求每个配件都包含 `Name()` 特征，并将其置于 `AccessoryInformation()` 服务中

* **解决了 Arduino-ESP32 Core 4.0.0 中因 IDF 从 5.x 迁移至 6.x 而引起的相应破坏性变更**
  * 由于 IDF 6 将 Mbed TLS 库从 3.x 升级至 4.x，不再提供通用哈希函数的访问接口，因此将对 Mbed TLS 库（包含于 IDF）中通用 SHA512 和 SHA256 哈希函数的所有调用替换为 Sodium 库中的等效函数 
  * 对 RFControl、PWM、Pixel 和触摸传感器代码进行了小幅更新，以适配 Espressif 在 IDF 6 中删除的关键结构体字段和关键宏
    * ❗请注意：IDF 6 中删除 `SOC_TOUCH_SENSOR_NUM` 宏导致 Arduino-ESP32 4.0.0 的触摸传感器代码无法正常运行。  其他人已发现此问题，并提交了用于修复该问题的 PR (https://github.com/espressif/arduino-esp32/pull/13182)。  如果你的示例程序使用触摸传感器，请暂时使用 Core 3.3.13。
  
* ❗**最低 Core 版本要求更新**
  * 请注意，HomeSpan 2.1.9 要求 Arduino-ESP32 Core 3.3.9 或更高版本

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
