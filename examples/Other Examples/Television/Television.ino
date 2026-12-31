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
 
// HomeSpan 电视服务示例

// 演示如何使用截至 iOS 27 的“家庭”App 所支持的 Television()、InputSource() 和 TelevisionSpeaker() 服务。

#include "HomeSpan.h"

///////////////////////////////

struct TVSource : Service::InputSource {

  Characteristic::CurrentVisibilityState currentVis{currentVis.VISIBLE,true};         // 表示特定 TVSource 是否在“家庭”App 的电视输入源选择器中显示为一个选项
  Characteristic::TargetVisibilityState targetVis{targetVis.VISIBLE,true};            // 在电视设置面板上创建复选框，允许用户设置每个已配置 TVSource 的可见性
  Characteristic::IsConfigured configured{true,true};                                 // 表示特定 TVSource 是否已配置，从而是否可以在电视设置面板中使用

  Characteristic::ConfiguredName *sourceName;                                         // TVSource 的名称——可以随时在“家庭”App 中更改
  Characteristic::Identifier *sourceID;                                               // TVSource 的固定（静态）标识代码

  TVSource(uint32_t id, const char *name) : Service::InputSource() {
    sourceID = new Characteristic::Identifier(id);
    sourceName = new Characteristic::ConfiguredName(name,true);
  }

  void loop() override {
    if(currentVis.getVal()!=targetVis.getVal())             // 设置 TVSource 的可见性，使其与用户请求的目标可见性变化一致
      currentVis.setVal(targetVis.getVal());
  }
};

///////////////////////////////

struct TVSpeaker : Service::TelevisionSpeaker {

  Characteristic::VolumeSelector volume;                    // 仅适用于 iPhone 上的遥控器小组件
  Characteristic::Mute mute;                                // 仅适用于 iPhone 上的遥控器小组件

  TVSpeaker() : Service::TelevisionSpeaker() {
    new Characteristic::VolumeControlType;                  // 必需但无实际意义的特征
  }

  boolean update() override {

    if(volume.updated()){
      LOG0("Volume key pressed: %s\n",volume.getNewVal()?"DOWN":"UP");
    }

    if(mute.updated()){
      LOG0("Mute key pressed: %s\n",mute.getNewVal()?"MUTE":"UN-MUTE");
    }

    return(true);
  }
};

///////////////////////////////

struct HomeSpanTV : Service::Television {

  Characteristic::Active power{0,true};                         // 电视开/关（启动时设为关闭）
  Characteristic::ActiveIdentifier selectedInput{3,true};       // 启动时设为 HDMI 3
  Characteristic::RemoteKey remoteKeyPress;                     // 用于接收遥控器小组件的按键操作
  Characteristic::PowerModeSelection viewTVSettings;            // 在选择界面中添加“View TV Setting”（查看电视设置）选项

  HomeSpanTV(const char *name) : Service::Television() {
    LOG0("Configured HomeSpan TV: '%s'\n",name);
    new Characteristic::ConfiguredName(name);                   // 电视必需——“家庭”App 使用 ConfiguredName() 而非配件名称作为配件卡片名称

    // 作为演示，下方立即创建两个可选的用户自定义 CLI 函数，
    // 用于从串口监视器查看 TVSource 特征并进行交互。详情见下文。

    new SpanUserCommand('s', "- show all Input Sources", listSources, this);
    new SpanUserCommand('t', "<source> - toggle enable/disable", toggleSource, this);
  }

  boolean update() override {

    if(power.updated()){
      LOG0("Set TV Power to: %s\n",power.getNewVal()?"ON":"OFF");
    }

    if(selectedInput.updated()){
      for(auto tvSource : getLinks<TVSource *>("InputSource")){                     // 遍历所有类型为 InputSource 的关联服务，寻找匹配的 Identifier
        if(tvSource->sourceID->getVal()==selectedInput.getNewVal())
          LOG0("Set Input Source to '%s'\n",tvSource->sourceName->getString());
      }        
    }

    if(viewTVSettings.updated()){
      LOG0("Received request to \"View TV Settings\"\n");
    }
    
    if(remoteKeyPress.updated()){
      LOG0("Remote Control key pressed: ");
      switch(remoteKeyPress.getNewVal()){
        case remoteKeyPress.UP:
          LOG0("UP ARROW\n");
          break;
        case remoteKeyPress.DOWN:
          LOG0("DOWN ARROW\n");
          break;
        case remoteKeyPress.LEFT:
          LOG0("LEFT ARROW\n");
          break;
        case remoteKeyPress.RIGHT:
          LOG0("RIGHT ARROW\n");
          break;
        case remoteKeyPress.CENTER:
          LOG0("SELECT\n");
          break;
        case remoteKeyPress.BACK:
          LOG0("BACK\n");
          break;
        case remoteKeyPress.PLAY_PAUSE:
          LOG0("PLAY/PAUSE\n");
          break;
        case remoteKeyPress.INFO:
          LOG0("INFO\n");
          break;
        default:
          Serial.print("UNKNOWN KEY\n");
      }
    }

    return(true);
  }

