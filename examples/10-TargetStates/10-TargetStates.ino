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
// 示例 10：目标状态和当前状态                            //
//             * 实现车库门开启装置                       //
//             * 实现电动窗帘                             //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 
#include "DEV_DoorsWindows.h" 

void setup() {

  // 在示例 9 中，我们演示了如何为服务实现 loop() 方法以持续监控设备，并使用 setVal() 和 timeVal() 定期向 HomeKit 报告一个或多个特征的变化。
  // 该示例实现了独立工作的被动传感器，无需用户输入，因此不需要实现任何 update() 方法。

  // 在示例 10 中，我们通过实现两种新服务（车库门开启装置和电动窗帘）来演示同时使用 update() 和 loop() 方法。
  // 两项示例均展示 HomeKit 的目标状态/当前状态框架。对于需要时间执行操作的实际设备（例如关门），HomeKit 服务通常使用：
  
  // * 可写的“目标状态”特征，由 HomeKit 驱动，并作为 update() 请求发送至 HomeSpan。这些特征
  // 通常由用户在“家庭”App 中的输入驱动，例如请求打开门或关闭窗帘；以及
  
  // * 可读的“当前状态”特征，HomeSpan 在 loop() 方法中用其跟踪设备的当前状态，
  // 并使用 setVal() 方法向 HomeKit 报告变化。
  
  // 并非所有 HomeKit 服务都使用相同的特征定义目标状态和当前状态。某些服务使用自身专属的特征，另一些则使用更通用的特征。
  // 共同点似乎是，HomeKit 通过比较它所设置的目标状态特征值与它以事件通知形式接收的当前状态特征值，推测设备正在执行什么操作并相应更新配件卡片。
  // 当两者相等时，HomeKit 认为实际设备已到达所需位置；不相等时，HomeKit 认为设备正在打开、关闭、上升、下降等。
  // 有时需要进行一些实验和大量反复试验，才能充分理解各服务如何响应不同的特征值组合。
  
  // 与往常一样，我们不会将 ESP32 连接到真正的车库门或电动窗帘，而是为演示目的模拟其响应和动作。
  // 在某些方面，由于需要模拟数值，代码反而更复杂；如果真正连接车库门或电动窗帘，或许更简单！
  
  // 两个派生服务的详细注释代码可见 DEV_DoorsWindows.h。这些示例不引入新的 HomeSpan 函数，
  // 但会展示如何使用 HomeSpan 的枚举常量（而不是普通整数），为表示离散状态（例如“下降”“打开”）的特征设置数值。
  
  // 有关适用特征可用的枚举常量的完整列表，请参阅 HomeSpan 的服务与特征页面。
  
  Serial.begin(115200);

  homeSpan.setLogLevel(1);

  homeSpan.begin(Category::GarageDoorOpeners,"HomeSpan Garage");      // 虽然示例也包含窗帘，但仍可以选择车库门类别

  SPAN_ACCESSORY("Door and Window Bridge");                  // 网桥配件

  SPAN_ACCESSORY("Garage Door");                             // 车库门配件
    new DEV_GarageDoor();                                      // 创建电动车库门开启装置（定义见 DEV_DoorsWindows.h）

  SPAN_ACCESSORY("Window Shade");                            // 窗帘配件
    new DEV_WindowShade();                                     // 创建电动窗帘（定义见 DEV_DoorsWindows.h）

} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束
