/*********************************************************************************
 *  MIT License
 *  
 *  Copyright (c) 2021-2026 Gregg E. Berman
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
// 示例 15：在 NVS 中保存特征状态                         //
//             * 保存两只可调光 LED 的状态                //
//                                                        //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 
#include "DEV_LED.h"     

void setup() {

  // 此前许多示例展示了首次实例化特征时的初始化方式。可以包含一个参数：
  //
  //    new Characteristic::Brightness(25);
  //
  // 此时 HomeSpan 上电时，Brightness 特征的值被设为 25；也可以省略参数：
  //
  //    new Characteristic::Brightness();
  //
  // 此时 HomeSpan 将应用默认值。

  // 这些方法本身都可以正常运行，但如果 HomeSpan 设备断电，再次启动时将依据上述参数初始化，
  // 而不是记住你通过“家庭”App 或程序中的其他方式更改后各特征的状态。

  // 在示例 15 中，我们将演示如何让 HomeSpan 自动将一个或多个特征的值保存到设备的
  // 非易失性存储（NVS）中，以便断电重新上电后还原到最新状态。为此，使用两个参数调用
  // 特征的构造函数，如下所示：
  //
  //    new Characteristic::Brightness(25, true);
  //
  // 这指示 HomeSpan 在设备首次上电时将 Brightness 设置为 25，但将此特征的任何更改保存到 NVS，
  // 并在每次重新上电时还原最后保存的值！
  
  // 请注意，对于构造函数第二个参数设置为 "true" 的任何特征，HomeSpan 都会自动执行保存和还原，
  // 但 HomeSpan 无法自行完成物理设备所需的初始化。换句话说，如果在“家庭”App 中将 Brightness 更改为 55，
  // 随后设备断电，HomeSpan 会在启动时将 Brightness 特征的值还原为 55，但你还需添加代码，
  // 在值还原后设置实际 LED 的亮度。
  
  // 为演示其实际工作方式，我们将配置 HomeSpan 控制两个可调光 LED，每个都有自己的开关按钮。照例，所有代码都在 DEV_LED.h 中实现，
  // 注释中突出说明了所有新功能。详细信息见 DEV_LED.h。
  
  Serial.begin(115200);

  homeSpan.begin(Category::Lighting,"HomeSpan LEDs");

  SPAN_ACCESSORY("LED Bridge");

  SPAN_ACCESSORY("LED 1");
    new DEV_DimmableLED(17,19);                  // 第一个参数指定 LED 引脚；第二个参数指定按钮引脚
 
  SPAN_ACCESSORY("LED 2");
    new DEV_DimmableLED(16,18);                  // 第一个参数指定 LED 引脚；第二个参数指定按钮引脚

} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束

//////////////////////////////////////

// 操作说明
//
// 特征的值保存在 NVS 中时，基于一个唯一键进行存储，该键结合特征的 UUID、AID 和 IID。
// 如果你正在开发配置，添加或删除新的 SpanAccessory 或 SpanService 可能会改变其他特征的 AID 和 IID，
// 而这些特征的值已经存储在 NVS 中。若新的 UUID/AID/IID 组合尚未使用，则先前存储的值不会在下次启动时还原，
// 而是使用构造函数第一个参数指定的值，并将其作为初始值存储到 NVS。
//
// 但是，如果新的 UUID/AID/IID 恰好与先前用于另一个特征的组合相匹配，则更新后的特征值
// 将还原为 NVS 中该键对应的值，而该值很可能不正确。因此……
//
// *** 要清除 NVS 中存储的所有值，请在 HomeSpan CLI 中输入 “V”。这可确保 NVS 中没有来自之前迭代的多余键值对，
// 这些键值对源于旧版配置。
//
