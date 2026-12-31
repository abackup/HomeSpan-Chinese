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

// 有时需要在创建特征的服务结构之外访问特征，以便在程序的其他部分读取和/或修改特征，例如在 Arduino 主 loop() 内部。

// 下面的程序与教程示例 2 基本相同，其中创建了带主灯和夜灯的吊扇。不过，这次我们将创建指向 On() 特征的全局指针，
// 以便可以在主 loop() 中引用它们，执行一些特别的操作。

#include "HomeSpan.h" 

// 首先创建两个指向 On() 特征的指针。这些指针在任何类或函数之外创建，因此具有全局作用域，可以从本程序的任何其他位置访问。

// 请注意，这些只是指向对象的指针，对象本身尚未创建。

Characteristic::On *mainLight;     // 指向主灯所用 On() 特征的指针
Characteristic::On *nightLight;    // 指向夜灯所用 On() 特征的指针

//////////////////////////////////////

void setup() {

  Serial.begin(115200);

  homeSpan.begin(Category::Fans,"HomeSpan Ceiling Fan");

  new SpanAccessory();
  
    new Service::AccessoryInformation();
      new Characteristic::Identify();
      new Characteristic::Name("My Ceiling Fan");

    new Service::LightBulb();                     
      mainLight = new Characteristic::On();               // 新增！保存指向主灯 On() 特征的指针，以便下文在主 loop() 中重复使用
      new Characteristic::ConfiguredName("Main Light");

    new Service::LightBulb();                    
      nightLight = new Characteristic::On();              // 新增！保存指向夜灯 On() 特征的指针，以便下文在主 loop() 中重复使用
      new Characteristic::ConfiguredName("Night Light");

    new Service::Fan();
      new Characteristic::Active();
      new Characteristic::ConfiguredName("Big Fan");

}

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();

// 由于指针 mainLight 和 nightLight 在全局作用域中创建，即使 setup() 完成后，它们仍然存在。
// 这意味着可使用它们直接访问特征。

// 下文检查两盏灯是否都打开；若是，则关闭先打开的那盏灯。
// 整体效果是：打开主灯时 HomeSpan 自动关闭夜灯，反之亦然。

// 请注意，可以如同在已定义服务的 update() 或 loop() 方法中一样使用全部相同的方法，例如 getVal() 和 setVal()。
// 注意：务必使用 getVal() 而不是 getNewVal()，后者仅在服务的 update() 方法内正式定义。

  if(mainLight->getVal() && nightLight->getVal()){            // 如果两盏灯都打开，就关闭其中一盏
  
    if(mainLight->timeVal()<nightLight->timeVal()){           // 如果主灯最近打开，则关闭夜灯
      LOG0("Automatically turning off Night Light\n");
      nightLight->setVal(0);
    }
    else {                                                    // 否则关闭主灯
      LOG0("Automatically turning off Main Light\n");
      mainLight->setVal(0);
    }
  }
  
}

//////////////////////////////////////
