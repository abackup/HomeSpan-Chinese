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

// HomeSpan LED 渐变示例。演示以下功能的用法：
//
// LedPin::fade() 和 LedPin::fadeStatus() 方法
//
// 在此程序中，使用“家庭”App 和 SpanButton 控制单个可调光 LED。
// 可以从“家庭”App 控制 LED 亮度，但 SpanButton 仅在 LED 关闭时使其完全点亮，或在 LED 已开启时使其完全熄灭。
//
// 此程序不直接将 LED 设置为特定亮度，而使用 ESP32 的硬件渐变功能将 LED 从一个亮度平滑过渡至另一个亮度。
// 将每次渐变的时间设置为 2000 ms，并根据当前亮度与所需亮度之间的差值按比例调整。
// 这意味着 LED 从 0-100 的完整渐变需整整 2 秒，但从半亮度渐变至关闭仅需 1 秒。

#include "HomeSpan.h" 

////////////////////////////////////

struct FadingLED : Service::LightBulb {
  
  LedPin *ledPin;                                   // 对 LedPin 的引用
  SpanCharacteristic *power;                        // 对 On 特征的引用
  SpanCharacteristic *level;                        // 对 Brightness 特征的引用
  
  FadingLED(int _ledPin, int _buttonPin) : Service::LightBulb(){

    power=new Characteristic::On();     
    level=new Characteristic::Brightness(0);
    ledPin=new LedPin(_ledPin);    
    new SpanButton(_buttonPin);
    
  }

  boolean update() override {
    
    ledPin->fade(power->getNewVal()*level->getNewVal(),2000,LedPin::PROPORTIONAL);      // 使用 fade() 设置新亮度；时间=2 秒，按比例缩放
    while(ledPin->fadeStatus()==LedPin::FADING);                                        // 等待渐变完成

    return(true);
  
  }

  void button(int pin, int pressType) override {

    // 下文根据电源是否开启使 LED 完全点亮或熄灭。
    // 与上面不同，此处不会等待渐变完成，而会立即返回。
    
    if(ledPin->fade(100-(power->getVal())*100,2000,LedPin::PROPORTIONAL)!=0)            // 使用 fade 使 LED 完全点亮或熄灭；检查返回状态，判断调用是否成功
      LOG0("Button Press Ignored\n");
  }

  void loop() override {

    // 下文将在按钮按下触发的渐变完成后设置电源状态和亮度
    
    if(ledPin->fadeStatus()==LedPin::COMPLETED){
      power->setVal(1-power->getVal());
      level->setVal(power->getVal()?100:0);
    }
  }

};
      
//////////////////////////////////

void setup() {
  
  Serial.begin(115200);

  homeSpan.begin(Category::Lighting,"HomeSpan LED");

  SPAN_ACCESSORY("Fading LED");    
    new FadingLED(26,4);             // 第一个参数为 LED 引脚，第二个参数为按钮引脚
 
}

//////////////////////////////////////

void loop(){
    
  homeSpan.poll(); 
}
