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
// 示例 1：不实际驱动灯具的开关控制                       //
//            由基本 HomeSpan 组件构建                    //
//                                                        //
////////////////////////////////////////////////////////////


  // 欢迎使用 HOMESPAN！
  
  // 第一个示例介绍 HomeSpan 库，并演示如何组合 HomeSpan 配件、服务和特征对象，实现简单的灯具开关控制。
  // 将此程序上传至 HomeSpan 设备并与家庭配对后，iPhone、iPad 或 Mac 上的“家庭”App 中会出现新的“灯泡”卡片。
  
  // 虽然卡片可正常操作（即能够切换灯泡的开启或关闭状态），但暂不将实际灯具或 LED 连接到 HomeSpan 设备，所以不会有真实灯具点亮。
  // 本示例及接下来的几个示例将着重学习 HomeKit 控件的各种配置方式。从示例 5 开始，我们会将 LED 连接到设备，并介绍如何通过“家庭”App 实际打开和关闭 LED。

  // 注意：建议结合 HomeSpan GitHub 上的文档阅读所有 HomeSpan 示例。
  // 详情和参考资料见 https://github.com/HomeSpan/HomeSpan。尤其建议继续前先阅读 HomeSpan API 概览页面。

  // 现在开始……

#include "HomeSpan.h"         // HomeSpan 程序始终先包含 HomeSpan 库

void setup() {                // HomeSpan 代码应放在标准 Arduino setup() 函数中
 
  Serial.begin(115200);       // 启动串口连接，以便接收 HomeSpan 诊断信息，并通过其命令行接口（CLI）控制设备

  // HomeSpan 库创建名为 "homeSpan" 的全局对象，封装全部 HomeSpan 功能。
  // begin() 方法用于初始化 HomeSpan 并启动所有 HomeSpan 进程。
  
  // 前两个参数是设备类别和设备名称，HomeKit 在首次将 HomeSpan 设备与 iPhone 配对时使用它们配置“家庭”App 中显示的设备图标和名称。
  // begin() 方法的其他可选参数详见 HomeSpan API 参考。
  
  // 重要：下方选择的设备名称必须在所有 HomeSpan 设备中保持唯一！

  homeSpan.begin(Category::Lighting,"HomeSpan LightBulb");   // 初始化 HomeSpan；将设备名称设为 "HomeSpan Lightbulb"，设备类别设为 Lighting

  // 接下来构建一个简单的 HAP 配件数据库，其中包含一个配件、两个服务，每个服务均包含其必需的特征及一些可选特征。
  
  new SpanAccessory();                              // 首先使用 SpanAccessory() 创建新配件，无需参数

    new Service::AccessoryInformation();            // HAP 要求每个配件首先实现 AccessoryInformation() 服务

  // AccessoryInformation() 服务唯一必需的特征是特殊的 Identify() 特征。
  // 后续示例会介绍其用法；现在只需确保包含它：
  
      new Characteristic::Identify();               // 创建必需的 Identify 特征（无需参数）
      
  // Accessory Information 服务还包含五个可选特征。首个 Name() 特征非常重要，因为它允许定义配件本身的名称。
  // 它与上方定义的设备名称不同：设备名称仅用于配对时显示设备名称，而 Name() 特征是在“家庭”App 中配件卡片本身显示的名称。

  // 配对期间，“家庭”App 要求命名配件时，会用该特征所选择的名称预填字段。
  // 你可以在配对时或以后通过“家庭”App 中配件卡片的设置面板更改名称，因此下方选定的名称并非十分关键，但它有助于用户了解正在配对哪个配件。
  // 如果不创建 Name() 特征，“家庭”App 不会在配对时预填配件名称，而是要求输入配件名称后再继续。

  // 此处为配件预填名称 "My Light"：

      new Characteristic::Name("My Light");

  // 其他四个可选特征仅供参考，其值显示在“家庭”App 中各配件的设置面板。
  // 可以取消注释这些行并实现其中的任意组合，也可以全部不实现。
                                                      
      // new Characteristic::Manufacturer("HomeSpan");   // 配件制造商（任意文本字符串，不同配件可以相同）
      // new Characteristic::SerialNumber("123-ABC");    // 配件序列号（任意文本字符串，不同配件可以相同）
      // new Characteristic::Model("120-Volt Lamp");     // 配件型号（任意文本字符串，不同配件可以相同）
      // new Characteristic::FirmwareRevision("0.9");    // 配件固件（任意文本字符串，不同配件可以相同）

  // 配件所必需的 AccessoryInformation() 服务及其特征已定义，现在可以创建 LightBulb() 服务

    new Service::LightBulb();                       // 创建 LightBulb() 服务
      new Characteristic::On();                       // 该服务需要 On() 特征来开关灯具

  // 这就是从零定义数据库所需的全部内容，包括控制单个灯泡必需的所有 HAP 元素。
  // 当然，此程序暂时不包含灯具实际运行的代码，没有实际可开关的设备。
  // 但“家庭”App 中仍然会显示可切换开关的灯泡卡片。

} // setup() 结束

//////////////////////////////////////

void loop(){

  // 上述 setup 中的代码实现了配件属性数据库，但不执行任何操作。必须持续轮询 HomeSpan，以检查控制器（如 iPhone 上的“家庭”App）发来的请求。
  // 只需在 loop() 的每次迭代中执行下方的 poll() 方法即可。
  
  homeSpan.poll();         // 运行 HomeSpan！
  
} // loop() 结束

// 恭喜！你已创建第一个 HomeSpan 程序，可以上传至 ESP32 开发板并与 HomeKit 配对。
//
//
