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
// 示例 5：两个基于 LightBulb 服务的                      //
//            可实际开关的 LED                            //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 
#include "DEV_LED.h"          // 新增！包含新文件 DEV_LED.h，下文将完整说明

void setup() {

  // 首次点亮！通过 HomeKit 控制 LED！
  
  // 示例 5 在示例 1 的基础上加入实际驱动连接至 ESP32 的 LED 所需的代码。回顾示例 1，我们已实现了在“家庭”App 中创建配件卡片以控制开关灯具的全部功能，
  // 尽管它实际上并未操作 ESP32 的任何硬件。为了操作实际设备，需要对 HomeSpan 编程，使其响应来自“家庭”App 的 "update" 请求，对实际灯具执行某种操作。
  
  // 虽然 HomeKit 本身会向单个特征发送 "update" 请求，但当服务包含多个特征（例如 On() 和 Brightness()）时，这并不直观，还会使编码变得复杂。
  // 为了极大地方便用户，HomeSpan 采用的是更新服务而非单个特征的框架。它调用每个服务的 update() 方法，并使用标志表明 HomeKit 请求更新该服务内的所有特征。
  // 用户只需编写实现实际操作的代码，根据更新是否成功返回 true 或 false。底层细节均由 HomeSpan 负责。

  // HomeKit 定义的每个服务（如 Service:LightBulb、Service:Fan，甚至 Service::AccessoryInformation）都实现一个 update() 方法，其默认行为是不执行任何操作，只返回 true。
  // 要实际操作现实中的设备，需要用自己的代码重写此默认 update() 方法。最简单的方式是基于 HomeSpan 内置服务之一创建派生类。
  // 在派生类中，可以按需执行初始化流程，使用自己的代码重写 update() 方法，甚至创建其他任何所需的方法或类专属变量，以全面控制复杂设备。
  // 最重要的是，派生类能够接受参数，使其更通用、可重复使用（见下文），也能转换为独立模块（同样见下文）。

  // HomeSpan 实现的任意 HomeKit 服务（见 https://github.com/HomeSpan/HomeSpan/blob/master/docs/ServiceList.md）都可以用作派生服务的父类。

  // 首先基本重复示例 1 的代码，但做几项关键更改。为了便于阅读，直接重复示例 1 的代码行已删除之前的注释，并添加新注释以明确指出新代码。

  // 注意：下方程序假定 LED 连接到设备的引脚 16 和 17。如果使用不同引脚，则需相应修改参数。
  // 此外，如果设备没有这些引脚，或有但已保留作其他用途，则设备可能反复崩溃和重启，除非改为设备支持的有效引脚编号。

  Serial.begin(115200);

  homeSpan.begin(Category::Lighting,"HomeSpan LEDs");

  // 由于程序将实现多个配件，“家庭”App 会认为它是网桥设备，因此先创建必需的网桥配件。

  new SpanAccessory();                                    // 第一个定义的配件是网桥配件。它只包含 AccessoryInformation() 服务

    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("LED Bridge");               // 这是开始配对后“家庭”App 显示的网桥名称
  
  /////////    

  new SpanAccessory();                                    // 现在创建 "LED 1" 的配件。LED 将连接到引脚 16
  
    new Service::AccessoryInformation();                  // 一如既往，先创建 AccessoryInformation() 服务
      new Characteristic::Identify();
      new Characteristic::Name("LED 1");                    // 这是配件卡片使用的名称

  // 在示例 1 中，此处实例化了 LightBulb 服务及其 "On" 特征。现在要替换这两行（通过将它们注释掉）……

  //  new Service::LightBulb();                   
  //    new Characteristic::On();                 

  // ……替换为一行新代码，实例化一个名为 DEV_LED() 的新类：

    new DEV_LED(16);        // 此处实例化新的 LED 服务。在哪里定义？Characteristic::On 怎么处理？继续阅读……

  // DEV_LED 的完整定义和代码在名为 "DEV_LED.h" 的单独文件中实现，由程序顶部的 #include 指定。
  // 前缀 DEV_ 并非必需，但为所有设备专属服务命名时，这是很实用的约定。注意 DEV_LED 将包含服务的所有必需特征，
  // 因此无需单独实例化 Characteristic::On --- HomeSpan 对 DEV_LED 所需的全部内容都应在 DEV_LED 内实现（其实并不多）。
  // 最后，注意 DEV_LED 接受一个整型参数。如果猜到它是连接 LED 的引脚编号，那就猜对了。其工作原理详见 DEV_LED.h。

  // 此外，不必将 DEV_LED 结构定义在单独的文件中，也可以直接在 *.ino 文件里实现此类结构。
  // 教程示例通常使用单独文件保持整洁并提高可读性，但在 HomeSpan 附带的 "Other Examples" 部分，你会发现有时结构会被精简，所有内容都实现于单个程序文件中。

  /////////    

  new SpanAccessory();                                    // "LED 2" 的配件与 "LED 1" 遵循相同模式
  
    new Service::AccessoryInformation();    
      new Characteristic::Identify();                   
      new Characteristic::Name("LED 2");
  
    new DEV_LED(17);                                      // 注意如何使用同一个 DEV_LED 结构创建连接不同引脚的第二个 LED

} // setup 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束
