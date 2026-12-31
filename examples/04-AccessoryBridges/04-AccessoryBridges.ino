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
// 示例 4：HomeKit 网桥及网桥配件                         //
//                                                        //
////////////////////////////////////////////////////////////


#include "HomeSpan.h"

void setup() {

  // 目前创建的每台 HomeKit 设备均仅包含一个配件。HomeKit 设备也可包含多个独立配件，
  // 每个配件由“家庭”App 中独立的配件卡片表示。例如，一台 HomeKit 设备可以控制多个灯具或电器，
  // 如落地灯、台扇和嵌入式灯，而不仅仅控制一个多功能电器，如之前示例中的吊扇。
 
  // Apple 将单台包含多个配件的 HomeKit 设备称为“网桥”设备。无需向 HomeSpan 程序添加特殊内容来将其配置为网桥。
  // 这是因为从 iOS 27 起，只要程序包含多个配件，“家庭”App 就会自动将其视为网桥设备。

  // 不过，有一点需要注意：配对网桥设备时，“家庭”App 假定第一个定义的配件代表网桥本身。
  // “家庭”App 不会为该“网桥”配件创建卡片，但会在程序内所有其他配件的设置面板中提供指向网桥的链接。
  // 因此，第一个配件只应实例化非操作性服务，例如必需的 AccessoryInformation() 服务。
  // 不要在网桥设备的第一个配件中添加任何用于实际控制的服务，如 LightBulb() 或 Fan()。这类服务可在程序定义的第一个配件以外的任意配件中创建。

  // 总结如下 ---
  //
  // * 若设备只控制单个电器，则只需创建一个配件（如示例 1、2 和 3）
  //
  // * 若设备控制两个独立电器（由两个独立配件卡片表示），则需要
  // 创建三个配件。第一个是仅包含 AccessoryInformation() 服务的“网桥”配件；
  // 第二个和第三个是实际控制用的配件，包含电器所需的任何服务。

  // 下方示例 4 展示如何创建包含 4 个实际电器的网桥设备：
 
  Serial.begin(115200); 

  homeSpan.begin(Category::Bridges,"HomeSpan Bridge");    // 此处指定 Bridges() 类别，不过也可选择任意类别

  /////////    

  new SpanAccessory();                                    // 定义的第一个配件为“网桥”配件。它只包含 AccessoryInformation() 服务
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("My Bridge");                // 这是开始配对时“家庭”App 显示的名称

  /////////    

  new SpanAccessory();                                    // 第二个配件将是第一个实际电器，即示例 3 中的高级吊扇
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("Variable-Speed Fan");
                      
    new Service::LightBulb();
      new Characteristic::On(true);
      new Characteristic::Brightness(50);
      new Characteristic::ConfiguredName("Main Light");

    new Service::LightBulb();
      new Characteristic::On();
      new Characteristic::ConfiguredName("Night Light");       
      (new Characteristic::Brightness())->setRange(0,100,50);
    
    new Service::Fan();
      new Characteristic::Active();             
      new Characteristic::RotationDirection();
      (new Characteristic::RotationSpeed(50))->setRange(0,100,25);
      new Characteristic::ConfiguredName("Big Fan");

  /////////    

  new SpanAccessory();                                    // 第三个配件控制两盏不同的落地灯
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("Floor Lamps"); 

    new Service::LightBulb();
      new Characteristic::On();
      new Characteristic::ConfiguredName("Chair Lamp");

    new Service::LightBulb();
      new Characteristic::On();
      new Characteristic::ConfiguredName("Couch Lamp");
      
  /////////    

  new SpanAccessory();                                    // 第四个配件控制可调光的嵌入式灯
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("Recessed Lights"); 

    new Service::LightBulb();
      new Characteristic::On();
      new Characteristic::Brightness();

  /////////    

  new SpanAccessory();                                    // 第五个配件控制一个简单台灯
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("Desk Lamp");

    new Service::LightBulb();
      new Characteristic::On();
      new Characteristic::ConfiguredName("Reading Light");


} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束

//////////////////////////////////////

// ------ 网桥补充说明 ------
//
// * 即使只控制单个电器，能否创建网桥设备？可以。此类程序将定义两个配件。
// 第一个是网桥，第二个是实际电器。那么是否应该为单个电器创建网桥设备？
// 这只取决于个人偏好，因为两种情况下配件卡片的操作方式相同。
//
// * 单个网桥设备可以创建多少个配件？HAP 规范规定网桥设备可包含
// 最多 150 个配件。这确实已在 HomeSpan 中测试过。
//

// ------ 关于 Name() 和 ConfiguredName() 特征的补充说明 ------
//
// 含有多个配件的设备有一个优点：它们很适合作为教程，展示不同设置如何影响各配件的外观和功能。
// 如示例 2 所述，如果配件包含多个服务，可以为每个服务指定名称，并在打开其配件卡片时由“家庭”App 显示。
//
// 注意，在上述程序中，第二和第三个配件都包含多个同类型服务。
// 因此，“家庭”App 将使用 Name() 特征为各配件卡片添加标签，而 ConfiguredName() 特征将为打开配件卡片后显示的每个“重复”服务的控件添加标签。
//
// 相比之下，第四个配件只包含一个服务，因此似乎没有必要创建 ConfiguredName() 特征，
// 因为打开配件卡片时“家庭”App 不会显示该名称。
//
// 不过，在第五个配件中，尽管 LightBulb() 服务是该配件唯一的服务，且打开卡片后灯泡控件下方不会显示此名称，
// 我们仍为该服务添加了 ConfiguredName() 特征。如果将此程序配对，你将在“家庭”App 看到，
// 当只包含一个控制服务的配件同时具有 Name() 和 ConfiguredName() 特征时，
// 配件卡片本身显示 ConfiguredName("Reading Light") 而不是 Name("Desk Lamp")！
//
// 这为何值得注意？因为 HomeKit 对 Name() 和 ConfiguredName() 特征的处理完全不同。
// “家庭”App 只读取 Name() 特征，从不写入。若在“家庭”App 内更改根据 Name() 特征命名的配件卡片的名称，“家庭”App 不会通知你的设备此项更新。
// 因此更改后，设备上的 Name() 特征将不再与“家庭”App 中显示的名称匹配。
//
// 相反，ConfiguredName() 特征完全可读写。如果在程序中动态更改它，“家庭”App 将反映这些变化。
// 不仅如此，如果在“家庭”App 中进行更改，更新也将传输至设备，使两者保持同步。
//
// 要自行验证，在配对上述程序后，通过串口监视器输入 'I'，即可查看每个特征的完整值列表。
// 在“家庭”App 中更改若干名称，并再次输入 'I'。可以看到，使用 ConfiguredName() 特征创建的名称与“家庭”App 保持同步；使用 Name() 特征创建的名称则不会反映这些更改。




