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
// 示例 9：服务循环（及事件通知）                         //
//            * 实现温度传感器                            //
//            * 实现空气质量传感器                        //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 
#include "DEV_Sensors.h" 

void setup() {

  // 到目前为止，我们已经看到 HomeSpan 允许创建派生服务，为其定义自己的构造函数和 update() 方法。对许多应用来说，这已经足够。
  // 不过，许多其他应用可能需要在没有 HomeKit 提示或请求的情况下主动执行操作或进行后台处理。

  // 为了执行后台处理和操作，每个服务均实现了 loop() 方法。默认 loop() 不执行任何操作，这已满足之前所有示例的需求。
  // 但若需要持续执行后台操作，只需为派生服务实现 loop() 方法。在 HomeSpan 每轮轮询结束时，会调用各自定义了 loop() 的服务的方法。
  // 因此，loop() 方法类似 Arduino IDE 自身的主 loop() 方法，不同之处在于它可以为每项服务单独定制。

  // 在本示例 12 中，我们研究如何使用 loop() 方法实现两种新配件：温度传感器和空气质量传感器。
  // 当然，本示例不会将这些实际设备连接到 ESP32，而是模拟“读取”其属性。这是实现 loop() 方法的主要目的之一：
  // 允许读取传感器，或执行某种服务专属的重复操作。

  // 在 loop() 方法中读取（或模拟读取）传感器数值后，需要通过某种方式将其传回 HomeKit，让 HomeKit 控制器反映新的数值。
  // 这可能只为提供信息（例如温度传感器），也可以由 HomeKit 本身用于触发其他设备（例如实现门窗传感器时）。

  // 幸运的是，HomeSpan 让向 HomeKit 传回特征值变得很简单。之前的示例中，我们看到 getVal() 和 getNewVal() 用于读取当前特征值以及 HomeKit 请求更新后的特征值。
  // 要执行反向操作，只需使用名为 setVal() 的方法。使用此函数设置特征值会产生两个效果。首先，HomeSpan 会向 HomeKit 发送事件通知消息，告知特征的新值。
  // 由于消息会产生网络流量，HomeSpan 会记录所有服务中的 setVal() 变更，并在每轮轮询结束时创建一条事件通知消息，汇报所有变更。

  // 通过 setVal() 更改特征值时，HomeSpan 执行的第二项操作是重置该特征的内部计时器，该计时器记录自上次修改以来经过的时间，
  // 无论修改来自先前的 setVal() 指令，还是 HomeKit 通过调用 update() 发起。可使用 timeVal() 方法查询自上次修改以来的时间，该方法以毫秒为单位返回经过的时间。
  // 在 loop() 中调用此函数，即可确定何时再次读取传感器或执行其他操作。

  // 注意：不建议使用 setVal() 连续更改特征值，因为 HomeSpan 将向所有已注册的 HomeKit 控制器发送事件通知，会产生大量网络流量。
  // 可以根据需要任意频繁地执行内部计算、在不同引脚上生成信号和完成其他内部操作，但请将 setVal() 的使用限制在合理频率，例如温度传感器每分钟一次。
  // 除非特征值发生变化，否则不要使用 setVal()；但对于有时效要求的情况，如门被打开或烟雾报警器触发，则应立即使用它通知 HomeKit。

  // 与往常一样，本示例的全部逻辑都封装在新的独立派生服务中。下方实例化的 DEV_TempSensor() 和 DEV_AirQualitySensor() 服务的详细注释定义位于 DEV_Sensors.h 文件中。
  // 如前所述，本示例仅用于教学，不会实际将温度传感器或空气质量传感器连接到 ESP32 设备。因此，我们没有为服务定义指定引脚编号或实际传感器所需其他信息的参数。
  // 为了演示真实设备的工作方式，使用 setVal() 修改特征值，采用循环数值序列或随机值模拟周期性变化。详见 DEV_Sensors.h。

  // 理解这些示例后，应能针对任何需要设备向 HomeKit 控制器定期发送更新消息的 HomeKit 服务与特征组合，实现自己的 loop() 方法并配合使用 setVal() 和 timeVal()，
  // 从烟雾报警器到门窗传感器均可采用此方式。
  
  Serial.begin(115200);

  homeSpan.setLogLevel(1);
  
  homeSpan.begin(Category::Sensors,"HomeSpan Sensors");

  SPAN_ACCESSORY("Sensor Bridge");                  // 网桥配件

  SPAN_ACCESSORY("Room Temp");                      // 温度传感器配件
    new DEV_TempSensor();                             // 创建温度传感器（定义见 DEV_Sensors.h）

  SPAN_ACCESSORY("Room Air");                       // 空气质量传感器配件
    new DEV_AirQualitySensor();                       // 创建空气质量传感器（定义见 DEV_Sensors.h）

} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束

//////////////////////////////////////
