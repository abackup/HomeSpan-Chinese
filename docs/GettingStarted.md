# HomeSpan 入门

本页面提供分步说明，介绍如何获取和配置开发 HomeSpan 设备所需的全部软件和硬件。  具有 Arduino 和/或 ESP32 使用经验的用户可能可以跳过部分步骤。

#### 第 1 步：安装 Arduino IDE

由于 HomeSpan 是专为 Arduino 集成开发环境设计的库，第一步是从 [Arduino 软件页面](https://www.arduino.cc/en/software) 下载并安装此 IDE 的最新版本。  如果你有编写 Arduino 程序的经验，就会很熟悉 HomeSpan 所用的标准 Arduino setup() 和 loop() 函数，以及始终存在的 *\*.ino* 文件。  如果你从未为 Arduino 编程，可以先阅读 [Arduino IDE 指南](https://www.arduino.cc/en/Guide/Environment)（也可以试用几个 Arduino 示例），然后再开始使用 HomeSpan 编程。

#### 第 2 步：安装 Arduino-ESP32 Core

Arduino IDE 内置编译器以及对各种 Arduino 开发板（例如 Arduino Uno 和 Arduino Nano）的支持。  但 IDE 本身并不支持 ESP32 编程。  幸运的是，该 IDE 允许下载并安装其他微控制器（包括 ESP32）的*核心支持包（Core）*，从而可以在 Arduino 环境中对其编程。  关于 Arduino-ESP32 Core 的详细说明，以及如何使用 [Arduino IDE 开发板管理器](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html#installing-using-arduino-ide) 在 Arduino IDE 内轻松安装和保持更新，请参阅 [Espressif Arduino-ESP32](https://github.com/espressif/arduino-esp32) GitHub 页面。

#### 第 3 步：安装 HomeSpan

HomeSpan 以标准 Arduino 库的形式打包，可以通过 Arduino IDE 自动安装，也可以通过 GitHub 手动安装。

* 若要自动安装，请在 Arduino IDE 菜单栏中选择 *Sketch → Include Library → Manage Libraries...*（项目 → 加载库 → 管理库），打开 Arduino 库管理器。  然后在搜索框中输入 *HomeSpan*，从下拉列表中选择最新版本，并点击 `Install`（安装）按钮。  Arduino 库管理器将自动下载并安装你选定的版本。现在即可使用 HomeSpan 及其所有教程示例程序。

* 若要手动安装，请先将 [最新版本](https://github.com/HomeSpan/HomeSpan/releases/latest) 的 *Source Code (zip)*（源代码压缩包）下载到桌面。操作系统是将其保持为 zip 格式，还是保存到桌面时自动解压，都没有关系。  接下来，在 Arduino IDE 的顶部菜单栏中选择 *Sketch → Include Library → Add .ZIP Library...*（项目 → 加载库 → 添加 .ZIP 库），并导航至桌面文件夹，其中应能看到刚刚下载的 HomeSpan 软件包（zip 文件或文件夹）。  选中软件包（不要打开），点击 `Choose`（选择）。  这会让 Arduino IDE 将 HomeSpan 软件包复制到其库子文件夹。  现在即可将 HomeSpan 作为标准 Arduino 库使用（桌面上的软件包已不再需要，可将其删除）。

#### 第 4 步：获取 ESP32 开发板

大多数电子爱好者网站均提供多种配置的 ESP32 开发板，例如 [Adafruit](https://www.adafruit.com) 和 [Sparkfun](https://www.sparkfun.com)。  关于 HomeSpan 支持的 ESP32 开发板列表，请参阅 HomeSpan 主 [欢迎页面](../README.md)。

#### 第 5 步：安装所需的 USB 驱动程序

ESP32 开发板通常通过 USB 进行串行编程。  大多数 ESP32 开发板都配有专用芯片，用于将 ESP32 使用的串行 UART 信号转换为可在计算机与开发板之间传输的 USB 信号，通常使用标准 USB 线缆。  根据 ESP32 开发板使用的具体 USB-UART 芯片，可能需要单独安装驱动程序。  开发板制造商应提供如何下载和安装适用于你的操作系统的所需驱动程序的说明。

#### 第 6 步：为你的第一台 HomeSpan 设备编程

继续操作之前，可以先阅读 [HomeSpan 概览](Overview.md) 页面。  也可以直接使用 HomeSpan 的一个内置教程示例程序为设备编程：

* 将 ESP32 开发板插入计算机的空闲 USB 端口
* 启动 Arduino IDE
* 加载 HomeSpan 的一个教程示例程序（例如 *File → Examples → HomeSpan → 01-SimpleLightBulb*）
* 将开发板设置为与你的 ESP32 开发板相匹配（例如 *Tools → Board → ESP32 Arduino → Adafruit ESP32 Feather*）
* 打开 Arduino 串口监视器（*Tools → Serial Monitor*）
* 编译并上传 HomeSpan 程序（*Sketch → Upload*）

编译和上传完成后，HomeSpan 将在 Arduino 串口监视器中输出多种初始诊断消息，并报告已准备就绪。  恭喜！  你刚刚完成了第一台 HomeSpan 设备的编程。

#### 第 7 步：配置并配对 HomeSpan 设备

虽然设备现在已经完成编程并且能够正常运行，但在将它与你的 HomeKit 账户配对之前，还需要配置 WiFi 凭据和 HomeKit 设置代码。  关于如何通过 Arduino 串口监视器配置 HomeSpan，请参阅 HomeSpan 的 [命令行接口 (CLI)](CLI.md) 页面。  设备连接至 WiFi 网络后，即可通过 iPhone 上的“家庭”App 将 HomeSpan 配对！

## 添加控制按钮和状态 LED（*可选*）

除了能够使用 [HomeSpan CLI](CLI.md) 通过 Arduino 串口监视器配置 HomeSpan 设备外，HomeSpan 还提供另一种方法，让最终用户能够配置不连接计算机的独立 HomeSpan 设备。  此方法需要安装两个外部组件：

1. 一个常开单极按钮，用作 HomeSpan 控制按钮，以及
1. 一个 LED（带限流电阻），用作 HomeSpan 状态 LED。

控制按钮应安装在地线与 ESP32 上任何可用作输入的引脚之间。  为了告知 HomeSpan 选择了哪个引脚，必须在程序顶部附近调用 `homeSpan.setControlPin(pin)` 方法（详见 [HomeSpan API 参考](Reference.md)），否则 HomeSpan 会认为**未**安装控制按钮。

同样，状态 LED 可连接到 ESP32 上任何可用作输出的引脚（并通过适当阻值的限流电阻接地）。  为了告知 HomeSpan 选择了哪个引脚，必须在程序顶部附近调用 `homeSpan.setStatusPin(pin)` 方法，否则 HomeSpan 会认为**未**安装状态 LED。  请注意，某些 ESP32 开发板内置 LED --- 如果是普通的开关型 LED，完全可以将其用作状态 LED。  如果内置 LED 是 RGB NeoPixel，或希望使用外接 RGB NeoPixel 作为状态 LED，请改为调用 `homeSpan.setStatusPixel(pin)` 方法，此时 HomeSpan 将使用其 NeoPixel 驱动程序控制状态 LED。

如何使用控制按钮和状态 LED 配置独立的 HomeSpan 设备，包括启动 HomeSpan 的设置接入点以配置设备的 WiFi 凭据和 HomeKit 设置代码，均在 [HomeSpan 用户指南](UserGuide.md) 中有完整说明。

## 下一步？

如果尚未阅读 [HomeSpan API 概览](Overview.md) 页面，现在就应阅读，以便充分了解用于开发 HomeSpan 程序的框架。

接下来，探索教程示例程序，上传其中几个，看看它们如何工作。示例从简单逐渐变得复杂，带你了解 HomeSpan 的所有功能和特性。  在此过程中，你还会学到许多 HomeKit 使用技巧。  所有内置示例的概述请参阅 [HomeSpan 教程](Tutorials.md)。  在程序中发现不理解的内容？  请访问 [HomeSpan API 参考](Reference.md)，查看所有 HomeSpan 对象、函数和方法的详细说明。  有更一般性的问题？  请查看 [HomeSpan 常见问题](FAQ.md) 页面或 [讨论](https://github.com/HomeSpan/HomeSpan/discussions) 及 [问题反馈](https://github.com/HomeSpan/HomeSpan/issues) 页面是否已有解答。  若没有，欢迎加入讨论并提出新问题。

准备开始创建自己的 HomeSpan 程序了吗？  请查看 [HomeSpan 服务与特征](ServiceList.md) 页面，其中列出了 HomeSpan 支持的所有 HomeKit 服务和特征，以及 [HomeSpan 配件类别](Categories.md) 页面，其中列出了所有支持的 HomeKit 类别。  此外，不要忘记将 Apple 的 HomeKit 配件协议规范第 R2 版（HAP-R2）作为查询每项服务和特征详细信息的主要参考资料。

开发程序时，请记得利用 Arduino 串口监视器。  HomeSpan 会输出大量诊断信息，有助于调试程序并监控 HomeSpan 设备的各个方面。  还可以通过串口监视器使用 [HomeSpan 命令行接口 (CLI)](CLI.md) 控制 HomeSpan 的各个方面，包括配置设备的 WiFi 凭据和 HomeKit 设置代码。

要使用更多高级功能，请查看 [HomeSpan PWM](https://github.com/HomeSpan/HomeSpan/blob/master/docs/PWM.md)、[HomeSpan RFControl](https://github.com/HomeSpan/HomeSpan/blob/master/docs/RMT.md) 和 [HomeSpan Pixels](https://github.com/HomeSpan/HomeSpan/blob/master/docs/Pixels.md) 页面中的教程与详细说明，了解如何使用 HomeSpan 以 PWM 信号控制 LED、灯具和舵机；生成 RF 和 IR 遥控代码以控制家用电器和电视；甚至控制多色 RGB LED 灯带。

最后，将 HomeSpan 设备与计算机断开，并直接使用墙插式电源适配器供电。  毕竟，HomeSpan 设备设计用于独立运行，并连接灯具、风扇、门锁和窗帘等实际电器。  关于最终用户如何在*无需将设备连接至计算机*的情况下操作独立 HomeSpan 设备，并配置其 WiFi 凭据与 HomeKit 设置代码，请参阅 [HomeSpan 用户指南](UserGuide.md)。

---

[↩️](../README.md#resources) 返回欢迎页面
