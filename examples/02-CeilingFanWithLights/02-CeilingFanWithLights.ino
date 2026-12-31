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
// 示例 2：带两盏集成开关灯的                             //
//            简单开关式吊扇                              //
//                                                        //
////////////////////////////////////////////////////////////


#include "HomeSpan.h"         // 始终先包含 HomeSpan 库

void setup() {

  // 示例 2 在示例 1 的基础上展示如何向单个配件添加多个服务，从而创建多功能配件，例如同时包含主灯和夜灯的吊扇。
  // 本示例还介绍用于为每个服务指定名称的可选 ConfiguredName() 特征。这样就可以在“家庭”App 中提供标签，告知用户哪个灯泡开关控制主灯、哪个控制夜灯。

  // 为清晰起见，已删除与上一个示例相同代码行的注释
   
  Serial.begin(115200);

  homeSpan.begin(Category::Fans,"HomeSpan Ceiling Fan");    // 初始化 HomeSpan - 注意类别已设置为 "Fans"

  new SpanAccessory();
  
    new Service::AccessoryInformation();                    // 与上一个示例一样，每个配件必须先创建必需的 AccessoryInformation() 服务
      new Characteristic::Identify();
      new Characteristic::Name("My Ceiling Fan");             // 此处创建配件卡片的名称（可随时在“家庭”App 中修改）

    new Service::LightBulb();                               // 接下来创建第一个 LightBulb() 服务
      new Characteristic::On();                               // 同前，需定义必需的 On() 特征。然后……
      new Characteristic::ConfiguredName("Main Light");       // 新增：使用 ConfiguredName() 特征为这个特定服务指定名称

    new Service::LightBulb();                               // 现在添加第二个 LightBulb() 服务……
      new Characteristic::On();                               // 创建必需的 On() 特征……
      new Characteristic::ConfiguredName("Night Light");      // ……并指定其名称

    new Service::Fan();                                     // 最后创建 Fan() 服务
      new Characteristic::Active();                           // 注意，Fan() 服务需要 Active() 特征来开关风扇
      new Characteristic::ConfiguredName("Big Fan");          // 如上，为该服务创建专属名称


  // 如果一切正常，配对完成后应在“家庭”App 中看到一个名为 "My Ceiling Fan" 的卡片。
  // 点击该卡片后，“家庭”App 应显示三个开关控件：
  // 
  // * 一个名为 "Main Light" 的灯开关
  // * 一个名为 "Night Light" 的灯开关，以及
  // * 一个风扇开关……没有标签？

  // 风扇开关没有标签是因为（至少截至 iOS 27.2）“家庭”App 仅在单个配件内存在需要通过标签区分的同类控件时才显示标签。
  // 由于示例中只有一个 Fan() 服务，不存在歧义，因此“家庭”App 忽略了指定的名称。
  // 要自行验证，可取消下方代码的注释并添加第二个 Fan() 服务：

    // new Service::Fan();                                     // 添加第二个 Fan 服务
    //   new Characteristic::Active();                  
    //   new Characteristic::ConfiguredName("Small Fan");

  // 注意，通常更改程序中的服务及特征时，需要取消配对设备、在串口监视器中输入 'H' 重置 HomeKit 设备 ID，再通过“家庭”App 重新配对。
  // 但有些更改，例如在程序末尾添加新服务，不会改变现有服务，而仅扩展程序的 HAP 数据库。这种情况下无需取消配对和重新配对。
  // 只需重新编译程序，重新连接网络后关闭并再次打开“家庭”App（或等待一分钟左右）。配件应自动更新以反映新程序，你会看到配件如今包含：
  //
  // * 一个名为 "Main Light" 的灯开关
  // * 一个名为 "Night Light" 的灯开关
  // * 一个名为 "Big Fan" 的风扇开关，以及
  // * 一个名为 "Small Fan" 的风扇开关，正如预期。

  // 其他需要注意的事项：
  //
  // * 使用 ConfiguredName() 特征指定的名称，可随时通过“家庭”App 中
  // 配件的设置面板进行更改。但是，与配件卡片关联的 Name() 特征不同，
  // 使用 ConfiguredName() 设置的单个服务名称只在完成配对后显示，在配对过程中不会显示。
  //
  // * 如前所述，ConfiguredName() 特征是可选的。若未指定，“家庭”App 将自行选择名称
  // 为每个服务命名并确保其唯一（例如 Light 1、Light 2、Fan 1、Fan 2 等）
  //
  // * 对于包含多个独立服务的配件（如上述程序），“家庭”App 提供一个选项
  // （位于配件的设置面板），名为 "Show as Separate Tiles"（显示为单独卡片）。此时每个服务都以独立卡片显示，
  // 并使用上述 ConfiguredName() 指定的名称，无论是否有多个类似服务。
  //
  //  
  
} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束
