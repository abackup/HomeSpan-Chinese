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
// 示例 3：带可调光吊灯的                                 //
//            变速吊扇                                    //
//                                                        //
////////////////////////////////////////////////////////////


#include "HomeSpan.h"

void setup() {

  // 示例 3 在示例 2 的配件基础上进行扩展，向风扇添加用于设置转速和转向的特征，
  // 同时向灯具添加用于设置亮度及亮度范围的特征
 
  Serial.begin(115200); 

  homeSpan.begin(Category::Fans,"HomeSpan Ceiling Fan");  

  new SpanAccessory();                            
  
    new Service::AccessoryInformation();                
      new Characteristic::Identify();
      new Characteristic::Name("Variable-Speed Fan");
                      
    new Service::LightBulb();                                 // 此处创建主灯
      new Characteristic::On(true);                             // 新增：提供参数以设置初始值。本例表示 LightBulb 将在启动时开启
      new Characteristic::Brightness(50);                       // 新增：添加 Brightness() 特征使灯具可调光，并将初始值设为 50%（见下方注 1）
      new Characteristic::ConfiguredName("Main Light");

    // Brightness() 特征的 HAP 默认范围为 0-100%，步长 1%。不过，可以使用 `setRange()` 方法修改此范围：
    //
    // setRange(min, max, step)，其中
    //
    // * min = 允许的最小值
    // * max = 允许的最大值
    // * step = 步长（可省略，此时保留 HAP 默认值）

    // `setRange()` 方法可以在支持覆盖范围的任意数值型特征上调用。应用该方法最简单的方式是在实例化新特征后立即链式调用。
    // 对于夜灯，我们将添加 Brightness() 特征，但通过调用 `setRange(0,100,50)` 修改其默认范围。这样应可为夜灯创建两个离散亮度等级：50% 亮度和 100% 亮度

    new Service::LightBulb();                                 // 此处创建主灯
      new Characteristic::On();                                 // 保留默认初始值（关闭）
      new Characteristic::ConfiguredName("Night Light");       
      (new Characteristic::Brightness())->setRange(0,100,50);   // 新增：修改默认范围（以这种方式链式调用方法时，不要忘记用括号括起 "new" 命令）
    
    new Service::Fan();                                       // 最后创建风扇
      new Characteristic::Active();             
      new Characteristic::RotationDirection();                        // 新增：该特征允许控制风扇的转动方向
      (new Characteristic::RotationSpeed(50))->setRange(0,100,25);    // 新增：该特征允许控制风扇的转速，初始值为 50%，范围为 0-100，步长为 25%
      new Characteristic::ConfiguredName("Big Fan");

  // 提示：如上所示，服务内的特征顺序无关紧要。

  // 注 1：将 Brightness 特征初始值设置为 50%，本身并不会让 HomeKit 在启动时将灯具打开至 50% 亮度。
  // 实际由 On 特征初始值决定，本例中恰好设置为 true。如果设置为 false 或不指定（默认为 false），则 LightBulb 启动时处于关闭状态。
  // 但首次开启时，其亮度会立即变为 50%。同样的逻辑也适用于 Fan 的 Active 和 RotationSpeed 特征。

  // 注 2：支持范围取值的特征的默认范围在 HAP 第 9 节定义。Brightness 默认范围为 min=0%、max=100%、step=1%。
  // 使用 setRange() 将最小 Brightness 从 0% 改为 20%（或任意非零值），可改善 HomeKit 的使用体验。
  // 这是因为 LightBulb 的电源由 On 特征控制，将 Brightness 降低到 0% 有时会导致 HomeKit 打开 LightBulb，但 Brightness=0%，不够直观。
  // 例如让 Siri 将亮度降低至最低，再打开 LightBulb 时便可能出现此情况。将最小值设置为 20%，可以确保 LightBulb 开启时始终具有一定亮度。

} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束
