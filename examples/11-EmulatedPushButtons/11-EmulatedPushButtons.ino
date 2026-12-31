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
// 示例 11：模拟按钮                                      //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 
#include "DEV_Blinker.h"     

void setup() {

   // 虽然 HomeKit 和 HomeKit 配件协议（HAP）规范为创建可通过 iOS 和 macOS 控制的设备提供了十分灵活的框架，但并未包含所有可能需要的功能。
   //
   // HomeKit 似乎缺少一种很常见的特征，即遥控器上常见的简单按钮。与具有“开”或“关”状态的开关不同，按钮没有状态。
   // 按下按钮时它会执行某个操作，然后就不再有任何动作，直至下一次按下。
   //
   // 虽然 HomeKit 不包含这样的特征，但可以很容易地在 HomeSpan 中模拟。只需定义一个包含布尔型特征（例如 On() 特征）的服务，
   // 并创建一个 update() 方法，用于执行“按钮”被“按下”（即设置为 true）时要执行的操作。
   // 
   // 做到这里，就能在 HomeKit 中获得行为类似按钮的设备，但它的外观不像按钮，因为每次按下 HomeKit 中设备卡片时，控制器都会在显示开启和关闭状态之间切换。
   // 如果实际想要重新触发某种“开启”操作，但点击已经显示 ON 的卡片却会切换到 OFF，这种体验并不理想。
   //
   // 理想情况下，希望 HomeKit 在你按下设备卡片时以点亮的方式确认操作、向 update() 发送请求，然后在一两秒后自动恢复为“关闭”状态。
   // 这样才真正模拟了发光按钮。
   //
   // 幸运的是，通过服务的 loop() 函数，可以很容易地在 HomeSpan 中模拟此功能。像通常一样编写具有自身 update() 方法的派生服务，
   // 然后实现一个 loop() 方法，在指定时间之后“重置”一个或多个特征。这和前两个示例中通过 loop() 方法执行的操作类似，但要简洁得多：
   // 唯一的逻辑是使用 timeVal() 和 setVal()，在几秒后将特征值设置为“关闭”。
   //
   // 示例 11 通过实现一个让 LED 闪烁三次的“按钮”服务来展示此功能。它本身用途不大，
   // 但很好地展示了如何实现向电视发送音量增大命令的红外 LED，或控制吊扇等远程设备的射频发射器。
   //
   // 全部功能均封装在新定义的 "DEV_Blinker" 服务中，可在 DEV_Blinker.h 中找到。这个新服务类似于示例 5 中的 DEV_LED 服务，经过修改后成为通用的闪烁 LED。

   // 注意，本程序只有一个实际运行的配件，因此无需将其配置为网桥。

  Serial.begin(115200);

  homeSpan.begin(Category::Lighting,"HomeSpan Blinker");
  
  SPAN_ACCESSORY("LED Blinker");                            // LED 闪烁器配件
    new DEV_Blinker(16,3);                                  // DEV_Blinker 接受两个参数：引脚和闪烁次数

} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束
