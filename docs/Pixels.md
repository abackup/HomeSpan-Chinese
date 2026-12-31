# 可寻址 RGB LED

HomeSpan 包含三个专用类，可以轻松控制“可寻址”RGB LED：

* **Pixel()** - 此类用于只需要一根“数据”控制线、使用 NeoPixel 协议的 RGB、RGBW、RGBWC 和 WC LED，例如这个 8 像素 [NeoPixel RGB 灯条](https://www.adafruit.com/product/1426) 或这个单像素 [NeoPixel RGBW LED](https://www.adafruit.com/product/2759)

* **Dot()** - 此类用于需要两根控制线（“数据”和“时钟”）、使用 DotStar 协议的 RGB LED，例如这个 144 像素 [DotStar RGB 灯带](https://www.adafruit.com/product/2241) 或这个 60 像素 [RGB LED 灯带](https://www.sparkfun.com/products/14015)。
* **WS2801_LED()** - 此类用于需要两根控制线（“数据”和“时钟”）、使用 WS2801 协议的 RGB LED，例如这个 25 像素 [漫射平面数字 RGB LED 灯串](https://www.adafruit.com/product/738)

这三个类均允许将多像素 LED 灯带中的每个“像素”分别设置为不同的 24 位 RGB（红/绿/蓝）颜色。  Pixel 类还支持 16 位 WC（暖白/冷白）像素、32 位 RGBW（红/绿/蓝/白）像素以及 40 位 RGBWC 像素（即红/绿/蓝/暖白/冷白）。  此外，这些类允许只指定一种颜色并将其应用于所有像素。

各个类的方法几乎完全相同，因此你只需要进行少量修改，便可以轻松将为某种设备编写的代码用于另一类设备。

## *Pixel(uint8_t pin [, const char \*pixelType])*

创建此 **类** 的实例可将指定的 *pin* 配置为输出波形信号，以控制基于 *NeoPixel* 协议、具有任意数量像素的单线可寻址 RGB、WC、RGBW 或 RGBWC LED 设备。  各参数及其未指定时的默认值如下：

  * *pin* - 输出 RGB 控制信号的引脚；通常连接至可寻址 LED 设备的“数据”输入端
    
  * *pixelType* - 字符串，用于指定要控制的 LED 类型（例如 WC 或 RBGW）以及颜色数据传输的顺序（例如 RGB 与 GBR）。
    * 对于 *3 色* 设备（例如 RGB LED），应将 *pixelType* 设置为字符 "RGB"，并按设备所需的任意顺序排列[^1]
    * 对于 *4 色* 设备（例如 RGB LED 加上白色 LED），应将 *pixelType* 设置为字符 "RGBW"，并按设备所需的任意顺序排列
    * 对于 *5 色* 设备（例如 RGB LED 加上独立的暖白及冷白 LED），应将 *pixelType* 设置为字符 "RGBWC"，并按设备所需的任意顺序排列
    * 对于 *2 色* 设备（例如只有暖白及冷白 LED），应将 *pixelType* 设置为字符 "WC-"，并按设备所需的任意顺序排列，其中 "-" 代表一个占位字节，因为暖白/冷白 LED 灯带厂商通常使用 3 通道设备驱动器（用于控制 RGB LED），但只连接其中两个通道（例如红色和绿色）至暖白与冷白 LED，而未连接第三个通道（此示例中为蓝色）。
  * 示例：`Pixel myDevice(26, "WBRG");` 创建一个连接至引脚 26 的 4 色 RGBW 设备，颜色按白、蓝、红、绿的顺序传输
  * 请注意，*pixelType* 是可选参数。  若未指定，则默认值为 "GRB"

[^1]:某些 NeoPixel 设备仅将固定色温的白色 LED 连接到单个 Pixel 的常规红、绿、蓝输出端（例如这款 [Adafruit 3000K NeoPixel 设备](https://www.adafruit.com/product/2376)）。如果希望单独控制单个 Pixel 所关联的每个白色 LED，请将 *pixelType* 设置为 "RGB"，并将其视为 RGB NeoPixel 设备来操作。  你也可以将 *pixelType* 设置为 "WWW"，在这种情况下，**Pixel** 库会同时控制单个 Pixel 内的三个白色 LED。 

> [!TIP]
> 由于你的具体设备使用何种 LED 类型通常并不容易确定，HomeSpan 提供了一个旨在协助你确定 *pixelType* 正确值的示例程序。  详细说明见 Arduino IDE 中的 [*File → Examples → HomeSpan → Other Examples → PixelTester*](../examples/Other%20Examples/PixelTester)。  如果发现 Pixel 设备的颜色与“家庭”App 中显示的颜色不一致，请使用此测试程序。

设置像素颜色的两种主要方法如下：

* `void set(Color color, int nPixels=1)`

  * 将单像素设备中的像素颜色，或等效地将多像素设备的前 *nPixels* 个像素的颜色，设置为 *color*；其中 *color* 是下面定义的 **Color** 类型对象。若未指定，*nPixels* 默认为 1（即单个像素）。  若 *nPixels* 的指定值与设备中实际 RGB 像素总数不匹配，并不会有问题；若 *nPixels* 小于设备像素总数，则只有前 *nPixels* 个像素会设置为 *color*；若 *nPixels* 大于设备像素总数，则设备会直接忽略额外输入
  
* `void set(Color *color, int nPixels)`

  * 将多像素设备中各个像素的颜色分别设置为大小为 *nPixels* 的 **Color** 数组 *\*color* 中指定的颜色值，其中设备的第一个像素设置为 *color\[0\]* 中的值，第二个像素设置为 *color\[1\]* 中的值 …… 最后一个像素设置为 *color\[nPixels-1\]* 中的值。  与上述情况类似，*nPixels* 的指定值与设备实际 RGB 像素总数不匹配也不会有问题

请注意，灯带上的 LED 数量可能超过可控制的像素总数。  对于 5 伏灯带，通常每个驱动芯片只有一个 LED。  对于 12 伏和 24 伏灯带，制造商通常会将多个 LED 连接到单个像素驱动芯片。  例如，一条 300 LED 灯带可能含有 100 个像素驱动芯片，每个芯片控制三个 LED（设置为相同颜色）。  始终将 *nPixels* 设置为灯带中的像素驱动芯片数量，而不是 LED 数量

在以上两种方法中，无论 *pixelType* 设置为 "RGB"、"WGRB"、"W-C" 等哪种值，颜色均由 Pixel 类原生存储为一个 40 位 **Color** 对象，配置为按 RGBWC 顺序存放五个 8 位值。  **Color** 对象可实例化为单个变量（例如 `Pixel::Color myColor;`）或数组（例如 `Pixel::Color myColors[8];`）。  请注意，**Pixel** 类使用的 **Color** 对象的作用域是 **Pixel** 类本身，因此需使用完全限定类名 "Pixel::Color"。
创建 **Color** 对象后，可以使用以下任一方法设置其存储的颜色：

* `Color RGB(uint8_t r, uint8_t g, uint8_t b, uint8_t w=0, uint8_t c=0)`

  * 其中 *r*、*g* 和 *b* 分别表示取值范围为 0-255 的 8 位红、绿、蓝值；*w* 表示可选的 8 位暖白值，*c* 表示可选的 8 位冷白值。  可以不指定白色值，此时默认为 0      
  * 返回一个 **Color** 对象
  * 示例：`myColor.RGB(255,255,0)` 将 myColor 设置为亮黄色
  * 示例：`myColor.RGB(255,0,0,128,128) 将 myColor 设置为最大强度的红色与半强度的暖白、冷白的组合
  
* `Color HSV(float h, float s, float v, double w=0, double c=0)`
  
  * 其中 *h*=色相，范围为 0-360；*s*=饱和度百分比，范围为 0-100；*v*=亮度百分比，范围为 0-100。  这些值会转换为等效的 8 位 RGB 值（0-255）以存储在 **Color** 对象中。  请注意，*w* 和 *c* 值会单独处理，分别表示暖白和冷白 LED 的可选亮度百分比（0-100）。  与上述情况类似，暖白及冷白值可以不指定，此时默认为 0
  * 返回一个 **Color** 对象
  * 示例：`myColor.HSV(120,100,50)` 将 myColor 设置为亮度为 50% 的完全饱和绿色

* `Color WC(uint8_t w, uint8_t c=0)`
  
  * 仅将 **Color** 对象中的暖白和冷白部分分别设置为 *w* 和 *c*，其中值的范围为 0-255
  * 可以不指定冷白值，此时默认为 0
  * 此方法与调用 `RGB(0,0,0,w,c);` 完全相同
  * 返回一个 **Color** 对象
  
* `Color CCT(float temp, float v, float wTemp, float cTemp)`

  * 根据用户指定的暖白 (*wTemp*) 和冷白 (*cTemp*) LED 的色温（以开尔文为单位），将 **Color** 对象的暖白与冷白部分设置为相关色温 *temp*（以开尔文为单位），亮度百分比为 *v* (0-100)
  * 如果指定的 *temp* 超出暖白与冷白的色温范围，则会自动将其重置为暖白或冷白的色温，以防止越界错误
  * 返回一个 **Color** 对象
  * 示例：`myColor.CCT(4000,100,3000,6500)` 通过对用户指定的暖白 (3000K) 和冷白 (6500K) LED 色温进行插值，将 myColor 设置为等效于 4000K 相关色温且亮度为 100% 的颜色。  请注意，此计算结果等同于 `myColor.WC(183,72)`
  * 示例：`myColor.CCT(4000,25,3000,6500)` 通过对用户指定的暖白 (3000K) 和冷白 (6500K) LED 色温进行插值，然后将这些值按 25% 的系数缩放，将 myColor 设置为等效于 4000K 相关色温且亮度为 25% 的颜色。  此计算结果等同于 `myColor.WC(45,18)`
    

请注意，上述两种方法均返回完成设置的 **Color** 对象本身，因此可以在任何需要 **Color** 对象的地方使用：  例如：`Pixel p(5); Pixel::Color myColor; p.set(myColor.RGB(255,215,0))` 将连接到引脚 5 的单像素设备设置为亮金色。

**Pixel** 类还支持以下 *类级别* 方法，作为创建颜色的便捷替代方式：

* `static Color RGB(uint8_t r, uint8_t g, uint8_t b, uint8_t w=0, uint8_t c=0)`
  * 等同于 `return(Color().RGB(r,g,b,w,c));`
  * 返回生成的新 **Color** 对象
  * 示例：`Pixel p(5,8);  p.set(Pixel::RGB(0,0,255),8);` 将连接到引脚 5 的 8 像素设备中每个像素的颜色设置为蓝色

* `static Color HSV(float h, float s, float v, double w=0, double c=0)`
  * 等同于 `return(Color().HSV(h,s,v,w,c));`
  * 返回生成的新 **Color** 对象
  * 示例：`Pixel::Color c[]={Pixel::HSV(120,100,100),Pixel::HSV(60,100,100),Pixel::HSV(0,100,100)};` 用于创建绿-黄-红交通信号灯模式

* `static Color WC(uint8_t w, uint8_t c=0)`
  * 等同于 `return(Color().WC(w,c));`
  * 返回生成的新 **Color** 对象
  * 可以不指定冷白值，此时默认为 0
  * 示例：`Pixel p(5);  p.set(Pixel::WC(0,128));` 将连接到引脚 5 的单像素设备的颜色设置为半强度冷白

* `static Color CCT(float temp, float v, float wTemp, float cTemp)`
  * 等同于 `return(Color().CCT(temp,v,wTemp,cTemp));`
  * 如果指定的 *temp* 超出暖白与冷白的色温范围，则会自动将其重置为暖白或冷白色温，以防止越界错误
  * 返回生成的新 **Color** 对象
  * 示例：`Pixel p(5);  p.set(Pixel::CCT(4000,100,3000,6500),8);` 假设设备上的暖白和冷白 LED 色温分别为 3000K 和 6500K，则将连接至引脚 5 的 8 像素设备中每个像素的颜色设置为全强度 4000K 白色。

为避免每次创建 CCT 颜色时均需对任意灯带反复指定暖白及冷白 LED 色温，**Pixel** 类包含两个 *成员级别* 方法，允许你针对任意给定设备只指定一次色温，然后用其设置 *该特定设备的* 任意 CCT 颜色：

* `Pixel *setTemperatures(float wTemp, float cTemp)`
  *  指定特定灯带的暖白 LED (*wTemp*) 和冷白 LED (*cTemp) 的色温（以开尔文为单位）
  *  返回指向 **Pixel** 对象的指针

* `Color CCT(float temp, float v)`
  * 根据先前使用上面的 `setTemperatures(float wTemp, float cTemp)` 为该设备指定的暖白及冷白 LED 色温，为特定像素设备创建色温为 *temp*（以开尔文为单位）、亮度百分比为 *v*（0-100）的 CCT 颜色
  * 若尚未对该设备调用 `setTemperatures()`，则使用暖白 2000K、冷白 7000K 的默认色温值
  * 实际上等同于按以下方式使用 *类级别* 方法：`return(Color().CCT(temp,v,warmTemp,coolTemp));`
  * 如果指定的 *temp* 超出暖白与冷白的色温范围，则会自动将其重置为暖白或冷白色温，以防止越界错误
  * 返回生成的新 **Color** 对象

**Pixel** 类还支持以下 *成员级别* 方法： 

* `int getPin()`

  * 返回引脚编号，若因资源不足（见下文）或其他原因导致实例化失败，则返回 -1

*  `boolean hasColor(char c)`

   * 若 *pixelType* 包含 *c*（不区分大小写），则返回 true，否则返回 false
   * *c* 应当是 'R'、'G'、'B'、'W'、'C' 或相应的小写字母之一
   
* `Pixel *setTiming(float high0, float low0, float high1, float low1, uint32_t lowReset)`

  * **Pixel** 类用于生成设置 RGB LED 设备颜色所需“数据”信号的默认时序参数，应适用于大多数基于 SK6812 或 WS2812 驱动芯片的商用产品。  **仅当** 需要覆盖此类的默认值并将其替换为自己的时序参数时才使用此方法，其中
    * *high0* 和 *low0* 指定编码二进制位 0 的脉冲的高电平和低电平阶段的持续时间（以微秒为单位）；
    * *high1* 和 *low1* 指定编码二进制位 1 的脉冲的高电平和低电平阶段的持续时间（以微秒为单位）；以及
    * *lowReset* 指定表示脉冲流结束的延时（以微秒为单位）
   * 作为参考，**Pixel** 类使用以下默认值：*high0=0.32𝛍s, low0=0.88𝛍s, high1=0.64𝛍s, low1=0.56𝛍s, lowReset=80.0𝛍s*
  *  返回指向 **Pixel** 对象的指针

### 资源使用

**Pixel** 类依赖 ESP32 的 RMT 外设生成控制单线可寻址 RGB LED 所需的精确脉冲序列。  由于每个 **Pixel** 实例都占用一个 RMT 通道，因此可以实例化的 **Pixel** 对象数量（每个对象控制连接到特定引脚的独立多像素 RGB LED 设备）受可用的 RMT 通道数量限制，具体如下：

* ESP32 - 8 个通道；
* ESP32-S2 - 4 个通道；
* ESP32-S3 - 4 个通道；
* ESP32-C3 - 2 个通道；
* ESP32-C5 - 2 个通道；
* ESP32-C6 - 2 个通道；

请注意，**RFControl** 类也使用 ESP32 的 RMT 外设，因此任何 **RFControl** 实例也会占用 RMT 通道（例如，在 ESP32-C3 上可以创建两个 Pixel、两个 RFControl，或者一个 Pixel 和一个 RFControl）。 

### 故障排除提示

* 如果灯带似乎工作正常但颜色错误，请将灯带上的所有 LED 颜色设置为红色，以检查 *pixelType* 设置是否正确
  
  * 如果所有 LED 都显示 *相同* 但不正确的颜色（即绿色而不是红色），则需要相应更改 *pixelType* 中的颜色字符顺序
  * 如果每个 LED 都显示不同的颜色（或部分 LED 完全不亮），则很可能在 *pixelType* 中错误指定了颜色数量。  例如，指定了 "RGBW"，但设备仅支持 "RGB"，或相反
* 如果灯带闪烁或短暂点亮后又熄灭，则电源很可能容量不足，无法为灯带中所有 LED 提供足够电流
  * 尝试降低亮度 - 如果 LED 稳定下来，仅在高于一定亮度时才闪烁，则电源容量不足
  * 尝试设置纯色（即仅红色或仅暖白）。  如果 LED 稳定下来，仅在同时设置多种 LED 颜色时才闪烁，则电源容量不足
  * 尝试仅设置灯串的前几个像素。 如果有一条 100 像素灯串，而 LED 仅在尝试设置超过 60 个像素时闪烁，则电源容量不足
* 如果灯带工作异常，或根本无法工作
  * 这可能是由于时序参数不匹配。  要解决此问题，请在网上搜索你的具体设备所使用的确切 **芯片** 的规格文档。  这些文档通常会提供一个表格，列出传输二进制 1 或 0 所需的 HIGH 和 LOW 电平时段的持续时间。  随后可以使用上面的 `setTiming()` 方法相应设置时序参数
  * 这可能是由于使用了错误的电源电压 - 请确认没有将 5V 电源用于需要 12V 或 24V 的灯带 

## *Dot(uint8_t dataPin, uint8_t clockPin)*

创建此 **类** 的实例可将指定引脚配置为输出波形信号，以控制基于 *DotStar* 协议、具有任意数量像素的双线可寻址 RGB LED 设备。  各参数及其未指定时的默认值如下：

  * *dataPin* - 输出 RGB 数据信号的引脚；通常连接至可寻址 LED 设备的“数据”输入端
  * *clockPin* - 输出 RGB 时钟信号的引脚；通常连接至可寻址 LED 设备的“时钟”输入端

设置像素颜色的两种主要方法如下：

* `void set(Color color, int nPixels=1)`

  * 将单像素设备中的像素颜色，或等效地将多像素设备的前 *nPixels* 个像素的颜色，设置为 *color*；其中 *color* 是下面定义的 **Color** 类型对象。若未指定，*nPixels* 默认为 1（即单个像素）。  若 *nPixels* 的指定值与设备中实际 RGB 像素总数不匹配，并不会有问题；若 *nPixels* 小于设备像素总数，则只有前 *nPixels* 个像素会设置为 *color*；若 *nPixels* 大于设备像素总数，则设备会直接忽略额外输入
  
* `void set(Color *color, int nPixels)`

  * 将多像素设备中各个像素的颜色分别设置为大小为 *nPixels* 的 **Color** 数组 *\*color* 中指定的颜色值，其中设备的第一个像素设置为 *color\[0\]* 中的值，第二个像素设置为 *color\[1\]* 中的值 …… 最后一个像素设置为 *color\[nPixels-1\]* 中的值。  与上述情况类似，*nPixels* 的指定值与设备实际 RGB 像素总数不匹配也不会有问题

在以上两种方法中，颜色均存储在 32 位 **Color** 对象中，配置为存放三个 8 位 RGB 值以及一个可用于限制 LED 电流的 5 位值。  **Color** 对象可实例化为单个变量（例如 `Dot::Color myColor;`）或数组（例如 `Dot::Color myColors[8];`）。  请注意，**Dot** 类使用的 **Color** 对象的作用域是 **Dot** 类本身，因此需要使用完全限定类名 "Dot::Color"。  创建 **Color** 对象后，可使用以下两种方法之一设置其存储的颜色：

  * `Color RGB(uint8_t r, uint8_t g, uint8_t b, uint8_t driveLevel=31)`

    * 其中 *r*、*g* 和 *b* 分别表示取值范围为 0-255 的 8 位红、绿、蓝值；*driveLevel* 表示用于限制 LED 电流的 5 位值 [0-31]，取值范围为 0（无电流）到 31（最大电流，也是默认值）。  通过将 *driveLevel* 设置为小于 31 的值来限制 LED 电流，可以采用无闪烁方式控制各像素的 RGB LED 亮度。
    * 示例：`myColor.RGB(128,128,0)` 通过将红色和绿色 LED 的占空比设置为 50%（即 128/256），将 myColor 设置为半亮度黄色
    * 示例：`myColor.RGB(255,255,0,16)` 通过将像素的 LED 电流限制在最大值的 50%（即 16/32），将 myColor 设置为半亮度黄色
    
  * `Color HSV(float h, float s, float v, double drivePercent=100)`
    
    * 其中 *h*=色相，范围为 0-360；*s*=饱和度百分比，范围为 0-100；*v*=亮度百分比，范围为 0-100。  这些值将转换为等效的 8 位 RGB 值（0-255）以存储在 *Color* 对象中。  *drivePercent* 参数以与上述 *driveLevel* 相同的方式控制电流，但它不是指定为 0-31 的绝对值，而是指定为 0 到 100（默认值）的百分比
    * 示例：`myColor.HSV(120,100,50)` 通过 50% 的占空比将 myColor 设置为半亮度、完全饱和的绿色
    * 示例：`myColor.HSV(120,100,100,50)` 通过将像素 LED 电流限制在最大值的 50%，将 myColor 设置为半亮度、完全饱和的绿色
      

请注意，上述两种方法均返回完成设置的 **Color** 对象本身，因此可以在任何需要 **Color** 对象的地方使用：  例如：`Dot p(5,6); Dot::Color myColor; p.set(myColor.RGB(255,215,0))` 将连接至引脚 5 和 6 的单像素设备的颜色设置为亮金色。

**Dot** 类还支持以下类级别方法，作为创建颜色的便捷替代方式：

* `static Color RGB(uint8_t r, uint8_t g, uint8_t b, uint8_t driveLevel=31)`
  * 等同于 `return(Color().RGB(r,g,b,driveLevel));`
  * 示例：`Dot p(8,11);  p.set(Dot::RGB(0,0,255),8);` 将 8 像素设备中每个像素的颜色设置为蓝色

* `static Color HSV(float h, float s, float v, double drivePercent=100)`
  * 等同于 `return(Color().HSV(h,s,v,drivePercent));`
  * 示例：`Dot::Color c[]={Dot::HSV(120,100,100),Dot::HSV(60,100,100),Dot::HSV(0,100,100)};` 用于创建红-黄-绿交通信号灯模式

不同于 **Pixel** 类，**Dot** 类 *不* 使用 ESP32 的 RMT 外设，因此可以实例化的 **Dot** 对象数量不受此限制。  此外，由于时钟信号由 **Dot** 类自身生成，因此无需设置时序参数，也不需要 *setTiming()* 方法。


## *WS2801_LED(uint8_t dataPin, uint8_t clockPin [, spi_host_device_t spiBus])*

创建此 **类** 的实例可将指定引脚配置为输出波形信号，以控制基于 *WS2801* 协议、具有任意数量像素的双线可寻址 RGB LED 设备。  各参数及其未指定时的默认值如下：

  * *dataPin* - 输出 RGB 数据信号的引脚；通常连接至可寻址 LED 设备的“数据”输入端
  * *clockPin* - 输出 RGB 时钟信号的引脚；通常连接至可寻址 LED 设备的“时钟”输入端
  * *spiBus* - 指定用于生成信号的 SPI 总线控制器。  允许值和默认值取决于设备：
    * 对于 ESP32，*spiBus* 可以设置为 **SPI2_HOST** 或 **SPI3_HOST**。  未指定时，*spiBus* 默认为 **SPI2_HOST**
    * 对于 ESP32-S2/S3，*spiBus* 可以设置为 **SPI2_HOST** 或 **SPI3_HOST**。  未指定时，*spiBus* 默认为 **SPI3_HOST**
    * 对于 ESP32-C3/C5/C6，*spiBus* 只能设置为 **SPI2_HOST**，因此未指定时默认采用该值

设置像素颜色的两种主要方法如下：

* `void set(Color color, int nPixels=1)`

  * 将单像素设备中的像素颜色，或等效地将多像素设备的前 *nPixels* 个像素的颜色，设置为 *color*；其中 *color* 是下面定义的 **Color** 类型对象。若未指定，*nPixels* 默认为 1（即单个像素）。  若 *nPixels* 的指定值与设备中实际 RGB 像素总数不匹配，并不会有问题；若 *nPixels* 小于设备像素总数，则只有前 *nPixels* 个像素会设置为 *color*；若 *nPixels* 大于设备像素总数，则设备会直接忽略额外输入
  
* `void set(Color *color, int nPixels)`

  * 将多像素设备中各个像素的颜色分别设置为大小为 *nPixels* 的 **Color** 数组 *\*color* 中指定的颜色值，其中设备的第一个像素设置为 *color\[0\]* 中的值，第二个像素设置为 *color\[1\]* 中的值 …… 最后一个像素设置为 *color\[nPixels-1\]* 中的值。  与上述情况类似，*nPixels* 的指定值与设备实际 RGB 像素总数不匹配也不会有问题

在以上两种方法中，颜色存储在配置为存放三个 8 位 RGB 值的 24 位 **Color** 对象中。  **Color** 对象可以实例化为单个变量（例如 `WS2801_LED::Color myColor;`），但不应该直接实例化为普通数组变量（例如 `WS2801_LED::Color myColors[8];`）。  这是因为 **WS2801_LED** 依赖 SPI 总线的 DMA 功能来确保颜色数据正确传输至 LED，因此 **Color** 数组必须创建于按 32 位对齐且支持 DMA 的内存中。

ESP32 操作系统提供两种创建存储在按 32 位对齐且支持 DMA 的内存中的变量的方法。  第一种是在实例化普通数组时按如下方式添加 `DMA_ATTR` 属性：`DMA_ATTR WS2801_LED::Color c[5];`。

然而，此属性仅在任何函数之外创建全局变量时可用。`DMA_ATTR` 不能用于局部变量，因为局部变量在运行时被添加到栈中，操作系统无法保证满足 32 位对齐要求。  要使用按 32 位对齐且支持 DMA 的内存创建 **Color** 对象的局部数组，应改为实例化指向 **Color** 数组的 *指针*，然后将其设置为等于以下静态类函数返回的内存段：

* `static Color *getMem(size_t nColors)`

  * 返回一个 **Color** 指针，指向动态分配的、按 32 位对齐且支持 DMA 的内存段，其大小足以容纳 *nColors* 个对象
  * 示例：`WS2801_LED::Color *myColors = WS2801_LED::getMem(8)` 将 *myColors* 设置为由 8 个 **Color** 对象组成的数组
  * 请记住，与任何动态分配的内存一样，不再需要时必须释放内存（例如 `free(myColors);`）。  达到函数末尾时，此类内存不会自动释放！

请注意，**WS2801_LED** 类使用的 **Color** 对象的作用域是 **WS2801_LED** 类本身，因此创建 Color 变量时需使用完全限定类名 "WS2801_LED::Color"。

创建 **Color** 对象后，可以使用以下两种方法之一设置其存储的颜色：

  * `Color RGB(uint8_t r, uint8_t g, uint8_t b)`

    * 其中 *r*、*g* 和 *b* 分别表示取值范围为 0-255 的 8 位红、绿、蓝值。
    * 示例：`myColor.RGB(128,128,0)` 通过将红色和绿色 LED 的占空比设置为 50%（即 128/256），将 myColor 设置为半亮度黄色
    
  * `Color HSV(float h, float s, float v)`
    
    * 其中 *h*=色相，范围为 0-360；*s*=饱和度百分比，范围为 0-100；*v*=亮度百分比，范围为 0-100。  这些值将转换为等效的 8 位 RGB 值（0-255）以存储在 *Color* 对象中。
    * 示例：`myColor.HSV(120,100,50)` 通过 50% 的占空比将 myColor 设置为半亮度、完全饱和的绿色
      

请注意，上述两种方法均返回完成设置的 **Color** 对象本身，因此可以在任何需要 **Color** 对象的地方使用：  例如：`WS2801_LED p(5,6); WS2801_LED::Color myColor; p.set(myColor.RGB(255,215,0))` 将连接至引脚 5 和 6 的单像素设备的颜色设置为亮金色。

**WS2801_LED** 类还支持以下类级别方法，作为创建颜色的便捷替代方式：

* `static Color RGB(uint8_t r, uint8_t g, uint8_t b)`
  * 等同于 `return(Color().RGB(r,g,b));`
  * 示例：`WS2801_LED p(8,11);  p.set(WS2801_LED::RGB(0,0,255),8);` 将 8 像素设备中每个像素的颜色设置为蓝色

* `static Color HSV(float h, float s, float v)`
  * 等同于 `return(Color().HSV(h,s,v));`
  * 示例：`WS2801_LED p(8,11);  p.set(WS2801_LED::HSV(240,100,75),8);` 将 8 像素设备中每个像素的颜色设置为亮度 75% 的深蓝色

最后值得注意的是，*WS2801* 设备的刷新速率远慢于 *DotStar* 设备。  默认情况下，**WS2801_LED** 类将每个实例化对象的 SPI 时钟频率设置为 2MHz，符合 WS2801 芯片的规格。  不过，如有需要，可以使用以下 *基于成员* 的方法为任意给定的 **WS2801_LED** 对象设置不同的 SPI 时钟频率：

* `void setTiming(uint32_t freq)`

  * 将像素传输频率设置为 *freq*（以 Hz 为单位）
  * 示例：`WS2801_LED p(8,11); p.setTiming(1000000); p.set(WS2801_LED::RGB(0,0,255),8);` 先将传输频率更改为 1MHz，然后将 8 像素设备中每个像素的颜色设置为蓝色

#### WS2801 设备与 SPI 总线 - 技术细节（可选阅读）

*DotStar* 和 *WS2801* 设备采用几乎相同的双线协议来表示并传输像素数据。  不过，虽然两类设备均采用相同的 3 字节格式来控制每个像素的 24 位 RGB 颜色，但 *DotStar* 设备还包含第四个字节，用于控制每个像素内置的 32 级驱动电流限制器（*WS2801* 设备不提供此类控制功能）。  重要的是，由于 32 级只需 5 位即可表示，因此 *DotStar* 设备第四个字节中剩余 3 位，可用于编码设备应将任意给定的 4 字节传输解释为有效的像素颜色，还是将其解释为传输开始指示符，该指示符用于将设备对传输数据的锁存位置重置到灯串的第一个像素。

由于 *WS2801* 每个像素仅使用 3 字节，因此没有额外的位来编码传输开始指示符。  相反，只要时钟信号被拉低超过 500𝛍s，*WS2801* 设备便会将其对传输数据的锁存位置重置到灯串的第一个像素。  在通常用于单处理器微控制器的简单单线程操作系统中，可以直接通过软件正确实现时钟信号。  然而，ESP32 使用的是能够支持多处理器微控制器的完整多线程操作系统。  因此，*WS2801* 协议无法完全通过软件实现，因为在传输像素数据时，操作系统执行的任何 CPU 任务切换均可能（且经常）使时钟信号处于低电平状态超过 500𝛍s，从而导致像素设备在传输过程中发生重置。

为解决这个问题，**WS2801_LED** 类不使用软件实现 *WS2801* 协议，而是使用 ESP32 内置的 SPI 外设传输数据。  只要 SPI 外设配置为使用 DMA 内存，数据传输便会在 *硬件* 层面进行，因此，不受传输过程中操作系统进行任何 CPU 任务切换的影响。

ESP32、ESP32-S2 和 ESP-S3 设备拥有 4 个 SPI 总线控制器（SPI0-SPI3）。  SPI0 和 SPI1 分别预留用于与闪存和 SPI RAM 通信。  因此剩余的 SPI2 和 SPI3 可以作为通用 SPI 总线供任意程序使用。  在 ESP32 上，Arduino-ESP32 Core 使用 SPI3 总线实例化其全局 SPI 对象，所以 **WS2801_LED** 类默认改用 SPI2 总线。  相比之下，在 ESP32-S2 和 ESP32-S3 上，Arduino-ESP32 Core 使用 SPI2 总线实例化其全局 SPI 对象，因此 **WS2801_LED** 类默认改用 SPI3 总线。

ESP32-C3、ESP32-C5 和 ESP32-C6 设备仅有 3 个 SPI 总线控制器（SPI0-SPI2）。  由于 SPI0 和 SPI1 预留用于与闪存和 SPI RAM 通信，因此只有 SPI2 可供 **WS2801_LED** 类使用以及供 Arduino-ESP32 Core 实例化其全局 SPI 对象。

**WS2801_LED** 类经过设计，旨在尽量减少对 Arduino-ESP32 Core 全局 SPI 对象的干扰；你的程序 **应该** 可以为任何外部 SPI 设备（例如基于 SPI 的以太网模块）与 **WS2801_LED** 类同时使用同一 SPI 总线（SPI2，或 SPI3（如可用））。

如上所述，为确保数据传输完全由硬件完成且不占用 CPU，要传输的数据需要存放在支持 DMA 的内存中。  这正是静态 `getMem()` 函数的用途 - 返回一个指针，指向适合与 SPI DMA 硬件配合使用的动态分配的、按 32 位对齐且支持 DMA 的内存段。

### 示例程序

在 Arduino IDE 的 [*File → Examples → HomeSpan → Other Examples → Pixel*](../examples/Other%20Examples/Pixel) 中可找到完整的示例，展示如何在 HomeSpan 程序中使用 **Pixel**、**Dot** 和 **WS2801_LED** 类，从 iPhone 上的“家庭”App 控制 RGB NeoPixel 设备、RGBW NeoPixel 设备、RGB DotStar 设备和 RGB WS2801 设备。  第二个示例展示了如何实现带有独立“家庭”App 控件来分别控制 RGB 和 WC LED 的 RGBWC NeoPixel 灯带，可以在 Arduino IDE 的 [*File → Examples → HomeSpan → Other Examples → Pixel-RGBWC*](../examples/Other%20Examples/Pixel-RGBWC) 中找到。

要查看对 Pixel 库更完整的功能展示，请参阅 [节日灯光](https://github.com/HomeSpan/HolidayLights) 项目，位于 [HomeSpan 项目页面](https://github.com/topics/homespan)。  此程序演示如何利用 Pixel 库在 60 像素 RGBW 灯带上产生各种特殊效果。  此程序还展示了如何使用 HomeSpan 的 [自定义特征宏](Reference.md#custom-characteristics-and-custom-services-macros) 实现特效“选择器”按钮，供 Eve for HomeKit App 使用。

---

[↩️](../README.md#resources) 返回欢迎页面
