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
// 示例 13：无状态可编程开关                              //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 
#include "DEV_ProgButton.h"     

void setup() {

  // 示例 13 未引入任何新的 HomeSpan 功能，而是展示了可以轻松通过 HomeSpan 使用的一项独特的 HomeKit 功能。
  // 在之前所有示例中，我们都使用 ESP32 控制本地电器，即直接连接到 ESP32 设备的电器。我们看到，既可以通过 iOS 或 macOS 上的 HomeKit “家庭”App 控制设备，也可以通过添加直接连接至 ESP32 设备的本地按钮来控制。

  // 在本示例中，我们进行反向操作：使用 ESP32 上的按钮来控制其他 HomeKit 设备。
  
  // 为此，使用 HomeSpan 的 StatelessProgrammableSwitch() 服务。与示例 9 中详细介绍的温度和空气质量传感器等只读服务类似，StatelessProgrammableSwitch() 服务仅监听来自 HomeSpan 的事件通知，而不尝试控制或更新 HomeSpan 设备上的任何内容。
  // 更具体地说，StatelessProgrammableSwitch() 服务监听 HomeSpan 发出的 SINGLE、DOUBLE 或 LONG 按键事件通知。
  
  // 这些按压操作的具体含义不由 HomeSpan 控制，而是直接在“家庭”App 中为其编程动作。
  // 这样，HomeSpan 就成为一个通用按钮平台，可以通过编程控制任何其他 HomeKit 配件，甚至触发 HomeKit 场景。

  // 运行此配置并与 HomeKit 完成配对后，“家庭”App 应出现一个标有 "PushButton Switches" 的新卡片。点击该卡片将打开新页面，你可在其中为各个按钮编程动作。
  // 可以随时更改这些动作，无需修改 HomeSpan 代码，甚至不必重启设备。

  // 相关代码非常简单，与往常一样，全部功能封装在独立文件 DEV_ProgButton.h 中。下面创建两个通用按钮，一个连接至引脚 23，另一个连接至引脚 5。详见 DEV_ProgButton.h。
  
  Serial.begin(115200);

  homeSpan.begin(Category::Switches,"HomeSpan Switches");

    // 我们编写的 DEV_ProgButton 接受两个参数。第一个为引脚编号，DEV_ProgButton.h 使用它来创建 SpanButton。第二个为索引编号，当在“家庭”App 中为各按钮编程动作时，HomeKit 会使用它作为标签。
    // 编号不必连续，也不必从 1 开始，只需唯一，以便 HomeKit 将它们区分开来。若某个配件仅包含一个无状态可编程开关服务，HomeKit 不要求索引编号。
    // 因为我们有两个开关，所以必须指定两个唯一的索引编号。
    
  SPAN_ACCESSORY("Remote Switches");
    new DEV_ProgButton(23,5);             // 在引脚 23 上创建无状态可编程开关服务，索引 index=5
    new DEV_ProgButton(5,8);              // 在引脚 5 上创建无状态可编程开关服务，索引 index=8
 
} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束
