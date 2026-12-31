# 脉冲宽度调制 (PWM) <a name="pulse-width-modulation-pwm"></a>

ESP32 最多拥有 16 个 PWM 通道，可用于驱动各种设备。  HomeSpan 内置了 PWM 库，其中包含专门用于控制 **可调光 LED** 以及 **舵机** 的类。

## *LedPin(uint8_t pin [,float level [,uint16_t frequency [,boolean invert]]])*

创建此 **类** 的实例可将指定的 *pin* 配置为输出适合控制可调光 LED 的 PWM 信号。  各参数及其未指定时的默认值如下：

  * *pin* - 输出 PWM 控制信号的引脚
  * *level* - 设置 PWM 的初始占空比百分比，范围从 0（LED 完全关闭）到 100（LED 完全点亮）。  默认值=0（LED 初始处于关闭状态）
  * *frequency* - 设置 PWM 频率（单位为 Hz），范围为 1-65535（仅 ESP32）或 5-65535（ESP32-S2 和 ESP32-C3）。  若未指定或设置为 0，则默认为 5000 Hz
  * *boolean* - 若为 true，则反转 PWM 信号的输出。  默认值=false

 支持以下方法：

* `void set(float level)`

  * 将 PWM 占空比百分比设置为 *level*，其中 *level* 的范围为 0（LED 完全关闭）到 100（LED 完全点亮）

* `int fade(float level, uint32_t fadeTime, int fadeType=LedPin::ABSOLUTE)`

  * 利用 ESP32 的 PWM 硬件，在最多 *fadeTime* 毫秒内将 LED 亮度平滑渐变至 *level*（范围为 0-100）
  * 若 *fadeType* 设置为 **LedPin::ABSOLUTE**（默认值），则渐变会持续 *fadeTime* 指定的完整时长
  * 若 *fadeType* 设置为 **LedPin::PROPORTIONAL**，则渐变时长将根据当前亮度与指定亮度之间的差值按比例缩短。  例如，如果当前亮度设置为 30，则
    * `fade(20, 1000, LedPin::ABSOLUTE)` 会在 1 秒内将亮度设置为 20，而
    * `fade(20, 1000, LedPin::PROPORTIONAL)` 会在 100 毫秒内将亮度设置为 20（因为只需改变 100 个单位中的 10 个单位）
  * 此方法为 **非阻塞** 方法，会立即返回。  渐变在后台由 ESP32 硬件控制
  * 注意：渐变一旦开始，在完成之前便无法停止或更改（这是 ESP32 的硬件限制）
  * 如果渐变已成功启动，此方法返回 0；如果渐变已经进行且尚无法更改，则返回 1（对于特定 LedPin，如果渐变正在进行，则直接忽略新的渐变请求）
  * 使用下方的 *fadeStatus* 方法来确定任意 LedPin 的当前渐变状态

* `int fadeStatus()`

  * 返回 LedPin 的渐变状态。  返回值如下：
  
    * **LedPin::NOT_FADING** - LedPin 当前未进行渐变
    * **LedPin::FADING** - LedPin 当前正在渐变，无法更改/停止
    * **LedPin::COMPLETED** - 渐变刚刚完成  
      * 返回此值后，后续调用 `fadeStatus()` 将返回 **LedPin::NOT_FADING**（除非再次调用了 `fade()`）
      * 通过在 `loop()` 方法中检查 `fadeStatus()==LedPin::COMPLETED`，便可在渐变完成后触发新操作（如有需要）
  
* `int getPin()`

  * 返回引脚编号（若 LedPin 未成功初始化，则返回 -1）
  

LedPin 还包含一个静态类函数，可以将色相/饱和度/亮度值（通常由 HomeKit 使用）转换为红/绿/蓝值（通常用于控制多色 LED）。

* `static void HSVtoRGB(float h, float s, float v, float *r, float *g, float *b)`

  * *h* - 输入色相值，范围为 0-360
  * *s* - 输入饱和度值，范围为 0-1
  * *v* - 输入亮度值，范围为 0-1
  * *r* - 输出红色分量值，范围为 0-1
  * *g* - 输出绿色分量值，范围为 0-1
  * *b* - 输出蓝色分量值，范围为 0-1

