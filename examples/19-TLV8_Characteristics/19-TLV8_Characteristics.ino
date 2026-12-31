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

////////////////////////////////////////////////////////////////
//                                                            //
//      HomeSpan：面向 ESP32 的 HomeKit 实现                  //
//      ------------------------------------------------      //
//                                                            //
// 示例 19：展示 TLV8 库的用法                                //
//             通过实现 DisplayOrder（一项可选的              //
//             电视服务 TLV8 特征），用于                     //
//             设置电视输入源在“家庭”App 中                   //
//             显示以供选择的顺序                             //
//                                                            //
////////////////////////////////////////////////////////////////

#include "HomeSpan.h"

// 注意：有关如何实现电视服务的完整详情，请参阅 "Other Examples -> Television" 示例程序。
// 本程序的重点仅是展示如何使用 TLV8 库创建与 DisplayOrder 特征配合使用的 TLV8 数据。

// 首先定义简单的电视输入源服务

struct TVInput : Service::InputSource {

  SpanCharacteristic *inputID;
  SpanCharacteristic *inputName;
  
  TVInput(uint32_t id, const char *name) : Service::InputSource() {

     inputID = new Characteristic::Identifier(id);
     inputName = new Characteristic::ConfiguredName(name);
     new Characteristic::IsConfigured(Characteristic::IsConfigured::CONFIGURED);
     new Characteristic::CurrentVisibilityState(Characteristic::CurrentVisibilityState::VISIBLE);
  }
};

// 接下来定义简单的电视服务

struct HomeSpanTV : Service::Television {

  SpanCharacteristic *active = new Characteristic::Active(0);
  SpanCharacteristic *activeID = new Characteristic::ActiveIdentifier(10);
  
  SpanCharacteristic *displayOrder;       // 创建指向新 TLV8 DisplayOrder 特征的指针，待下文构建 TLV8 记录后将其实例化

  HomeSpanTV() : Service::Television() {

    // 在实例化 displayOrder 之前，需要构建一个 TLV8 对象，其中包含 DisplayOrder 特征所需的信息。
    // DisplayOrder 特征的 TLV8 规范（Apple 未公开文档！）如下：

    // TAG     NAME             FORMAT     说明
    // ----    -------------    ------     --------------------------------------------
    // 0x01    inputSourceID    uint32     首先显示的输入源 ID
    // 0x00    separator        none       用于分隔 inputSourceID 的空元素
    // 0x01    inputSourceID    uint32     第二个显示的输入源 ID
    // 0x00    separator        none       用于分隔 inputSourceID 的空元素
    // 0x01    inputSourceID    uint32     第三个显示的输入源 ID
    // 0x00    separator        none       用于分隔 inputSourceID 的空元素
    // 等等……

    // 首先实例化一个新的 TLV8 对象
           
    TLV8 orderTLV;              // 创建一个空的 TLV8 对象

    // 接下来，依据上述规范填入 TAG 和 VALUE。最简单（但未必最优雅）的做法是逐个添加 TAG/VALUE，如下所示：

    orderTLV.add(1,10);        // TAG=1，VALUE=第一个显示的输入源 ID
    orderTLV.add(0);           // TAG=0（无值）
    orderTLV.add(1,20);        // TAG=1，VALUE=第二个显示的输入源 ID
    orderTLV.add(0);           // TAG=0（无值）
    orderTLV.add(1,50);        // TAG=1，VALUE=第三个显示的输入源 ID
    orderTLV.add(0);           // TAG=0（无值）
    orderTLV.add(1,30);        // TAG=1，VALUE=第四个显示的输入源 ID
    orderTLV.add(0);           // TAG=0（无值）
    orderTLV.add(1,40);        // TAG=1，VALUE=第五个显示的输入源 ID

    // 根据上述结构，预期“家庭”App 按输入源 ID 依次显示：10、20、50、30、40。
    // 这些 ID 必须与你在本程序末尾 setup() 中创建输入源时为其选择的 ID 相匹配。

    // 现在可以使用上面创建的 TLV8 对象作为初始值，实例化 displayOrder

    displayOrder = new Characteristic::DisplayOrder(orderTLV);           // 将 DisplayOrder 的“值”设置为刚刚创建的 orderTLV 对象

    // 大功告成：你已创建第一个 TLV8 特征！
  }

  // 下面定义常用的 update() 方法。这部分代码没有任何“TLV 专用”的内容
  
  boolean update() override {

    if(active->updated()){
      LOG0("Set TV Power to: %s\n",active->getNewVal()?"ON":"OFF");
    }

    if(activeID->updated()){
      LOG0("Set Input Source to ID=%d\n",activeID->getNewVal());        
    }      

  return(true);
  }
};

///////////////////////////////

void setup() {
  
  Serial.begin(115200);

  homeSpan.setLogLevel(2);
 
  homeSpan.begin(Category::Television,"HomeSpan Television");

  SPAN_ACCESSORY("HomeSpan TV");                   // 电视配件

    (new HomeSpanTV())                             // 定义电视服务并关联输入源！
      ->addLink(new TVInput(10,"Xfinity"))
      ->addLink(new TVInput(20,"BlueRay Disc"))
      ->addLink(new TVInput(30,"Amazon Prime"))
      ->addLink(new TVInput(40,"Netflix"))
      ->addLink(new TVInput(50,"Hulu"))
      ;
      
}

//////////////////////////////////////

void loop(){ 
  homeSpan.poll();
}

//////////////////////////////////////
