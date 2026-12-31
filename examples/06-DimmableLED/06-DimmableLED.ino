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
// 示例 6：一个可实际开关的 LED 和一个                    //
//            可实际调光的 LED，两者均基于                //
//            LightBulb 服务                              //
//                                                        //
////////////////////////////////////////////////////////////


#include "HomeSpan.h" 
#include "DEV_LED.h"          

void setup() {

  // 示例 6 修改了示例 5，使 LED #2 能够调光，而不只是开关。需要创建名为 "DEV_DimmableLED" 的新派生服务。
  // 无需新建文件保存定义，只需将其附加到已经包含示例 5 开关 LED 控制代码的 DEV_LED.h 文件末尾。
  // 将相似服务归入同一个 ".h" 文件，有助于组织自定义设备。

  // 与往常一样，已删除之前的全部注释，仅显示相对于上一个示例的更改。

  // 注意：原始 Arduino/ESP32 代码库不包含通常用于输出 PWM 以控制 LED 亮度的 analogWrite() 函数。
  // 不过，ESP32 代码库本身包含一组用于创建 PWM 输出的函数，ESP32 芯片内置专门用于此目的的 PWM 功能。
  
  // HomeSpan 将全部 PWM 功能封装到一个名为 LedPin 的集成类，便于定义可调光 LED 引脚并将 PWM 输出电平（占空比）设置在 0-100% 范围内。
  // DEV_DimmableLED 中展示了 LedPin 类的用法。
  
  Serial.begin(115200);

  homeSpan.begin(Category::Lighting,"HomeSpan LEDs");

  /////////    

  new SpanAccessory();                                   // 网桥配件

    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("LED Bridge");

  /////////    

  new SpanAccessory();                                   // 开关式 LED 配件
  
    new Service::AccessoryInformation(); 
      new Characteristic::Identify();          
      new Characteristic::Name("On-Off LED");

    new DEV_LED(16);                // 创建连接至引脚 16 的开关式 LED（与示例 5 相同）

  /////////    

  new SpanAccessory();                                   // 可调光 LED 配件
  
    new Service::AccessoryInformation();    
      new Characteristic::Identify();
      new Characteristic::Name("Dimmable LED");
       
    new DEV_DimmableLED(17);        // 新增！创建连接到引脚 17 的可调光（PWM 驱动）LED。见 DEV_LED.h 末尾新代码

} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束