请参阅教程示例程序 [#10 (RGB_LED)](../examples/10-RGB_LED)，了解如何使用 LedPin 控制 RGB LED。  另请参阅 [*File → Examples → HomeSpan → Other Examples → FadingLED*](../examples/Other%20Examples/FadingLED)，了解如何使用 ESP32 内置的渐变控制功能。

## *ServoPin(uint8_t pin [,double initDegrees [,uint16_t minMicros, uint16_t maxMicros, double minDegrees, double maxDegrees]])*

创建此 **类** 的实例可将指定的 *pin* 配置为输出 50 Hz PWM 信号，适合控制大多数舵机。  构造函数有三种形式：仅一个参数、两个参数以及全部六个参数。  各参数及其未指定时的默认值如下：

  * *pin* - 输出 PWM 控制信号的引脚。  舵机的控制线应连接至此引脚
  * *initDegrees* - 舵机应设置的初始位置（以度为单位，默认值=0°）
  * *minMicros* - 将舵机移动到由 *minDegrees* 指定的“最小”位置的脉冲宽度（以微秒为单位，默认值=1000𝛍s）
  * *maxMicros* - 将舵机移动到由 *maxDegrees* 指定的“最大”位置的脉冲宽度（以微秒为单位，默认值=2000𝛍s）
  * *minDegrees* - 舵机接收到宽度为 *minMicros* 的脉冲时所移动到的位置（以度为单位，默认值=-90°）
  * *maxDegrees* - 舵机接收到宽度为 *maxMicros* 的脉冲时所移动到的位置（以度为单位，默认值=90°）

*minMicros* 参数必须小于 *maxMicros* 参数，但允许将 *minDegrees* 设置为大于 *maxDegrees* 的值，这可用于反转舵机的最小和最大位置。支持以下方法：

* `void set(double position)`

  * 将舵机的位置设置为 *position*（以度为单位）。  为保护舵机，小于 *minDegrees* 的 *position* 值会自动重置为 *minDegrees*，大于 *maxDegrees* 的值则会自动重置为 *maxDegrees*
  * 若 *position* 指定为 *NAN*（即 C++ 的“非数”常量），则占空比设为零，实际上停止产生脉冲 --- 对于大多数模拟舵机而言，这意味着电机可以自由旋转。  再次调用 `set()`，并将 *position* 设为实际的角度数值，即可重新启动脉冲序列并相应设置舵机位置
  
* `int getPin()`

  * 返回引脚编号（若 ServoPin 未成功初始化，则返回 -1）

在 Arduino IDE 中的 [*File → Examples → HomeSpan → Other Examples → ServoControl*](../examples/Other%20Examples/ServoControl) 下，可以找到一个完整的示例，展示如何使用 ServoPin 控制电动窗帘的水平倾斜角度。

### PWM 资源分配和限制

可用的 PWM 资源如下：

* ESP32: 16 个通道 / 8 个定时器（分为两组，各有 8 个通道和 4 个定时器）
* ESP32-S2: 8 个通道 / 4 个定时器
* ESP32-C3: 6 个通道 / 4 个定时器
* ESP32-S3: 8 个通道 / 4 个定时器

HomeSpan 在 LedPin 和 ServoPin 对象实例化时会 *自动* 为其分配通道和定时器。每个分配的引脚占用一个通道；所有通道（对于 ESP32 是同一组内）中每种 *独立的* 指定频率占用一个定时器。  HomeSpan 将通过为所有以相同频率工作的通道复用同一个定时器来节省资源。  *HomeSpan 还会自动配置每个定时器，使其支持指定频率下尽可能高的占空比分辨率。*

#### 诊断消息

**LedPin** 和 **ServoPin** 类根据通过 Arduino IDE 编译程序时选择的 *Core Debug Level*，向串口监视器输出 *信息 \[I\]* 和 *警告 \[W\]* 消息。  如果通道或定时器资源不足，无法创建新的 LedPin 或 ServoPin 对象，则会产生非致命警告消息。  对于未能正确创建的对象，调用其 `set()` 方法时将被静默忽略。

---

[↩️](../README.md#resources) 返回欢迎页面