  // 以下是上方实例化的两个可选用户自定义 CLI 函数。
  // 第一个函数 listSources 会向串口监视器输出与电视关联的各个 TVSource 的名称、是否已配置，以及已配置的 TVSource 是否在“家庭”App 的输入源选择器中显示为选项。
  // 使用时，在串口监视器中输入 '@s'。

  // 注意，用户可以在“家庭”App 的电视设置面板中更改每个 TVSource 的名称和可见性。
  // 不过，“家庭”App 不提供用于设置 TVSource 是否已配置的控件。
  // 如果 TVSource 已配置（如本程序中最初设置的那样），它就会显示在设置面板中；否则不会显示，也无法从“家庭”App 访问。

  // 为弥补“家庭”App 的这一不足，第二个 CLI 函数 toggleSource 提供了直接从串口监视器切换每个 TVSource 配置状态的方法。
  // 使用时，在串口监视器输入 '@t "source"'，其中 source 为要切换的 TVSource 名称。
  // 名称匹配不区分大小写，且函数会移除所有前导及尾部空格。
  // 切换 TVSource 的配置状态将使其显示在电视设置面板中，或从中移除。

  static void listSources(const char *buf, void *arg){

    HomeSpanTV *tv = (HomeSpanTV *)arg;
    LOG0("\n");
    for(auto tvSource : tv->getLinks<TVSource *>("InputSource"))                     // 遍历所有类型为 InputSource() 的关联服务
      LOG0("Source=%-10s  Configured=%-3s    Visible=%-3s\n",tvSource->sourceName->getString(),
            tvSource->configured.getVal()?"YES":"NO",tvSource->configured.getVal()?(tvSource->currentVis.getVal()?"NO":"YES"):"N/A");
    LOG0("\n");
  }

  static void toggleSource(const char *buf, void *arg){

    HomeSpanTV *tv = (HomeSpanTV *)arg;

    String name = String(buf+1);
    name.trim();

    buf++;
    while(*buf==' ')   // 移除所有前导空格
      buf++;

    boolean found=false;
    for(auto tvSource : tv->getLinks<TVSource *>("InputSource")){                    // 遍历所有类型为 InputSource() 的关联服务
      if(!strcasecmp(name.c_str(),tvSource->sourceName->getString())){
        found=true;
        if(tvSource->configured.getVal()){
          LOG0("Source '%s' has been disabled\n",tvSource->sourceName->getString());
          tvSource->configured.setVal(false);
          tvSource->targetVis.setVal(1);
        } else {
          LOG0("Source '%s' has been enabled\n",tvSource->sourceName->getString());
          tvSource->configured.setVal(true);
        }
      }
    }
    if(!found)
      LOG0("Source '%s' not found\n",name.c_str());
  }

};

///////////////////////////////

void setup() {
  
  Serial.begin(115200);
 
  homeSpan.begin(Category::Television,"HomeSpan Television");

  SPAN_ACCESSORY("Test TV");                        // 注意：这是“家庭”App 中电视独有的行为——此名称仅用于配对，不用于配件卡片

  (new HomeSpanTV("My TV"))                         // 定义电视服务——此处指定的名称将作为“家庭”App 的配件卡片名称
    ->addLink(new TVSource(10,"HDMI-1"))            // 关联电视输入源
    ->addLink(new TVSource(20,"HDMI-2"))
    ->addLink(new TVSource(30,"HDMI-3"))
    ->addLink(new TVSource(100,"Amazon"))
    ->addLink(new TVSource(110,"Netflix"))
    ->addLink(new TVSource(120,"Hulu"))
    ->addLink(new TVSpeaker())                      // 关联电视扬声器
    ;
      
}

///////////////////////////////

void loop() {
  homeSpan.poll();
}
