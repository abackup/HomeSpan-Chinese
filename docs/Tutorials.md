# HomeSpan 教程

HomeSpan 库包含许多复杂程度逐渐增加的教程示例程序，带你了解 HomeSpan 的所有功能和特性。  这些程序包含大量注释，通过学习所有示例，还可以了解 HomeKit 本身的许多知识。  如果已经将 HomeSpan 加载到 Arduino IDE 中，可在 *File → Examples → HomeSpan*（文件 → 示例 → HomeSpan）中找到这些教程。  每个程序均可直接编译并上传到 ESP32 设备上，以便观察实际运行效果。  也可以点击下面的任意标题，直接在 GitHub 中查看代码。  注意：在探索这些教程之前，可以先阅读 [HomeSpan API 概览](Overview.md)。  这样应该会更容易理解这些教程！

每个示例均设计为在 ESP32 与 HomeKit 配对后运行，以便通过 iPhone、iPad 或 Mac 上的“家庭”App 控制 HomeSpan。  如果探索完一个示例后，想在同一设备上尝试另一个示例，应首先使用“家庭”App 解除设备配对，*然后在串口监视器中输入 'H'*，使 HomeSpan 清除任何剩余配对数据及其 HomeKit 设备 ID。  HomeSpan 随后将重启设备并自动生成*新的*随机 HomeKit 设备 ID。  对程序进行重大更改时，使用 'H' 命令生成新的设备 ID，可以确保“家庭”App 将你的设备视为新设备，而不会依赖它先前为旧设备 ID 对应配置缓存的信息。  关于 'H' 及类似命令的详情，请参阅 [HomeSpan 命令行接口 (CLI)](CLI.md) 页面。

HomeSpan 会生成相当多可能有用的诊断日志消息。  从示例 7 开始，程序本身还会生成特定于示例的日志消息。  在串口监视器中输入 'L0'、'L1' 或 'L2' 可以更改所生成消息的日志级别。  启动时，HomeSpan 默认使用 'L0'，除非像某些示例所展示的那样，在程序中明确将日志级别设置为其他值。  即使在程序中明确设置了日志级别，也依然可以在任何时候通过串口监视器输入 'L0'、'L1' 或 'L2' 进行更改。

示例中介绍的所有函数和方法均在 [HomeSpan API 参考](Reference.md) 中有完整说明。  如果有更深入介绍各示例所展示功能的文档，相应链接也会注明。

>[!NOTE]
> 这些教程已更新，以反映 iOS 27.2 中“家庭”App 的行为。  Apple 不断对“家庭”App 和 HomeKit 的工作方式进行大大小小的更改，很少提前通知，而且经常没有文档说明。  如果发现某个示例未按照教程描述运行，欢迎提交新的 Issue（问题）。

### [示例 1 - SimpleLightBulb](../examples/01-SimpleLightBulb/01-SimpleLightBulb.ino)
第一个示例介绍 HomeSpan 库，并演示如何使用 HomeSpan 配件、服务和特征对象的组合，实现简单的灯光开关控制。  将此程序上传至 HomeSpan 设备，并将设备与家庭配对后，iPhone、iPad 或 Mac 的“家庭”App 中将出现一个新的“灯泡”卡片。虽然该卡片可正常操作（即可以将灯泡的状态更改为“开”或“关”），但我们尚未将实际灯具或 LED 接到 HomeSpan 设备上，所以实际并不会亮起任何东西。  在本示例及接下来的几个示例中，我们将重点学习 HomeKit 控件的不同配置方式。  从示例 5 开始，将 LED 连接到设备上，并介绍真正能够通过“家庭”App 打开和关闭 LED 的方法。  本示例包含以下 HomeSpan API 主题：

* `homeSpan` 全局对象及其 `begin()` 和 `poll()` 方法
* 引用定义在 `Categories::` 命名空间中的 HomeSpan 类别
* 实例化新的 `SpanAccessory` 并为其命名
* 实例化定义在 `Service::` 和 `Characteristic::` 命名空间中的 HomeSpan 服务和特征

另请参阅：[HomeSpan API 概览](Overview.md)

