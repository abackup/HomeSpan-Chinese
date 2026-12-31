/*********************************************************************************
 *  MIT License
 *  
 *  Copyright (c) 2024-2026 Gregg E. Berman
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
 
// HomeSpan 可寻址 RGBCW LED 示例。演示使用两个独立配件控制同一条 NeoPixel LED 灯带。
// 第一个配件控制 RGB LED，第二个控制暖白和冷白 LED，两组 LED 可以同时点亮。
//
// 注意使用 Pixel::CCT() 方法将色温转换为白光 LED 的数值。
//
// 还请注意 HomeKit 使用 Mirek 而不是开尔文标度表示色温。二者互相转换时，用 100 万除以相应数值：
// Mirek=1.0e6/Kelvin，Kelvin=1.0e6/Mirek。
//

#ifndef HS_FEATHER_PINS
  #define NEOPIXEL_PIN    23        // 更改此引脚，使其与你的开发板匹配
#else
  #define NEOPIXEL_PIN    F23       // FEATHER 引脚映射——仅供 HomeSpan 开发者使用
#endif
 
#define NPIXELS         100       // 灯带中可控制的像素数量（可能少于实际 LED 数量）
#define WARM_LED_TEMP   3000      // 暖白 LED 的色温（开尔文）
#define COOL_LED_TEMP   6500      // 冷白 LED 的色温（开尔文）
 
#include "HomeSpan.h"

Pixel pixel(NEOPIXEL_PIN,"GRBWC");     // 创建一个支持 RGB LED 以及暖白、冷白 LED 的 Pixel 灯带全局实例
Pixel::Color colorRGB;                 // 创建用于存储 RGB 颜色的 Pixel 颜色全局实例
Pixel::Color colorWC;                  // 创建用于存储 WC 颜色的 Pixel 颜色全局实例

///////////////////////////////

struct NeoPixel_RGB : Service::LightBulb {      // 定义 RGB 灯泡，用于控制 NeoPixel 灯带上的 RGB LED
 
  Characteristic::On power{0,true};
  Characteristic::Hue H{0,true};
  Characteristic::Saturation S{0,true};
  Characteristic::Brightness V{100,true};
  
  NeoPixel_RGB() : Service::LightBulb(){
    
    V.setRange(5,100,1);
    update();                                 // 手动调用 update()，用恢复的初始值设置像素
  }

  boolean update() override {

    colorRGB=pixel.HSV(H.getNewVal(), S.getNewVal(), V.getNewVal()*power.getNewVal());
    pixel.set(colorRGB+colorWC,NPIXELS);          
    return(true);  
  }
};

///////////////////////////////

struct NeoPixel_WC : Service::LightBulb {      // 定义 WC 灯泡，用于控制 NeoPixel 灯带上的暖白和冷白 LED
 
  Characteristic::On power{0,true};
  Characteristic::Brightness V{100,true};
  Characteristic::ColorTemperature T{(uint32_t)1.0e6/((COOL_LED_TEMP+WARM_LED_TEMP)/2),true};     // 将初始值设为暖白与冷白色温的平均值
  
  NeoPixel_WC() : Service::LightBulb(){

    V.setRange(5,100,1);
    T.setRange(1.0e6/COOL_LED_TEMP,1.0e6/WARM_LED_TEMP);      // 设置控制范围，使其与暖白及冷白 LED 的范围匹配
    
    update();                                 // 手动调用 update()，用恢复的初始值设置像素
  }

  boolean update() override {

    colorWC=pixel.CCT(1.0e6/T.getNewVal(), V.getNewVal()*power.getNewVal());   // 将 HomeKit 色温（Mirek）转换为开尔文
    pixel.set(colorRGB+colorWC,NPIXELS);          
    return(true);  
  }
};

///////////////////////////////

void setup() {
  
  Serial.begin(115200);

  pixel.setTemperatures(WARM_LED_TEMP,COOL_LED_TEMP);        // 设置暖白和冷白 LED 的色温
 
  homeSpan.begin(Category::Lighting,"RGBWC Light");

  SPAN_ACCESSORY("RGBWC Bridge");

  SPAN_ACCESSORY("Neo RGB");
    new NeoPixel_RGB();

  SPAN_ACCESSORY("Neo WC");
    new NeoPixel_WC();
}

///////////////////////////////

void loop() {
  homeSpan.poll();
}

///////////////////////////////
