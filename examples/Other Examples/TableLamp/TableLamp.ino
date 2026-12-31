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

#include "HomeSpan.h"         // 包含 HomeSpan 库

struct TableLamp : Service::LightBulb {

  int lampPin;                               // 保存所连接假设继电器的引脚编号，该继电器用于打开/关闭台灯
  SpanCharacteristic *lampPower;             // 保存对通用 SpanCharacteristic 的引用，稍后在构造函数中将其实例化为 On() 特征
  
  TableLamp(int lampPin) : Service::LightBulb() {       // TableLamp 的 constructor() 构造函数，定义了一个参数。注意同时调用 LightBulb 服务的构造函数。

    lampPower=new Characteristic::On();      // 实例化 On() 特征并保存为 lampPower
    this->lampPin=lampPin;                   // 保存假设继电器的引脚编号
    pinMode(lampPin,OUTPUT);                 // 使用标准 Arduino pinMode 函数将引脚配置为输出
    
  } // constructor() 结束
  
  boolean update() override {                          // update() 方法

    digitalWrite(lampPin,lampPower->getNewVal());      // 使用标准 Arduino digitalWrite 函数，根据 HomeKit 请求的数值将 ledPin 设为高电平或低电平
   
    return(true);                            // 返回 true，以通知 HomeKit（及“家庭”App 客户端）更新成功
  
  } // update() 结束
  
};

/////////////////////

void setup() {     
 
  Serial.begin(115200);       // 启动串口接口
  
  homeSpan.begin();           // 初始化 HomeSpan

  new SpanAccessory();        // 台灯配件
  
    new Service::AccessoryInformation();            // HAP 要求每个配件均实现 AccessoryInformation() 服务
      new Characteristic::Identify();                 // HAP 要求 AccessoryInformation() 服务包含 Identify 特征
      new Characteristic::Name("My Lamp");            // 用于为“家庭”App 中配件卡片提供名称的可选特征
        
    new TableLamp(17);                              // 实例化上方定义的 TableLamp 服务，lampPin 设为 17
  
} // setup() 结束

void loop(){

 homeSpan.poll(); 

} // loop() 结束
