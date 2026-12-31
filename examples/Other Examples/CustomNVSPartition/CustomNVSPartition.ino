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

// 本示例演示如何使用自定义分区方案文件 "partitions.csv"。

// 编译时，若在程序文件夹中放置文件名完全相同的文件，
// 执行编译的 esptool 会使用 "partitions.csv" 中的分区方案，而不考虑 Arduino IDE 中所选的分区方案。

// 请注意，如果更改分区方案，强烈建议在下一次编译/上传时，通过 Arduino IDE 菜单启用 "Erase All Flash" 选项，完全擦除闪存。
// 注意：成功上传采用新分区方案的程序后，记得关闭此选项，否则每次上传新程序时都将继续擦除 NVS 中的所有内容
// （这很可能并非你所希望的）。

// 创建自己的分区方案的主要原因是扩展 NVS 空间。
// 在 Arduino IDE 中可以选择的每种预配置分区方案均提供 504 条 NVS 记录的存储空间。
// 通常这足以满足大多数 HomeSpan 项目，但如果有大量配件（如下），并将它们的状态保存至 NVS，
// 则可能耗尽所有 NVS 空间。如果出现这种情况，HomeSpan 将在启动时警告 NVS 空间不足。

// 此程序文件夹中的自定义分区方案通过移除 SPIFFs 分区（HomeSpan 通常不使用）解决了此问题，
// 转而使用这部分闪存提供可容纳 3906 条记录的 NVS 空间，即使是最大的项目也绰绰有余。

// 供参考：除了 HomeSpan 基础 NVS 用量（约 102 条记录）之外，保存一个数值特征额外占用一条 NVS 记录，
// 保存一个字符串特征（少于 32 个字符）占用两条 NVS 记录。此外，ESP32 WiFi 协议栈初始化后还会额外占用约 6 条 NVS 记录。
// 因此，下面的程序需要：

// 102 条记录（HomeSpan 基础用量）
// + 320 条记录（80 个配件 * 4 个已保存的数值特征）
// + 160 条记录（80 个配件 * 每个已保存字符串特征占用 2 条记录）
// +   6 条记录（WiFi 已初始化）
//    ----------------------------------------
// = 共需要 588 条 NVS 记录（超过通常的 504 条限制，除非使用自定义分区方案）

// 请注意，HomeSpan 与 HomeKit 配对后，需要额外消耗 NVS 记录来存储各已验证 HomeKit 控制器的配对信息。
// 若要查看已用 NVS 记录数与可用记录总数，请在串口监视器中输入 “m”。

// 重要！！在 Arduino IDE 下编译时，IDE 首先需要确保程序大小不大于分区表中应用程序分区的大小。
// 然而，IDE 无法访问自定义 "partition.csv" 文件，而是依据 IDE 菜单中选择的分区方案计算应用程序分区大小，
// 即使像本示例一样提供有自己的 "partitions.csv" 文件，实际并不使用该方案。
// 编译之前，必须在 IDE 中选择一个应用程序分区大小与自定义 "partitions.csv" 文件中的应用程序分区大小相匹配的分区方案。

///////////////////////////////////////////////////////////////////////////////////////////

#include "HomeSpan.h"

#define MAX_LIGHTS  80                            // 配置 80 个灯泡配件

struct RGB_Light : Service::LightBulb {

  Characteristic::On power{0,true};               // 保存这 4 个数值特征（4*80 = 320 条 NVS 记录）
  Characteristic::Hue H{0,true};
  Characteristic::Saturation S{0,true};
  Characteristic::Brightness V{0,true};

  Characteristic::ConfiguredName *name;
  
  RGB_Light(int n) : Service::LightBulb(){

    String ledName = "LED-" + String(n);
    name = new Characteristic::ConfiguredName(ledName.c_str(),true);      // 保存此字符串特征（2*80 = 160 条 NVS 记录）
    LOG0("Configured RGB %s\n",name->getString());
  }

  boolean update() override {

    if(power.updated())
      LOG0("%s: Power=%s\n",name->getString(),power.getNewVal()?"ON":"OFF");
 
    if(H.updated())
      LOG0("%s: Hue=%d\n",name->getString(),H.getNewVal());

    if(S.updated())
      LOG0("%s: Saturation=%d\n",name->getString(),S.getNewVal());

    if(V.updated())
      LOG0("%s: Brightness=%d\n",name->getString(),V.getNewVal());    
      
    return(true);
  }
};

void setup() {
 
  Serial.begin(115200);

  homeSpan.begin(Category::Lighting,"HomeSpan Max");

  SPAN_ACCESSORY("Large Light Bridge");

  for(int i=1;i<=MAX_LIGHTS;i++){
    SPAN_ACCESSORY("Light");              // 每个配件使用相同名称没有问题，因为“家庭”App 会使用 RGB_Light() 中定义的唯一 ConfiguredName() 覆盖此名称
      new RGB_Light(i);
  }

}

//////////////////////////////////////

void loop(){
 
  homeSpan.poll();  
}
