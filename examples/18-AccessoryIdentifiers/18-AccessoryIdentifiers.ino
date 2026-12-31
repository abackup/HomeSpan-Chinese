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
// 示例 18：使用 Identify 特征                            //
//                                                        //
//                                                        //
////////////////////////////////////////////////////////////

// 此程序与实现两个灯泡配件的示例 5 类似，但现在还将为 Identify() 特征添加功能。

// 回想一下，所有示例程序都实例化了 Identify() 特征，因为它是 AccessoryInformation() 服务的必需特征，
// 而每个配件都必须包含该服务。因此，每个配件（如使用网桥，则包括网桥配件）均有自己的 Identify() 特征实例。

// 虽然 Identify() 特征通常不用于配件的正常运行，但首次将设备与 HomeKit 配对时可发挥作用。
// 你可能注意到，使用“家庭”App 配对设备时，在询问各配件的名称、应将配件分配到哪个房间等的每个页面底部都有 “Identify” 字样。

// 点击任意此类页面上的 “Identify”，会使 HomeKit 向对应配件关联的 Identify 特征发送更新请求。
// 与任何通过“家庭”App 更新的特征一样，这会触发对所属服务的 update() 方法的调用。

// 此功能的目的是让设备在收到请求时运行某种“识别例程”，从而让你直观确认配对的确实是正确的设备。
// 例如，如果你有三台不同的设备，分别连接至三盏不同的灯或电器，那么在开始将它们分别与“家庭”App 配对时，
// 你需要确保连接的是预期的设备。

// 识别例程可以按你的选择实现。HAP 的唯一要求是运行时间不应超过 5 秒。
// 下面的程序创建了一个识别例程，每当配件的 Identify() 特征更新时，它便在串口监视器中记录一条消息，并闪烁关联的 LED 3 次。

#include "HomeSpan.h" 

//////////////////////////////////////

// 下面是许多先前示例中使用过的同一个 DEV_LED 灯泡服务

struct DEV_LED : Service::LightBulb {

  int ledPin;
  SpanCharacteristic *power;
  
  DEV_LED(int ledPin) : Service::LightBulb(){

    power=new Characteristic::On();
    this->ledPin=ledPin;
    pinMode(ledPin,OUTPUT);    
  }

  boolean update() override {

    digitalWrite(ledPin,power->getNewVal());
    LOG0("LED %d: Power %s\n",ledPin,power->getNewVal()?"ON":"OFF");
    return(true);
  }
};

//////////////////////////////////////

// 新增：这里从 AccessoryInformation() 服务派生一个新类 DEV_INFO

// 该结构接受两个参数（name 和 ledPin），并将 `name` 赋给 Name() 特征。

// 它还实例化必需的 Identify() 特征，并实现 update() 方法，在串口监视器中记录日志消息，
// 且使连接到 `ledPin` 的 LED 闪烁三次。

// 请注意，在 update() 方法中不需要检查更新的是哪个特征，因为唯一的可能性是 Identify 特征。

// 此外，不需要使用 getNewVal() 检查数值。“家庭”App 始终发送值 1，因为它只是试图触发识别例程（值本身没有意义）。

struct DEV_INFO : Service::AccessoryInformation {

  int ledPin;
  
  DEV_INFO(const char *name, int ledPin) : Service::AccessoryInformation(){

    new Characteristic::Identify();
    new Characteristic::Name(name);

    this->ledPin=ledPin;
    pinMode(ledPin,OUTPUT);    
  }

  boolean update() override {

    LOG0("Running Identification for LED %d\n",ledPin);
    for(int i=0;i<3;i++){
      digitalWrite(ledPin,HIGH);
      delay(500);
      digitalWrite(ledPin,LOW);
      delay(500);
    }
    return(true);
  }
};

//////////////////////////////////////

void setup() {

  Serial.begin(115200);

  homeSpan.setLogLevel(1);
  homeSpan.begin(Category::Lighting,"HomeSpan LEDs");

  new SpanAccessory();                          // 网桥配件
    new Service::AccessoryInformation();  
      new Characteristic::Identify();
      new Characteristic::Name("LED Bridge");

// 对于每个可操作配件，使用以下内容替换上述构造：

  new SpanAccessory();                          // 第一个 LED 配件
    new DEV_INFO("LED 1",16);                   // 为实现识别，将使 DEV_LED 中正在控制的同一个 LED 闪烁
    new DEV_LED(16);                            // 这里实例化常用的 DEV_LED 结构，以在正常运行时控制 LED

  new SpanAccessory();                          // 第二个 LED 配件
    new DEV_INFO("LED 2",17);           
    new DEV_LED(17);    
}

//////////////////////////////////////

void loop(){ 
  homeSpan.poll();
}

//////////////////////////////////////

// 注意：设备配对后，无法再从“家庭”App 触发 Identify 特征。
// Apple 认为此时不再需要识别例程，因为始终可以通过直接操作设备来识别它。
// 但 Eve for HomeKit App 会在每个配件的界面中提供一个“ID”按钮，可在设备配对后的任意时间触发该配件的识别例程。
