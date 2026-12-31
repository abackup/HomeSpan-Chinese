/*********************************************************************************
 *  MIT License
 *  
 *  Copyright (c) 2022-2026 Gregg E. Berman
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
 
#include "HomeSpan.h" 

// Apple 的 HomeKit 不提供任何用于测量大气压力的原生服务或特征。
// 不过，Eve for HomeKit 支持压力测量。

// 这个简短的程序演示如何使用 HomeSpan 的自定义服务和自定义特征功能创建可被 Eve for HomeKit App 识别的压力传感器配件。
// 请注意，Apple 的“家庭”App 会将其显示为 "Not Supported" 配件卡片，表示无法在“家庭”App 中使用。
// 这不会导致“家庭”App 出现任何问题或错误。

// 步骤 1：

// 使用 CUSTOM_SERV 宏创建名为 AtmosphericPressureSensor 的新服务，UUID=E863F00A-079E-48FF-8F27-9C2605A29F52。
// 此新服务将添加到 HomeSpan 的 Service 命名空间，并可以通过完全限定的名称 Service::AtmosphericPressureSensor 访问。
// 指定的 UUID 无法被 Apple 的“家庭”App 识别，但可以被 Eve for HomeKit App 识别。
// 请注意，两个参数均不得以引号括起来！

  CUSTOM_SERV(AtmosphericPressureSensor, E863F00A-079E-48FF-8F27-9C2605A29F52);

// 步骤 2：

// 使用 CUSTOM_CHAR 宏创建名为 AtmosphericPressure 的新特征，UUID=E863F10F-079E-48FF-8F27-9C2605A29F52。
// 此新特征将添加到 HomeSpan 的 Characteristic 命名空间，并可通过完全限定的名称 Characteristic::AtmosphericPressure 访问。
// 指定的 UUID 无法被 Apple 的“家庭”App 识别，但可以被 Eve for HomeKit App 识别。请注意，任何参数都不得使用引号括起来！
//
// 参数的含义如下：
//
// PR+EV:    设置“读取”和“通知”权限
// FLOAT:    将格式设置为浮点十进制数
// 1013:     将默认初始值设为 1013，即 1 atm 对应的毫巴数
// 700:      将允许值范围的默认下限设为 700 毫巴
// 1200:     将允许值范围的默认上限设为 1200 毫巴
// false:    将“静态范围”标志设为 false，表示用户可根据需要使用 setRange() 覆盖默认范围

  CUSTOM_CHAR(AtmosphericPressure, E863F10F-079E-48FF-8F27-9C2605A29F52, PR+EV, FLOAT, 1013, 700, 1200, false);

// 现在已创建 AtmosphericPressureSensor 和 AtmosphericPressure，可以像使用其他任何 HomeSpan 原生服务和特征一样使用它们。

//////////////////////////////////////

struct PressureSensor : Service::AtmosphericPressureSensor {         // 独立气压传感器

  Characteristic::AtmosphericPressure pressure;                      // Eve 气压特征，范围为 700-1200 hPa（毫巴），其中 1 atm=1013 hPa
  
  PressureSensor() : Service::AtmosphericPressureSensor{} {
        
    LOG0("Configuring Air Pressure Sensor\n");                       // 初始化消息

  } // 构造函数结束

  void loop(){

    if(pressure.timeVal()>5000)                        // 这里每隔 5 秒生成随机压力读数，以模拟真实传感器
      pressure.setVal((double)random(900,1100));
       
  } // loop 结束

}; // PressureSensor 结束

//////////////////////////////////////

void setup() {
 
  Serial.begin(115200);

  homeSpan.begin(Category::Sensors,"Eve Air Pressure");

  SPAN_ACCESSORY("Pressure Sensor");  
    new PressureSensor();      

}

//////////////////////////////////////

void loop(){ 

  homeSpan.poll();  
}
