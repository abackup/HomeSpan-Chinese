/*********************************************************************************
 *  MIT License
 *  
 *  Copyright (c) 2022-2026 Gregg E. Berman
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

//////////////////////////////////////////////////////////////////
//                                                              //
//       HomeSpan：面向 ESP32 的 HomeKit 实现                   //
//       ------------------------------------------------       //
//                                                              //
// 示例 17：展示 HomeSpan 的多种高级功能                        //
//             具体实现一个网桥，其中一个或多个                 //
//             灯泡配件可以被添加或删除                         //
//             *动态*执行这些操作，无需重启                     //
//             设备                                             //
//                                                              //
//////////////////////////////////////////////////////////////////

#include "HomeSpan.h"

  // 在示例 17 中，我们将实现一个最多支持 10 个灯泡配件的网桥设备。但不是预先指定灯泡的数量，而是允许用户通过 CLI
  // 动态添加或删除灯泡配件。“家庭”App 会反映这些更改，无需重启设备！请注意，本示例使用了多种 HomeSpan 高级功能，
  // 以及之前所有示例未使用过的一些 ESP32-IDF 和 C++ 的具体功能。

  // 我们将使用一个含有 10 个元素的 C++ 数组，其中的整数代表各灯泡配件的灯泡“ID”。ID 为零表示该元素没有定义灯泡。
  
#include <array>                // 包含 C++ 标准库的 array 容器

std::array<int,10> lights;      // 将 "lights" 声明为包含 10 个整数的数组

using std::fill;                // 将 std 库的 fill、remove 和 find 函数引入全局命名空间，以便在下文使用它们时无需加上 "std::" 前缀
using std::remove;
using std::find;

  // 我们将使用非易失性存储（NVS）保存 lights 数组，以便设备重启后还原当前配置
  
nvs_handle savedData;           // 将 savdData 声明为与 NVS 配合使用的句柄（有关 NVS 存储的使用详情请参阅 ESP32-IDF）


//////////////////////////////////////

void setup() {

  Serial.begin(115200);

  fill(lights.begin(),lights.end(),0);                   // 将 lights 数组的 10 个元素全部初始化为零（未定义灯泡配件）
  
  size_t len;  
  nvs_open("SAVED_DATA",NVS_READWRITE,&savedData);       // 在 NVS 中打开一个名为 SAVED_DATA 的新命名空间
  if(!nvs_get_blob(savedData,"LIGHTS",NULL,&len))        // 如果找到 LIGHTS 数据
    nvs_get_blob(savedData,"LIGHTS",&lights,&len);       // 读取数据

  homeSpan.setLogLevel(1);

  homeSpan.begin(Category::Lighting,"HomeSpan Lights");

  // 首先创建网桥配件。请注意，创建配件时不能使用 SPAN_ACCESSORY() 宏，
  // 因为需要使用允许显式设置每个配件 AID 的 SpanAccessory() 形式。
  // 这样可以确保删除一个配件时，其他配件的 AID 保持不变。

  new SpanAccessory(1);                                   // 此处为清晰起见指定 AID=1（若省略，无论如何默认也是 1）
    new Service::AccessoryInformation();
      new Characteristic::Identify();
      new Characteristic::Name("Dynamic Bridge");

  // 现在根据 lights 数组中记录的内容创建灯泡配件。
  // 使用 C++ 迭代器遍历所有元素，直到到达数组末尾或找到值为零的元素。

  for(auto it=lights.begin(); it!=lights.end() && *it!=0; it++)       // 遍历所有元素（到达末尾或遇到值为零的元素时停止）
    addLight(*it);                                                    // 调用 addLight（定义见下文），参数等于该元素中存储的整数

  // 接下来创建四个用户定义的 CLI 命令，以便通过 CLI 添加和删除灯泡配件。
  // 各命令对应的函数定义见下文。

  new SpanUserCommand('a',"<num> - add a new light accessory with id=<num>",addAccessory);
  new SpanUserCommand('d',"<num> - delete a light accessory with id=<num>",deleteAccessory);
  new SpanUserCommand('D'," - delete ALL light accessories",deleteAllAccessories);  
  new SpanUserCommand('u',"- update accessories database",updateAccessories);

  // 最后调用 autoPoll，在后台开始轮询。请注意，这完全是可选的，此处仅用于展示 autoPoll 的用法。
  // 也可以采用通常的方式，在 Arduino loop() 函数中调用 homeSpan.poll() 函数。

  homeSpan.autoPoll();
  
} // setup() 结束

// 通常会在这里的某个位置定义 Arduino loop() 函数。但因为在 setup() 函数中使用了 autoPoll，
// 所以在本程序中根本无需定义 loop() 函数！为什么不会报错？因为 HomeSpan 包含一个默认的 loop() 函数，
// 从而避免编译器报告 loop() 未定义的错误。

// 重要：本程序开始时没有任何 LED 配件，只有网桥配件。HomeKit 不喜欢没有可操作配件的网桥设备，
// 所以第一次配对设备时会看到一个“Bridge”卡片，显示类似“Not Supported”的消息。这没有问题。
// 使用 “@a” 命令开始添加灯泡，并使用 “@u” 命令更新数据库后，异常的网桥卡片将被灯泡配件卡片替换。

///////////////////////////

// 此函数创建一个以 n 为“ID”的新灯泡配件。
// 最初在上面的 setup() 中调用此函数，根据 lights 数组中保存的内容创建灯泡配件。
// 在 CLI 中输入 “a” 时也会调用此函数（见下文），以便在设备运行时动态添加新的灯泡配件。

void addLight(int n){

  char name[32];
  sprintf(name,"Light-%d",n);                    // 使用指定的“ID”创建设备名称
  char sNum[32];
  sprintf(sNum,"%010d",n);                       // 根据 ID 创建序列号，以防使用“家庭”App 将灯泡重命名为其他名称

  Serial.printf("Adding Accessory: %s\n",name);
  
  new SpanAccessory(n+1);                       // 重要：加 1，因为 AID=1 的第一个配件已被网桥配件使用
    new Service::AccessoryInformation();
      new Characteristic::Identify();
      new Characteristic::Name(name);
      new Characteristic::SerialNumber(sNum);
    new Service::LightBulb();
      new Characteristic::On(0,true);  
}

///////////////////////////

// 在 CLI 中输入 “@a <num>” 时调用此函数。
// 它通过调用上面的 addLight(num) 添加 ID=num 的新灯泡配件。

void addAccessory(const char *buf){
 
  int n=atoi(buf+1);                                // 读取所指定的 <num> 的值

  if(n<1){                                          // 确保 <num> 大于 0
    Serial.printf("Invalid Accessory number!\n");
    return;
  }

  if(find(lights.begin(),lights.end(),n)!=lights.end()){              // 在现有 lights 数组中查找此 ID；若找到则报告错误并返回
    Serial.printf("Accessory Light-%d already implemented!\n",n);
    return;
  }
  
  auto it=find(lights.begin(),lights.end(),0);                        // 查找灯泡数组中的下一个“空闲”元素（第一个值为零的元素）
  
  if(it==lights.end()){                                                       // 如果没有值为零的元素，则数组已满，无法添加新灯泡
    Serial.printf("Can't add any more lights - max is %d!\n",lights.size());
    return;
  }

  *it=n;                                                        // 保存灯泡编号
  nvs_set_blob(savedData,"LIGHTS",&lights,sizeof(lights));      // 更新 NVS 中的数据
  nvs_commit(savedData); 
  addLight(n);                                                  // 调用上面的函数添加灯泡配件！
}

///////////////////////////

// 此函数删除现有的灯泡配件，在 CLI 中输入 “@d <num>” 时调用。

void deleteAccessory(const char *buf){

  int n=atoi(buf+1);                                  // 与上面一样，读取指定的 <num> 并检查其有效性（即大于 0）

  if(n<1){
    Serial.printf("Invalid Accessory number!\n");
    return;
  }

  // 下文使用 homeSpan 方法 deleteAccessory(aid) 完全删除 AID=n+1 的配件。
  // 之所以加 1，是因为网桥配件的 AID 为 1，因此第一个灯泡配件的 AID 为 2。
  // 如果找到 AID 匹配的配件，deleteAccessory() 方法返回 true，否则返回 false。
  // 删除配件时，HomeSpan 会为与该配件关联的每个服务、特征、loop() 方法、button() 方法以及 SpanButton 打印删除消息。
  // 这些消息属于一级日志，因此需要在程序中将日志级别设置为 1 或 2 才能收到输出。

  if(homeSpan.deleteAccessory(n+1)){                            // 如果 deleteAccessory() 为 true，则找到了匹配项
    Serial.printf("Deleting Accessory: Light-%d\n",n);
  
    fill(remove(lights.begin(),lights.end(),n),lights.end(),0);     // 从 lights 数组移除条目，并将任何未定义的元素填充为零
    nvs_set_blob(savedData,"LIGHTS",&lights,sizeof(lights));        // 更新 NVS 中的数据
    nvs_commit(savedData);
    
  } else {   
    Serial.printf("No such Accessory: Light-%d\n",n);
  }
}

///////////////////////////

void deleteAllAccessories(const char *buf){

// 在 CLI 中输入 “@D” 时调用此函数。
// 它将删除全部灯泡配件。

  if(lights[0]==0){                                                   // 首先检查 lights[0] 中是否有非零 ID，确认至少存在一个灯泡配件
    Serial.printf("There are no Light Accessories to delete!\n");
    return;
  }

  for(auto it=lights.begin(); it!=lights.end() && *it!=0; it++)       // 使用迭代器遍历 lights 数组中所有非零元素……
    homeSpan.deleteAccessory(*it+1);                                  // ……并删除匹配的灯泡配件（别忘记在灯泡 ID 上加 1 以组成 AID）

  fill(lights.begin(),lights.end(),0);                          // 将 lights 数组中的所有元素清零，因为已经删除了所有灯泡配件
  nvs_set_blob(savedData,"LIGHTS",&lights,sizeof(lights));      // 更新 NVS 中的数据
  nvs_commit(savedData);

  Serial.printf("All Light Accessories deleted!\n");
}

///////////////////////////

// 最后是非常重要的 updateAccessories 函数。
// 在 CLI 中输入 “@u” 时调用此函数。
// 虽然以上函数可以动态添加和删除灯泡配件，但已连接至设备的控制器（例如“家庭”App）尚不知道整体配件数据库中
// 已添加或删除了灯泡配件。为通知它们，HomeSpan 需要递增 HAP 配置编号，并通过 MDNS 重新广播，
// 以便所有已连接的控制器得知需要向设备请求刷新。

// 当在 CLI 中输入 “@u” 时，应该看到设备与任何已连接的控制器之间产生大量通信，因为控制器正在请求刷新。
// 请耐心等待，iPhone 或 Mac 上的“家庭”App 可能需要长达一分钟才能正确反映更改。

void updateAccessories(const char *buf){

  // 请注意，如果数据库确实发生了变化（例如添加了一个或多个新的灯泡配件），updateDatabase() 方法返回 true，若没有变化则返回 false
  
  if(homeSpan.updateDatabase())
    Serial.printf("Accessories Database updated.  New configuration number broadcasted...\n");
  else
    Serial.printf("Nothing to update - no changes were made!\n");
}

///////////////////////////
