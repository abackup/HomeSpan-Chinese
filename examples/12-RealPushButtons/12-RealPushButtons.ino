/*********************************************************************************
 *  MIT License
 *  
 *  Copyright (c) 2020-2026 Gregg E. Berman
 *  
 *  https://github.com/HomeSpan/HomeSpan
 *  
 *  Permission is hereby granted, free of charge, to any person obtaining a copy
 *  of this software and associated documentation files (the "Software"), to deal
 *  in the Software without restriction, including without limitation the rights
 *  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *  copies of the Software, and to permit persons to whom the Software is
 *  furnished to do so, subject to the following conditions:
 *  
 *  The above copyright notice and this permission notice shall be included in all
 *  copies or substantial portions of the Software.
 *  
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *  SOFTWARE.
 *  
 ********************************************************************************/
 
////////////////////////////////////////////////////////////
//                                                        //
//    HomeSpan：面向 ESP32 的 HomeKit 实现                //
//    ------------------------------------------------    //
//                                                        //
// 示例 12：实体按钮                                      //
//             * 手动控制可调光 LED                       //
//                                                        //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 
#include "DEV_LED.h"     

void setup() {

  // 在示例 11 中，我们看到如何通过自动重置特征，让它在短时间后“关闭”，从而在 HomeKit 中模拟按钮卡片。
  // 但有时我们希望用实际的实体按钮（或瞬时开关）物理控制设备，触发开启灯具或风扇、打开车库门等操作。
  // 此外，还希望 HomeKit 能反映这些手动操作导致的设备变化，即 HomeKit 应当知道灯具何时被手动打开或关闭。

  // 一种实现方式是向派生服务的 loop() 方法添加自定义代码，用于监视按钮、检查何时按下、消除按钮抖动、按下时执行操作，并通过 setVal() 方法将操作通知 HomeKit。
  // 或者，也可以直接使用 HomeSpan 内置的 SpanButton() 对象。

  // SpanButton() 是服务级别的对象，即它会关联到最后定义的服务。通常可以直接在派生服务的构造函数内实例化一个或多个 SpanButton() 对象。
  
  // SpanButton() 支持三种触发类型：单击（SINGLE）、双击（DOUBLE）和长按（LONG）。
  
  // 触发这些不同类型所需的按压时间可通过 SpanButton() 的可选参数指定。由于大多数按钮在按下（以及松开）时会产生抖动噪声，
  // 因此触发 SINGLE 的默认时间为 5ms。可以将其设置为更长时间，但不建议设置为更短时间，除非利用硬件为开关消抖，否则可能发生误触发。
  
  // SpanButton() 构造函数接受 5 个参数，顺序如下：
  //
  // pin         - 按钮所连接的引脚编号（必需）
  // longTime    - 判定为长按（LONG）所需的最短持续按压时间（毫秒；可选，默认 2000 ms）
  // singleTime  - 判定为单击（SINGLE）所需的最短持续按压时间（毫秒；可选，默认 5 ms）
  // doubleTime  - 判定为双击（DOUBLE）时两次按压间的最长间隔（毫秒；可选，默认 200 ms）
  // triggerType - 导致引脚触发的动作（可选，默认 SpanButton::TRIGGER_ON_LOW）。内置选项包括：
  //
  // SpanButton::TRIGGER_ON_LOW:   用于将引脚连接至 GROUND 的按钮
  // SpanButton::TRIGGER_ON_HIGH:  用于将引脚连接至 VCC（通常为 +3.3V）的按钮
  // SpanButton::TRIGGER_ON_TOUCH: 用于连接触摸板或触摸传感器的引脚

  // SpanButton() 首次实例化时，HomeSpan 会按照所选 triggerType 配置指定引脚。

  // 随后，HomeSpan 持续轮询所有与 SpanButton() 对象关联的引脚并检查触发，这代表按钮已按下但尚未松开。HomeSpan 会启动计时器。
  // 如果按钮按下不到 singleTime 毫秒就松开，则不发生任何操作。如果按下超过 singleTime 毫秒但不到 longTime 毫秒就松开，则触发 SINGLE，
  // 除非在 doubleTime 毫秒内再次按下而触发 DOUBLE。如果按下超过 longTime 毫秒且未松开，则触发 LONG。触发 LONG 后计时器会重置，
  // 如果继续按住按钮，再过 longTime 毫秒还会触发另一次 LONG。这将持续到最终松开按钮。

  // 注意，如果将 longTime > singleTime，则 SpanButton() 将只触发 LONG。此外，如果将 doubleTime 设置为零，SpanButton() 将无法触发 DOUBLE。

  // 要在派生服务中使用 SpanButton()，需要实现 button() 方法。类似于 loop() 方法，button() 方法通常包含 getVal() 和 setVal() 函数的组合，
  // 以及对物理设备执行特定操作的代码（将引脚设为高或低电平、打开风扇等）。不过，loop() 方法由 HomeSpan 在每轮轮询时调用，
  // 而 HomeSpan 仅在关联到服务的按钮记录到 SINGLE、DOUBLE 或 LONG 时才调用 button() 方法。

  // 同样不同于 loop 方法，button() 方法接受两个 'int' 参数，并应按如下形式定义：
  //
  //    void button(int pin, int pressType)
  //
  // 其中 "pin" 是触发的按钮的引脚编号，pressType 对 SINGLE 设为 0，对 DOUBLE 设为 1，对 LONG 设为 2。还可以使用预定义常量 SpanButton::SINGLE、SpanButton::DOUBLE 和 SpanButton::LONG 代替数字 0、1 和 2（推荐这样做，不过在示例 16 中你会看到为何不能使用 C++ enum class 来代替这些整数）。
  
  // 当然，可以使用自己的名称代替变量 "pin" 和 "pressType"。唯一的要求是定义符合 "void button(int, int)" 签名。
  // HomeSpan 首次启动时会检查所有包含一个或多个 SpanButton() 实例的服务，确保你已经实现自己的 button(int, int) 方法。否则，HomeSpan 将在串口监视器上打印警告消息。
  // 即使实例化了 SpanButton() 却忘记创建 button() 方法，或创建时使用了错误的参数，也不会造成不良后果。但按钮按下操作也不会产生效果，会直接被忽略。
  //
  // C++ 注意：为加强检查，还应在方法定义末尾添加上下文关键字 "override"，如下所示：
  //
  //    void button(int buttonPin, int pressType) override {...your code...}
  //
  // 这样做可以让编译器检查你确实覆盖了基类的 button() 方法，而非无意创建了签名不正确、永远不会被 SpanButton() 调用的新 button() 方法。
  // 事实上，也可以在 update() 和 loop() 方法定义中添加 "override"，正如之前所有示例中所做的那样。

  // 为了演示 SpanButton 在实际中的工作方式，我们将从示例 6 使用的可调光 LED 代码开始实现一个可调光 LED，
  // 不过会添加三个 SpanButton() 对象来执行不同功能，展示不同的按压类型。
  //
  // * “电源”SpanButton：响应 SINGLE 来切换电源，响应 DOUBLE 来打开电源并将亮度设置为“收藏”亮度，
  // 响应 LONG 来设置新的“收藏”亮度。
  //
  // * “提高亮度”SpanButton：响应 SINGLE 将亮度提高 1%，响应 LONG 反复将亮度提高
  // 10%，并响应 DOUBLE 直接跳至最高亮度。
  //
  // * “降低亮度”SpanButton：响应 SINGLE 将亮度降低 1%，响应 LONG 反复将亮度降低
  // 10%，并响应 DOUBLE 直接跳至最低亮度。
  
  // 与往常一样，全部代码位于 DEV_LED.h 中，NEW! 注释突出标出了重要变化。还会看到，我们扩展了此版本派生可调光 LED 服务的构造函数，
  // 使其包含各个按钮的引脚编号。详见 DEV_LED.h。
  
  Serial.begin(115200);

  homeSpan.setLogLevel(1);

  homeSpan.begin(Category::Lighting,"HomeSpan PushButtons");

  SPAN_ACCESSORY("PushButton LED");           // 可调光 LED 配件（注意，本示例不需要网桥配件）
    new DEV_DimmableLED(17,23,5,18);          // NEW! 添加了三个额外参数来指定三个 SpanButton() 的引脚编号，见 DEV_LED.h
 
} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束

