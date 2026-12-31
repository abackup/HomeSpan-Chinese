/*********************************************************************************
 *  MIT License
 *  
 *  Copyright (c) 2026 Gregg E. Berman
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
 
// HomeSpan 可寻址 RGB LED 示例。演示以下内容：
//
// * HomeSpan Pixel 类，通过 NeoPixel 协议控制单线可寻址 RGB、RGBW 和 RGBWC LED，例如 WS2812 和 SK6812
// * HomeSpan Dot 类，通过 DotStar 协议控制双线可寻址 RGB LED，例如 APA102 和 SK9822
// * HomeSpan WS2801_LED 类，通过 WS2801 协议控制双线可寻址 RGB LED
//

#ifndef HS_FEATHER_PINS

  #define NEOPIXEL_RGB_PIN       26         // 更改这些引脚，使其与你的开发板匹配
  #define NEOPIXEL_RGBW_PIN      32
  #define DOTSTAR_DATA_PIN       33
  #define DOTSTAR_CLOCK_PIN      27
  #define WS2801_DATA_PIN        14
  #define WS2801_CLOCK_PIN       22
  
#else

  #define NEOPIXEL_RGB_PIN       F26        // FEATHER 引脚映射——仅供 HomeSpan 开发者使用
  #define NEOPIXEL_RGBW_PIN      F32
  #define DOTSTAR_DATA_PIN       F33
  #define DOTSTAR_CLOCK_PIN      F27
  #define WS2801_DATA_PIN        F14
  #define WS2801_CLOCK_PIN       F22
  
#endif

#include "HomeSpan.h"

///////////////////////////////

struct NeoPixel_RGB : Service::LightBulb {      // 可寻址单线 RGB NeoPixel LED 灯带
 
  Characteristic::On power{0,true};
  Characteristic::Hue H{0,true};
  Characteristic::Saturation S{0,true};
  Characteristic::Brightness V{100,true};
  Pixel *pixel;
  int nPixels;
  
  NeoPixel_RGB(uint8_t pin, int nPixels) : Service::LightBulb(){

    V.setRange(5,100,1);                      // 设置亮度范围为 5% 至 100%，步进值为 1%
    pixel=new Pixel(pin);                     // 在指定引脚上创建 Pixel RGB LED
    this->nPixels=nPixels;                    // 保存此 LED 灯带的像素数量
    update();                                 // 手动调用 update()，用恢复的初始值设置像素
  }

  boolean update() override {

    int p=power.getNewVal();
    
    float h=H.getNewVal<float>();       // 范围 = [0,360]
    float s=S.getNewVal<float>();       // 范围 = [0,100]
    float v=V.getNewVal<float>();       // 范围 = [0,100]

    Pixel::Color color;

    pixel->set(color.HSV(h*p, s*p, v*p),nPixels);       // 将所有 nPixels 设置为相同的 HSV 颜色
          
    return(true);  
  }
};

///////////////////////////////

struct NeoPixel_RGBW : Service::LightBulb {      // 可寻址单线 RGBW NeoPixel LED 灯带
 
  Characteristic::On power{0,true};
  Characteristic::Brightness V{100,true};
  Characteristic::ColorTemperature T{140,true};
  Pixel *pixel;
  int nPixels;
  
  NeoPixel_RGBW(uint8_t pin, int nPixels) : Service::LightBulb(){

    V.setRange(5,100,1);                      // 设置亮度范围为 5% 至 100%，步进值为 1%
    pixel=new Pixel(pin,"GRBW");              // 在指定引脚上创建 Pixel RGBW LED（调整颜色顺序，以匹配此特定 NeoPixel 设备）
    this->nPixels=nPixels;                    // 保存此 LED 灯带的像素数量
    update();                                 // 手动调用 update()，用恢复的初始值设置像素
  }

  boolean update() override {

    int p=power.getNewVal();
    
    float v=V.getNewVal<float>();       // 范围 = [0,100]
    float t=T.getNewVal<float>();       // 范围 = [140,500]（140=最冷，500=最暖）

    float hue=240-(t-140)/3;            // 在蓝色和绿色之间加入少许颜色，以模拟色温变化

    // Pixel::Color color;              // 如果使用下方的静态 HSV 方法，则不必先创建 Color 对象

    pixel->set(pixel->HSV(hue, 100, v*p, v*p),nPixels);       // 将所有 nPixels 设置为相同的 HSV 颜色（注意使用静态方法 pixel->HSV，而不是定义并设置 Pixel::Color）
          
    return(true);  
  }
};

///////////////////////////////

struct DotStar_RGB : Service::LightBulb {      // 可寻址双线 RGB DotStar LED 灯带
 
  Characteristic::On power{0,true};
  Characteristic::Hue H{0,true};
  Characteristic::Saturation S{0,true};
  Characteristic::Brightness V{100,true};
  Dot *pixel;
  int nPixels;
  
  DotStar_RGB(uint8_t dataPin, uint8_t clockPin, int nPixels) : Service::LightBulb(){

    V.setRange(5,100,1);                      // 设置亮度范围为 5% 至 100%，步进值为 1%
    pixel=new Dot(dataPin,clockPin);          // 在指定引脚上创建 Dot LED
    this->nPixels=nPixels;                    // 保存此 LED 灯带的像素数量
    update();                                 // 手动调用 update()，用恢复的初始值设置像素
  }

  boolean update() override {

    int p=power.getNewVal();
    
    float h=H.getNewVal<float>();       // 范围 = [0,360]
    float s=S.getNewVal<float>();       // 范围 = [0,100]
    float v=V.getNewVal<float>();       // 范围 = [0,100]

    Dot::Color color[nPixels];          // 创建 Color 数组

    float hueStep=360.0/nPixels;        // 相邻像素之间色相变化的步进值

    for(int i=0;i<nPixels;i++)
      color[i].HSV(h+i*hueStep,s,100,v*p);   // 从指定色相开始创建完整的色相光谱；使用限流参数（第 4 个参数）而非 PWM 控制整体亮度
      
    pixel->set(color,nPixels);          // 按照数组设置颜色
          
    return(true);  
  }
};

///////////////////////////////

struct WS2801_RGB : Service::LightBulb {      // 可寻址双线 RGB WS2801 LED 灯带
 
  Characteristic::On power{0,true};
  Characteristic::Hue H{0,true};
  Characteristic::Saturation S{0,true};
  Characteristic::Brightness V{100,true};
  WS2801_LED *pixel;
  WS2801_LED::Color *color;
  int nPixels;

  WS2801_RGB(uint8_t dataPin, uint8_t clockPin, int nPixels) : Service::LightBulb(){

    V.setRange(5,100,1);                        // 设置亮度范围为 5% 至 100%，步进值为 1%
    pixel=new WS2801_LED(dataPin, clockPin);    // 在指定引脚上创建 WS2801 RGB LED
    this->nPixels=nPixels;                      // 保存此 LED 灯带的像素数量
    color=WS2801_LED::getMem(nPixels);          // 获取用于存储 nPixels 个 Color 对象的内存
        
    update();                                   // 手动调用 update()，用恢复的初始值设置像素
  }

  boolean update() override {

    int p=power.getNewVal();
    
    float h=H.getNewVal<float>();       // 范围 = [0,360]
    float s=S.getNewVal<float>();       // 范围 = [0,100]
    float v=V.getNewVal<float>();       // 范围 = [0,100]

    float hueStep=120.0/nPixels;        // 相邻像素之间色相变化的步进值

    for(int i=0;i<nPixels;i++)
      color[i].HSV(h+i*hueStep,s,v*p);  // 从指定色相开始，创建覆盖色环 1/3 的色相光谱

    pixel->set(color,nPixels);          // 将所有 nPixels 设置为相同的 HSV 颜色
          
    return(true);  
  }
};

///////////////////////////////

void setup() {
  
  Serial.begin(115200);
 
  homeSpan.begin(Category::Lighting,"Pixel LEDS");

  SPAN_ACCESSORY("Pixel Bridge");                               // 创建网桥

  SPAN_ACCESSORY("Neo RGB");
    new NeoPixel_RGB(NEOPIXEL_RGB_PIN,8);                       // 创建含 8 个 LED、支持完整颜色控制的 NeoPixel RGB 灯带

  SPAN_ACCESSORY("Neo RGBW");
    new NeoPixel_RGBW(NEOPIXEL_RGBW_PIN,60);                    // 创建含 60 个 LED、支持模拟色温控制的 NeoPixel RGBW 灯带

  SPAN_ACCESSORY("Dot RGB");
    new DotStar_RGB(DOTSTAR_DATA_PIN,DOTSTAR_CLOCK_PIN,30);     // 创建含 30 个 LED 的 DotStar RGB 灯带，显示完整色谱，并利用 DotStar 的限流功能实现无闪烁调光

  SPAN_ACCESSORY("WS2801 RGB");
    new WS2801_RGB(WS2801_DATA_PIN,WS2801_CLOCK_PIN,25);        // 创建含 25 个 LED 的 WS2801 RGB 灯带，显示覆盖色环 1/3 的平滑色谱
}

///////////////////////////////

void loop() {
  homeSpan.poll();
}

///////////////////////////////
