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
// 示例 16：带计时功能的 Web 日志                         //
//                                                        //
////////////////////////////////////////////////////////////


#include "HomeSpan.h" 
#include "DEV_LED.h"

void setup() {

// 示例 16 实现两只简单的开关型 LED，并添加 HomeSpan Web 日志功能

  Serial.begin(115200);

// 下文启用 Web 日志。第一个参数设置要保存的日志消息最大数量。当日志填满后，较新的消息将替换较旧消息。
// 第二个参数指定 HomeSpan 用于设置设备时钟的时间服务器。设置时钟是可选操作；如果不关心设备的绝对时间，
// 可以省略该参数（或设为 NULL）。第三个参数定义用于设置设备时钟的时区。第四个参数指定 Web 日志的 URL 页面。
// 有关该函数调用的完整说明及其他选项，请参阅 HomeSpan API 参考。

  homeSpan.enableWebLog(10,"pool.ntp.org","UTC","myLog");           // 在 URL /HomeSpan-[DEVICE-ID].local:[TCP-PORT]/myLog 上创建 Web 日志

// 在串口监视器中输入 “s”，查看可以复制到浏览器中的完整 Web 日志 URL。
// Web 日志输出显示各种设备参数以及通过 WEBLOG() 宏提供的任何日志消息（见 DEV_LED.h）。
  
  homeSpan.setLogLevel(1);

  homeSpan.begin(Category::Lighting,"HomeSpan LEDs");
 
  SPAN_ACCESSORY("Simple LEDs");

  SPAN_ACCESSORY("LED #1");
    new DEV_LED(16);

  SPAN_ACCESSORY("LED #2");
    new DEV_LED(17);

} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束