// //////////////  补充说明 ////////////////////////
  
  // 默认值与备选构造函数
  // --------------------------------------------
  
  // 如本示例所示，以下语句创建适用于通过按钮将引脚 23 连接至 GROUND 的 SpanButton，并使用 SpanButton 的 longTime、singleTime 和 doubleTime 默认值：
  //
  //    new SpanButton(23);
  //
  // 这与显式将每个参数设置为默认值完全相同：
  //
  // new SpanButton(23,2000,5,200,SpanButton::TRIGGER_ON_LOW);  // 等效于上面的写法
  //    
  // 如果希望使用 SpanButton::TRIGGER_ON-HIGH 创建通过按钮将引脚 23 连接至 VCC 的 SpanButton，则需要显式设置其他所有参数，
  // 即使其默认值已满足要求也一样，因为 triggerType 是构造函数中的最后一个参数：
  //
  //    new SpanButton(23,2000,5,200,SpanButton::TRIGGER_ON_HIGH);
  //
  // 因为这可能比较繁琐，SpanButton 还提供一个备选构造函数，其 triggerType 是第二个参数而不是最后一个。在此情况下，triggerType 为必需参数，但 longTime、singleTime 和 doubleTime 依然可选。
  //
  // 例如，下面的语句创建适用于将引脚 23 连接至触摸板或触摸传感器的 SpanButton，并使用 SpanButton 的 longTime、singleTime 和 doubleTime 默认值：
  //
  //    new SpanButton(23,SpanButton::TRIGGER_ON_TOUCH);
  //
  // 当然，这等效于：
  //
  //    new SpanButton(23,SpanButton::TRIGGER_ON_TOUCH,2000,5,200);

  
  // 触摸板/触摸传感器校准
  // ----------------------------
  
  // SpanButton 利用 ESP32 的内部触摸感应外设监视引脚上的“触摸”操作。为了准确检测触摸，需要根据实际触摸板的大小和形状设置若干参数。
  // 当使用 triggerType=SpanButton::TRIGGER_ON_TOUCH 实例化 SpanButton() 时，SpanButton 会自动校准，并设置适当的触摸检测阈值。
  //
  // 不过，如果有需要，可以使用以下两个类级别函数覆盖此校准过程：
  //
  // SpanButton::setTouchThreshold()    - 显式设置触摸检测阈值（即覆盖自动校准）
  // SpanButton::setTouchCycles()       - 显式设置 ESP32 内部触摸外设的测量和休眠时间
  //
  // 有关如何使用这些可选函数的详细信息，请参阅 API 参考中的 SpanButton 部分。


  // triggerType 函数
  // -------------------------
  
  // 尽管 SpanButton 支持的三个 triggerType 对象（SpanButton::TRIGGER_ON_LOW 等）看起来像常量，但实际上它们是各自接受单个整数参数的布尔函数。
  // SpanButton 调用 triggerType 函数时，会将构造函数中指定的引脚编号作为整数参数传递；如果与该引脚编号关联的“按钮”已“按下”，则 triggerType 函数返回 TRUE，否则返回 FALSE。
  //
  // 例如，SpanButton::TRIGGER_ON_LOW 和 SpanButton::TRIGGER_ON_HIGH 的定义如下：
  //
  //    boolean TRIGGER_ON_LOW(int pinArg)  { return( !digitalRead(pinArg) ); }
  //    boolean TRIGGER_ON_HIGH(int pinArg) { return(  digitalRead(pinArg) ); }
  //
  // SpanButton::TRIGGER_ON_TOUCH 的定义较为复杂，因为 ESP32 触摸传感器库在读取设置为触摸传感器的引脚状态时，会返回 2 字节或 4 字节的数值，而不是简单的 0 或 1。
  // 因此，triggerType 函数必须将从触摸传感器引脚读取的数值与预先计算的“阈值”进行比较，以确定触摸板是否确实被触摸。HomeSpan 将按照上文所述自动校准此阈值。
  // 
  // 更复杂的是，ESP32 的触摸引脚与 ESP32-S2 及 ESP32-S3 的触摸引脚工作方向相反。在前者上触摸触摸板时，从触摸传感器读取的数值会减小。
  // 后者在触摸板被触摸时数值会增大。也就是说，对于 ESP32 设备，HomeSpan 使用以下 SpanButton::TRIGGER_ON_TOUCH 定义：
  //
  //    boolean TRIGGER_ON_TOUCH(int pinArg) { return ( touchRead(pinArg) < threshold ); }
  //
  // 而在 ESP32-S2 和 ESP32-S3 设备中，HomeSpan 使用将比较方向反转的定义：
  //
  //    boolean TRIGGER_ON_TOUCH(int pinArg) { return ( touchRead(pinArg) > threshold ); }
  //
  // 对于 ESP32-C3 设备，HomeSpan 根本没有定义 TRIGGER_ON_TOUCH，因为 ESP32-C3 上没有触摸引脚！
  // 如果尝试使用 triggerType=SpanButton::TRIGGER_ON_TOUCH 创建 SpanButton，或调用上述任一校准函数，编译器都会报错。
  //

  // 创建自己的 triggerType 函数
  // --------------------------------------

  // 你不必局限于 HomeSpan 的三个内置 triggerType 函数，而可以创建自己的 triggerType 函数，并将其作为 SpanButton 构造函数中的 triggerType 参数传递给 SpanButton。
  // 函数必须采用 `boolean func(int)` 形式，如果 HomeSpan 传递给函数的整数参数所对应的引脚编号关联的“按钮”已“按下”，则应返回 TRUE，否则返回 FALSE。
  // 这让你能够扩展 SpanButton 的功能，使其可用于引脚多路复用器、引脚扩展器或任何可能需要通过第三方库定制处理的设备。
  //
  // 例如，如果使用带有 Adafruit mcp 库的 MCP I/O 端口扩展器，可以为 MCP 设备上通过按钮连接到地的引脚创建如下 triggerType 函数：
  //
  //    boolean MCP_READ(int mcpPin) { return ( !mcp.digitalRead(mcpPin) ); }
  //
  // 然后，只需使用任意 SpanButton 构造函数，将 MCP_READ 作为 triggerType 参数传递给 SpanButton：
  //
  // new SpanButton(23,MCP_READ);                      // 使用默认 longTime、singleTime 和 doubleTime
  // new SpanButton(23,MCP_READ,2000,5,200);           // 显式设置 longTime、singleTime 和 doubletime
  // new SpanButton(23,2000,5,200,MCP_READ);           // 参数顺序不同的备选构造函数
  //
  // 或者，也可以使用 lambda 函数作为 triggerType 参数，从而在实例化 SpanButton 时即时创建函数：
  //
  //    new SpanButton(23,[](int mcpPin)->boolean{ return ( !mcp.digitalRead(mcpPin) ); });
  //
  // 注意：如果创建了自己的 triggerType 函数，不要忘记在实例化使用自定义函数的 SpanButton 之前，对“引脚”执行必要的初始化，以及设置/配置引脚扩展器等。HomeSpan 无法替你完成这些操作。
  //
  
  
