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
// 示例 8：控制全彩 RGB LED                               //
//                                                        //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 
#include "DEV_LED.h"     

void setup() {

  // 示例 8 展示如何控制共阴极 RGB LED，以设置任意颜色和亮度。
  // 下方的配置现在应该很熟悉了。我们创建一个名为 DEV_RgbLED() 的新派生服务，包含全部所需逻辑。所有代码均可在 DEV_LED.h 中找到。
  // 为完整起见，此配置还包含之前示例中的开关式 LED 和可调光 LED。
  
  Serial.begin(115200);

  homeSpan.setLogLevel(1);

  homeSpan.begin(Category::Lighting,"HomeSpan LEDs");
  
  SPAN_ACCESSORY("LED Bridge");             // 网桥配件

  SPAN_ACCESSORY("On-Off LED");             // 开关式 LED 配件
    new DEV_LED(16);                                          

  SPAN_ACCESSORY("Dimmable LED");           // 可调光 LED 配件
    new DEV_DimmableLED(17);

  SPAN_ACCESSORY("RGB LED");                // 新增！RGB LED 配件
    new DEV_RgbLED(32,22,23);               // 创建连接至引脚 32、22、23 的 RGB LED（分别对应 R、G、B LED 阳极）
      
} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束
