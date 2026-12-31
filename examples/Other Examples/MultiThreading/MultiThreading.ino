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
 
// 本程序是示例 1（简单灯泡配件）的变体，演示多线程功能：
// 从主 HomeSpan 轮询进程之外的线程定期反转灯泡的开关状态。
// 仍可以像往常一样通过“家庭”App 打开或关闭灯泡配件，但每隔 10 秒灯泡将自动反转状态（若为 OFF 则变为 ON，反之亦然）。

// 注意，本示例没有实现实际 LED，仅通过“家庭”App 展示其工作逻辑。

// 此程序可用于单核及双核设备。

#include "HomeSpan.h"

Characteristic::On *power;                  // 新增！创建指向 On() 特征的全局指针（在下方使用）

//////////////////////////////////////

void setup() {
 
  Serial.begin(115200);

  homeSpan.begin(Category::Lighting,"HomeSpan LightBulb");

  new SpanAccessory();
    new Service::AccessoryInformation();
      new Characteristic::Identify();
      new Characteristic::Name("My Light");
            
    new Service::LightBulb();
      power = new Characteristic::On();     // 新增！将指向 On() 特征的指针保存在全局变量 power 中

  homeSpan.autoPoll();                      // 新增！启动自动轮询。HomeSpan 将在独立线程中运行轮询进程
}

//////////////////////////////////////

void loop(){

  // 注意：本 loop() 中不调用 homeSpan.poll()，因为上方已通过 homeSpan.autoPoll() 在独立线程中启动轮询。

  delay(10000);         // 休眠 10 秒；注意，这不会影响 HomeSpan，因为轮询进程位于另一个线程

  Serial.printf("*** Flipping power of Light!\n");

  homeSpanPAUSE;                        // 暂时暂停 HomeSpan 轮询进程
  power->setVal(1-power->getVal());     // 使用上方保存的指针反转 On() 特征值
  
} // 注意：执行到 loop() 代码块末尾后，HomeSpan 轮询将自动恢复（无需调用 homeSpanRESUME）
  