### [示例 2 - CeilingFanWithLights](../examples/02-CeilingFanWithLights/02-CeilingFanWithLights.ino)
示例 2 展示如何通过向单个配件添加多个操作服务来创建多功能配件，例如集成两盏灯的吊扇。  同时演示如何使用可选的 `ConfiguredName()` 特征为每项服务创建自定义名称。

### [示例 3 - AdvancedCeilingFan](../examples/03-AdvancedCeilingFan/03-AdvancedCeilingFan.ino)
示例 3 在示例 2 的基础上增加了用于设置风扇速度、旋转方向和灯光亮度的特征。  本示例新增以下 HomeSpan API 主题：

* 使用 `setRange()` 设置特征的允许取值范围和增量值

### [示例 4 - AccessoryBridges](../examples/04-AccessoryBridges/04-AccessoryBridges.ino)
示例 4 在示例 3 的基础上，在配置中添加三个额外且相互独立的配件，每个配件在“家庭”App 中均有自己的配件卡片。在 HomeKit 术语中，拥有多个配件的设备称为“网桥”设备。  本示例提供创建完全符合规范的网桥设备所需的全部细节，该设备包含一个“网桥”配件和四个独立的操作配件。

### [示例 5 - WorkingLEDs](../examples/05-WorkingLEDs/05-WorkingLEDs.ino)
示例 5 在示例 1 的基础上添加了控制实际连接至 ESP32 的 LED 所需的代码。回想一下，示例 1 中创建了“家庭”App 内用于控制灯光开关的配件卡片的全部功能，尽管它并未实际控制 ESP32 上的任何器件。  为了操控实际设备，需要对 HomeSpan 编程，使其通过在现实中的灯具上执行某种操作，来响应“家庭”App 的“更新”请求。  本示例新增以下 HomeSpan API 主题：

* 从 HomeSpan 基础服务类创建特定于设备的派生服务结构体（类）
* 将派生服务类分别放在其各自的 \*.h 文件中，以提高可读性和可移植性
* 为派生服务实现虚方法 `update()`
* 使用 `SpanCharacteristic *` 指针保存对特征对象的引用
* 使用 `getVal()` 和 `getNewVal()` 方法获取特征的当前值和更新后的新值

### [示例 6 - DimmableLED](../examples/06-DimmableLED/06-DimmableLED.ino)
示例 6 对示例 5 进行修改，使 LED #2 不再仅支持开关，还可以调光。  本示例新增以下 HomeSpan API 主题：

* 通过实例化 `LedPin()` 对象，实现脉宽调制（PWM），控制连接至 ESP32 任意引脚的 LED
* 使用 LedPin 的 `set()` 方法设置 LED 亮度
* 为方便使用，将类似的派生服务类存储于同一个 \*.h 文件中

另请参阅：[脉宽调制](PWM.md)

### [示例 7 - MessageLogging](../examples/07-MessageLogging/07-MessageLogging.ino) <a name="example-7---messagelogging"></a>
示例 7 介绍如何向 HomeSpan 程序添加日志消息。  除了新增日志消息外，配置与示例 6 相同。  本示例新增以下 HomeSpan API 主题：

* 使用 `LOG0()`、`LOG1()` 和 `LOG2()` 宏为不同日志级别创建日志消息
* 使用 `homeSpan.setLogLevel()` 方法设置程序的初始日志级别
* 使用 `updated()` 方法判断 HomeKit 是否已请求更新某项特征
* 使用 `SPAN_ACCESSORY()` 宏替换创建配件及命名时频繁使用的一组常见的 4 行代码

另请参阅：[消息日志](Logging.md)

### [示例 8 - RGB_LED](../examples/08-RGB_LED/08-RGB_LED.ino)
示例 8 演示如何控制共阴极 RGB LED，设置任意颜色和亮度。  本示例新增以下 HomeSpan API 主题：

* 使用 `LedPin::HSVtoRGB()` 将 HomeKit 色相/饱和度/亮度值转换为红色/绿色/蓝色值
* 使用 `getVal()` 的可选模板功能，例如 `getVal<float>()`

