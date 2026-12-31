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
//    HomeSpan：ESP32 上的 HomeKit 实现                   //
//    ------------------------------------------------    //
//                                                        //
// 示例 7：将消息记录到串口监视器；                       //
//            以及 SPAN_ACCESSORY() 宏的用法              //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 
#include "DEV_LED.h"     

void setup() {

  // 每当设备连接到计算机时，HomeSpan 就会向 Arduino IDE 的串口监视器发送各种消息。
  // 可使用常用的 Serial.print() 或 Serial.printf() 函数，也可以使用三个用户宏之一：LOG0()、LOG1() 和 LOG2() 输出消息。
  // 这三个宏根据 HomeSpan 的日志级别设置向串口监视器输出消息：
  
  // 设为 0 时，仅输出 LOG0() 消息；忽略 LOG1() 和 LOG2() 消息
  // 设为 1 时，输出 LOG0() 和 LOG1() 消息；忽略 LOG2() 消息
  // 设为 2 时，输出 LOG0()、LOG1() 和 LOG2() 全部消息
  
  // 示例 7 展示如何添加此类日志消息。配置与示例 6 相同，但在 DEV_LED.h 中添加了 LOG0() 和 LOG1() 消息。
  // LOG0() 消息始终输出到 Arduino 串口监视器，而仅当日志级别设为 1 或 2 时才输出 LOG1() 消息。

  // 可使用 homeSpan 的 setLogLevel() 方法更改日志级别，如下所示：
  
  // homeSpan.setLogLevel(0)     - 将日志级别设为 0
  // homeSpan.setLogLevel(1)     - 将日志级别设为 1
  // homeSpan.setLogLevel(2)     - 将日志级别设为 2

  // 应在 homeSpan.begin() 之前调用此方法 - 正确用法见下方。
  // 注意，也可通过 HomeSpan CLI，在串口监视器中输入 'L0'、'L1' 或 'L2' 来动态更改运行时日志级别。

  // LOG0()、LOG1() 和 LOG2() 宏分别有两种形式。第一种形式只接受单个参数，并通过 Serial.print(var) 函数输出消息。
  // 它允许输出任何单个变量或文本消息，但无法控制格式或一次输出多个变量。第二种形式接受多个参数，其中第一个是标准 C++ 格式字符串，其余参数根据该格式字符串处理。
  // 这种形式使用可变参数函数 Serial.printf(char *fmt [,var1, var2...])。
  
  // 建议：HomeSpan ESP32 用于物理连接实际设备，因此你可能拥有许多分别配置不同配件组合的 ESP32。
  // 为了方便识别，建议在各派生服务（如 DEV_LED）的构造函数中添加含初始化消息的 LOG0() 语句。这样 HomeSpan 就可以在启动时“报告”其配置。
  // 示例见 DEV_LED。

  // 此外，示例 7 介绍 HomeSpan 的 SPAN_ACCESSORY(NAME) 宏。这个“便捷”宏会展开为以下四行常用代码，我们在之前的所有示例中反复使用了这些代码：
  //
  //    new SpanAccessory();
  //      new Service::AccessoryInformation();
  //      new Characteristic::Identify();
  //      new Characteristic::Name(NAME);
  //
  // 如下所示，使用这个宏可减少冗余，使程序更易阅读：
  
  Serial.begin(115200);

  homeSpan.setLogLevel(1);                                // 新增！将日志级别设为 1，从而输出 LOG1() 消息

  homeSpan.begin(Category::Lighting,"HomeSpan LEDs");
  
  SPAN_ACCESSORY("LED Bridge");                           // 新增！使用 SPAN_ACCESSORY() 宏创建必需的网桥配件

  SPAN_ACCESSORY("On-Off LED");                           // 此处使用 SPAN_ACCESSORY() 宏创建开关式 LED
    new DEV_LED(16);                                          

  SPAN_ACCESSORY("Dimmable LED");                         // 最后创建可调光 LED 配件
    new DEV_DimmableLED(17);                                                                                     

} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束

//////////////////////////////////////

// 结束说明：
//
// 添加到 DEV_DimmableLED() 服务的 LOG 消息，使我们可以准确查看 HomeKit 在响应“家庭”App 中的控件操作时如何及何时更新电源与亮度值。
// 通过可调光 LED 配件卡片直接开关 LED 时，观察 LOG 消息显示的内容。现在打开卡片并更改亮度。
// 分别在 LED 已开启和当前关闭时更改亮度，观察 LOG 消息的差异。HomeKit 有时只更新电源，有时只更新亮度，有时两者都更新，具体取决于实际需要。