### [示例 9 - ServiceLoops](../examples/09-ServiceLoops/09-ServiceLoops.ino)
示例 9 介绍 HomeKit 的*事件通知*，用于实现两个新配件 - 温度传感器和空气质量传感器。  当然，为了本示例的演示目的，不会将这些物理设备实际接到 ESP32 上，而是模拟定期“读取”它们的属性，并将任何变化的值通知 HomeKit。  本示例新增以下 HomeSpan API 主题：

* 在派生服务中实现虚方法 `loop()`
* 使用 `timeVal()` 方法跟踪自上次更新特征以来经过的时间
* 使用 `setVal()` 方法设置特征的值并触发事件通知

### [示例 10 - TargetStates](../examples/10-TargetStates/10-TargetStates.ino)
示例 10 通过实现两个新服务——车库门开门器和电动窗帘，演示如何同时使用 `update()` 和 `loop()` 方法。  两个实例均展示了 HomeKit 的目标状态/当前状态框架。  本示例新增以下 HomeSpan API 主题：

* 使用枚举常量设置表示离散状态（例如“升起中”、“关闭中”）的特征值

### [示例 11 - EmulatedPushButtons](../examples/11-EmulatedPushButtons/11-EmulatedPushButtons.ino)
示例 14 演示如何在服务的 `loop()` 方法中使用 `setVal()` 和 `timeVal()` 方法，在“家庭”App 中创建一个模拟按钮开关的卡片。  在本示例中，按下“家庭”App 中的卡片会使其打开，令 LED 闪烁 3 次，然后关闭（就像实际按钮可能执行的操作）。

### [示例 12 - RealPushButtons](../examples/12-RealPushButtons/12-RealPushButtons.ino)
本示例介绍 HomeSpan 的一项功能，让你轻松将实体按钮连接至 ESP32 设备的任意引脚。  然后可以使用这些按钮手动控制连接至设备的任何电器，例如灯具或风扇。  在本示例中，通过单击、双击和长按的组合，使用 3 个按钮控制 LED 的开关、亮度和“收藏”设置。  每次按下按钮后，都会使用 `setVal()` 方法将事件通知发送回 HomeKit，使“家庭”App 卡片立即反映你对 LED 开关和亮度所做的手动更改。本示例新增以下 HomeSpan API 主题：

* 使用 `SpanButton()` 在 ESP32 任意引脚上创建按钮对象
* 在派生服务中实现虚方法 `button()`
* 解析 SINGLE、DOUBLE 和 LONG（单击、双击、长按）按钮事件

### [示例 13 - ProgrammableSwitches](../examples/13-ProgrammableSwitches/13-ProgrammableSwitches.ino)
示例 13 并未介绍任何新的 HomeSpan 功能，而是展示了 HomeKit 的一项独特功能，可以轻松通过 HomeSpan 使用。在此前所有示例中，我们都使用 ESP32 控制本地电器 - 即直接连接至 ESP32 设备的某个器件。  然后展示了如何通过 HomeKit 的 iOS 或 macOS“家庭”App 控制设备，或者通过直接连接到 ESP32 的本地按钮控制设备。在本示例中则反其道而行之，使用连接至 ESP32 的按钮来控制任意类型的其他 HomeKit 设备。  为此，将使用 HomeKit 的无状态可编程开关服务。

### [示例 14 - LinkedServices](../examples/14-LinkedServices/14-LinkedServices.ino)
示例 14 介绍 HAP 的关联服务概念，并通过实现多喷头淋浴系统演示其用法。本示例新增以下 HomeSpan API 主题：

* 使用 `addLink()` 方法创建关联服务
* 使用 `getLinks()` 方法获取关联服务的向量

这是一个相当复杂的示例，特意采用多种编码风格，以说明 C++ 在 HomeSpan 中声明并创建对象的不同方式。

### [示例 15 - SavingStatus](../examples/15-SavingStatus/15-SavingStatus.ino)
示例 15 通过实现两个可调光 LED，演示如何将特征的值自动保存至设备的非易失性存储（NVS）中，从而在设备断电后的启动过程中恢复这些值。本示例新增以下 HomeSpan API 主题：

* 通过将构造函数的第二个参数设为 `true`，通知 HomeSpan 将特征值存储到 NVS 中

### [示例 16 - WebLog](../examples/16-WebLog/16-WebLog.ino) <a name="example-16---weblog"></a>
示例 16 通过实现两个开关型 LED，演示如何向 HomeSpan 程序添加 Web 日志、如何使用 NTP 时间服务器同步设备内部时钟，以及如何创建自己的 Web 日志消息。  本示例新增以下 HomeSpan API 主题：

* 使用 `homeSpan.enableWebLog()` 方法启用 HomeSpan Web 日志，并指定可选的 NTP 时间服务器
* 使用 `WEBLOG()` 宏创建 Web 日志消息

另请参阅：[消息日志](Logging.md)

### [示例 17 - AdvancedTechniques](../examples/17-AdvancedTechniques/17-AdvancedTechniques.ino)
示例 17 通过实现一个“动态”网桥，介绍多项高级技术，该网桥允许随时*交互式*添加和删除灯具配件，无需重启设备。  本示例新增以下 HomeSpan API 主题：

* 使用 `SpanUserCommand()` 创建自定义 CLI 命令
* 使用 `homeSpan.deleteAccessory()` 动态删除配件
* 使用 `homeSpan.updateDatabase()` 刷新配件数据库（自动更新“家庭”App）
* 使用 `homeSpan.autoPoll()` 在后台实现 HomeSpan 轮询（若有第二个核心，则在第二核心上运行）

### [示例 18 - AccessoryIdentifiers](../examples/18-AccessoryIdentifiers/18-AccessoryIdentifiers.ino)
示例 18 展示如何使用每个配件必需的 AccessoryInformation 服务中始终存在的 Identifier 特征，创建可在设备配对时从“家庭”App 触发的自定义“识别例程”。  本示例不使用任何新的 HomeSpan 方法。

### [示例 19 - TLV8 Characteristics](../examples/19-TLV8_Characteristics/19-TLV8_Characteristics.ino)
示例 22 通过实现 DisplayOrder 特征来演示如何创建并使用基于 TLV8 的特征。该特征用于设定电视服务的输入源在“家庭”App 中显示的顺序。  本示例新增以下 HomeSpan API 主题：

* 使用 HomeSpan 的 TLV8 类创建 TLV8 对象
* 使用 `setTLV()` 更新 TLV8 特征

另请参阅：[TLV8 特征](TLV8.md) 和 [电视服务及特征](TVServices.md)


## 其他示例

以下示例展示了 HomeSpan 文档不同章节引用的各种 HomeSpan 和 HomeKit 功能。  可在 Arduino IDE 的 *File → Examples → HomeSpan → Other Examples*（文件 → 示例 → HomeSpan → 其他示例）中找到这些程序

### [TableLamp](../examples/Other%20Examples/TableLamp/TableLamp.ino)
台灯配件的基本实现。用作 [HomeSpan API 概览](Overview.md) 中的教程

### [RemoteControl](../examples/Other%20Examples/RemoteControl/RemoteControl.ino)
一个独立的示例，展示如何使用 HomeSpan 的 *RFControl* 类生成自定义脉冲序列。  为方便演示，脉冲宽度非常长，适合输出至 LED，以便你可以“看到”脉冲序列。详情参阅 [RF/IR 信号生成](RMT.md) 页面

### [ServoControl](../examples/Other%20Examples/ServoControl/ServoControl.ino)
一种窗帘的实现，使用 HomeSpan 的 *ServoPin* 类控制叶片的水平倾斜角度。详情参阅 [ServoPin](PWM.md#servopinuint8_t-pin-double-initdegrees-uint16_t-minmicros-uint16_t-maxmicros-double-mindegrees-double-maxdegrees)

### [Television](../examples/Other%20Examples/Television/Television.ino)
HomeKit *未公开文档*的电视服务示例，展示如何使用不同特征控制电视电源、输入源和其他一些功能。  详情参阅 [电视服务及特征](TVServices.md) 页面

### [Pixel](../examples/Other%20Examples/Pixel/Pixel.ino)
演示如何使用 HomeSpan 的 *Pixel* 和 *Dot* 类来控制单线和双线可寻址 RGB/W/C LED。  详情参阅 [可寻址 RGB LED](Pixels.md) 页面

### [PixelTester](../examples/Other%20Examples/PixelTester/PixelTester.ino)
帮助确定任意 RGB/W/C LED 灯带的 *pixelType* 的程序。  详情参阅 [可寻址 RGB LED](Pixels.md) 页面

### [Pixel-RGBWC](../examples/Other%20Examples/Pixel-RGBWC/Pixel-RGBWC.ino)
另一个 Pixel 示例，展示如何实现 RGBWC Pixel 灯带，并在“家庭”App 中分别控制 RGB 和 WC LED

### [CustomService](../examples/Other%20Examples/CustomService/CustomService.ino)
演示如何在 HomeSpan 中创建自定义服务和特征，以实现可被 *Eve for HomeKit* App 识别的大气压力传感器。  详情参阅 [自定义特征和自定义服务宏](Reference.md#custom-characteristics-and-custom-services-macros)

### [ProgrammableHub](../examples/Other%20Examples/ProgrammableHub/ProgrammableHub.ino)
演示如何实现完全可编程的灯具配件中枢，使用户可直接通过设备托管的 *Web 界面*或 HomeSpan 的*命令行接口*，*动态*添加/删除最多 12 个灯具配件。  每个灯具均可配置为可调光/不可调光，并选择无颜色控制、完整 RGB 颜色控制或色温控制。  基于示例 17 中使用的许多高级技术

### [RemoteSensors](../examples/Other%20Examples/RemoteSensors/RemoteSensors.ino)
演示如何使用 *SpanCast* 将消息从运行轻量级程序的电池供电远程空气质量传感器发送至由墙插电源供电的空气质量监测站，后者运行实现空气质量传感器配件的完整 HomeSpan 程序。  关于 *SpanCast* 类及其所有方法的详情，请参阅 HomeSpan 的 [SpanCast ](https://github.com/abackup/SpanCast-Chinese)代码仓库

### [FadingLED](../examples/Other%20Examples/FadingLED/FadingLED.ino)
演示 *LedPin* 类如何使用 ESP32 内置的渐变控制，在指定时间内自动使 LED 从一种亮度渐变到另一种亮度。详情参阅 [LedPin](PWM.md#pulse-width-modulation-pwm) 页面

### [MotorizedWindowShade](../examples/Other%20Examples/MotorizedWindowShade/MotorizedWindowShade.ino)
演示如何使用 *StepperControl* 类控制步进电机。  基于示例 10 中的窗帘配件，实现电动窗帘（使用真实电机）。详情参阅 [步进电机控制](Stepper.md) 页面

### [CustomNVSPartition](../examples/Other%20Examples/CustomNVSPartition/CustomNVSPartition.ino)
演示如何通过在程序文件夹中添加 *partitions.csv* 文件，为程序创建自定义分区方案。  可用于扩大非易失性存储（NVS）分区的大小，这在创建包含许多配件、希望将其特征保存到 NVS 的 HomeSpan 设备时可能是必要的

### [ExternalReference](../examples/Other%20Examples/ExternalReference/ExternalReference.ino)
演示如何从服务的外部访问其特征，例如从 Arduino 主 `loop()` 中访问。  在本程序中实现示例 2 的带灯吊扇配件，并在 Arduino 主 `loop()` 中添加功能：如果其中一盏灯被打开，另一盏灯将自动关闭

### [MultiThreading](../examples/Other%20Examples/MultiThreading/MultiThreading.ino)
演示如何在多线程环境中使用 HomeSpan。  在本程序中，我们重新创建示例 1 的简单灯泡配件的多线程版本，但不从 Arduino 主 `loop()` 中调用 `poll()`，而是实现一段每隔 10 秒休眠一次的逻辑（不会干扰 HomeSpan！），然后根据灯泡的当前设置，自动将其开关状态从 ON 切换为 OFF，或从 OFF 切换为 ON

---

[↩️](../README.md#resources) 返回欢迎页面
