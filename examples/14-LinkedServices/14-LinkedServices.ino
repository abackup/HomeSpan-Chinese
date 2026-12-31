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
 
////////////////////////////////////////////////////////////
//                                                        //
//    HomeSpan：面向 ESP32 的 HomeKit 实现                //
//    ------------------------------------------------    //
//                                                        //
// 示例 14：关联服务                                      //
//             * 实现多喷头水疗淋浴器                     //
//                                                        //
////////////////////////////////////////////////////////////

#include "HomeSpan.h" 

  // HAP 通常将同一配件内创建的多个服务视为相互独立。但某些 HAP 服务设计用于集中控制其他更常见的服务。
  // 例如，可以创建一个包含一个或多个阀门（Valve）服务的配件，各阀门独立工作；HAP 还提供了水龙头（Faucet）服务，
  // 可用来“控制”一个或多个阀门服务。实现方式是将水龙头服务关联至一个或多个阀门服务。
  //
  // 只有少数 HAP 服务类型允许或要求与其他服务建立关联，而且只有少数服务类型可以作为关联对象。
  //
  // 在 HomeSpan 中，可以使用 addLink() 方法创建关联服务。例如，如果 spaShower 是指向 Faucet 服务的指针，showerHead 和 handSprayer 都是
  // 指向 Valve 服务的指针，则可以按以下方式将水龙头与阀门关联：
  //
  //   spaShower->addLink(showerHead);
  //   spaShower->addLink(handSprayer);
  //
  // addLink 方法返回指向调用它的对象的指针，因此可以按以下方式将上述两次方法调用合并为一行：
  //
  //   spaShower->addLink(showerHead)->addLink(handSprayer);
  // 
  // 还可以使用 getLinks() 方法获取关联到某个服务的所有服务组成的向量。该方法接受可选的模板参数，
  // 从而可以将通用 SpanService 类指针的向量转换为特定服务指针的向量。例如，从包含 MyValveService 定义的关联阀门的 Faucet 服务内部，
  // 使用 `for(auto valve : getLinks<MyValveService *>()) { if(valve->active->getVal()) ... }` 检查哪些阀门处于活动状态。

  // 请注意，HAP 不提供“控制”服务操作“关联”服务所需的实际逻辑。这仍需要用户自行编程。
  // 而且，该逻辑必须符合 HAP 文档中对控制服务规定的行为。除了要求你进行额外工作以外，HAP 为关联服务提供的实际功能
  // 只是一个定制的卡片，用于显示控制服务以及它所关联的服务。

  // 如上所述，只有少数服务支持关联服务协议。如果对不支持关联的服务使用 addLink() 方法，HAP 将忽略关联请求。
  // 但反过来并非如此：若实现需要其他关联服务的服务（例如 Faucet），则必须建立这些关联，服务才能正常运行。
  
  // 下面的示例 14 通过一个 HAP Faucet 服务和四个 HAP Valve 服务实现多喷头水疗淋浴器，展示关联服务。与往常一样，我们从 HAP 的 Faucet 和 Valve 服务派生自己的“子”服务，
  // 以便添加实现设备所需的逻辑。但这次并不把所有逻辑放入单独的
  // *.h 文件，而是直接将它们包含在下面的主程序文件中，展示另一种组织程序代码的方式。

  // 此外，为展示关联服务的效果，本示例实现了两个配件，每个包含一个 Faucet 和四个 Valve。唯一的区别在于
  // 第一个配件中的阀门与水龙头关联，而第二个没有关联。设备配对后，“家庭”App 中的差异将十分明显。

//////////////////////////////////////

  // Faucet() 和 Valve() 服务

  // HAP 的 Valve() 服务需要 Active() 特征和 InUse() 特征。Active() 特征控制阀门是打开（活动）还是关闭（非活动），
  // 通常由用户通过“家庭”App 控制。InUse() 特征表示水（或气体等）是否实际流经阀门。
  // 这是因为打开阀门并不一定意味着水会流动：在实际设备中可能还需要打开另一个“主”阀门，或启用另一个服务，水才能流过阀门。
  // 因此，阀门打开时 InUse() 可以为 true 或 false，但阀门关闭时只能为 false。“家庭”App 不能更改 InUse() 特征，只能读取其状态。

  // 可以创建多阀门配件，在“家庭”App 中独立控制各阀门，并让 HomeSpan 根据已打开或关闭的阀门组合，利用内部逻辑判断
  // 哪些阀门有水流过（InUse=true），哪些没有（InUse=false）。

  // HAP Faucet 服务是一个“覆盖层”，用作所有关联阀门的“中央控制开关”。在同一配件内将阀门关联至水龙头时，
  // “家庭”App 会在水龙头控制页面上用小图标显示各阀门。点击阀门图标可以切换开关状态，并相应更改图标。
  // 不过，只有水龙头控制开关同时打开时，水才应该流动。因此，实现关联 Faucet() 服务所需的逻辑是：
  // 只有 Valve() 服务和 Faucet() 服务均处于活动状态时，才将 Valve() 的 InUse() 特征设为 `true`。若 Faucet() 服务处于非活动状态，
  // 即使 Valve() 服务处于活动状态，所有 Valve() 服务的 InUse() 特征也必须设为 `false`。同样，若 Faucet() 服务被启用，
  // 每个已处于活动状态的 Valve() 服务的 InUse() 特征必须设为 `true`。这模拟了带中央控制开关的实际淋浴器的工作方式。

  // 此外，操作水龙头和阀门控制项时，“家庭”App 会显示以下 4 种状态消息之一：

  // OFF：      水龙头开关关闭，且每个阀门的 InUse() 特征均为 FALSE（没有水流动）；
  // STOPPING： 水龙头开关关闭，但至少一个阀门的 InUse() 特征仍为 TRUE，通常表示阀门正在关闭；
  // STARTING： 水龙头开关打开，但每个阀门的 InUse() 特征均为 FALSE，表示淋浴器正在等待水流开始；
  // RUNNING：  水龙头开关打开，且至少一个阀门的 InUse() 特征为 TRUE，表示水正在流动。

  // 以下为完整示例：

//////////////////////////////////////

struct DEV_Valve : Service::Valve {                 // 定义一个简单阀门

  // 请注意，下文采用另一种方式定义特征。我们不再定义指向 SpanCharacteristic 的指针并在构造函数中用 `new` 实例化对象，
  // 而是在声明时直接创建特征。因此，调用这些对象的方法时使用 `.`，而不是 `->`，例如 active.getVal() 而非 active->getVal()。

  Characteristic::Active active{};                 // 创建 Active() 特征
  Characteristic::InUse inUse{};                   // 创建 InUse() 特征

  // 对于 ConfiguredName() 特征，我们仍采用指针并在构造函数中使用 `new`。为什么？因为我们希望使用传入构造函数的
  // valveName 参数初始化 ConfiguredName()，因此必须将对象创建推迟到那时。但此前示例的声明是 `SpanCharacteristic *name;`，
  // 这里使用 `Characteristic::ConfiguredName *name;`。两种方式都可以，因为无论采用哪种，`name` 最终都会在构造函数中
  // 实例化为 Characteristic::ConfiguredName()。这只是编程风格的选择。

  Characteristic::ConfiguredName *name;            // 定义指向 ConfiguredName() 特征的指针

  DEV_Valve(const char *valveName){                                           // 构造函数接受阀门名称作为参数

    new Characteristic::ValveType(Characteristic::ValveType::SHOWER_HEAD);    // 将阀门类型指定为淋浴喷头
    name = new Characteristic::ConfiguredName(valveName);                     // 现在实例化（创建）使用 valveName 参数初始化的 ConfiguredName() 特征
  }

  // 请注意，该结构除构造函数以外没有其他内容。无需 `update()` 或 `loop()` 方法。所有逻辑均位于下面的 Faucet() 服务中。

};

//////////////////////////////////////

struct DEV_Faucet : Service::Faucet {             // 定义一个简单的水龙头

  Characteristic::Active active{};                // 唯一需要的特征为 Active()

  DEV_Faucet(const char *faucetName){                 // 构造函数仅接受一个参数：水龙头名称
    new Characteristic::ConfiguredName(faucetName);   // 这是另一种编程风格，请与上面 Valve() 服务中声明和创建 ConfiguredName() 的方式比较
  }

  // 此处包含控制阀门的全部逻辑

  void loop() override {                                              // 创建 `loop()` 方法，持续轮询水龙头和所有阀门的 Active() 特征

    for(auto valve : getLinks<DEV_Valve *>()) {                       // 此处使用 `getLinks` 遍历指向已关联至水龙头的 DEV_Valve 服务的指针向量
      if(active.timeVal()>2000 && valve->active.timeVal()>2000){      // 至少经过两秒后才执行操作，以模拟阀门打开或关闭所需时间

        if(active.getVal() && valve->active.getVal() && !valve->inUse.getVal()){      // 如果水龙头和阀门均处于活动状态，但 InUse() 为 `false`……
            valve->inUse.setVal(true);                                                // ……开启水流！
            LOG0("Valve: %s = Water Flowing\n",valve->name->getString());
          }

        if((!active.getVal() || !valve->active.getVal()) && valve->inUse.getVal()){   // 如果水龙头或阀门有一个处于非活动状态且 InUse() 为 `true`……
          valve->inUse.setVal(false);                                                 // ……关闭水流！
          LOG0("Valve: %s = Water Stopped\n",valve->name->getString());
        }
      }
    }
  }
};

//////////////////////////////////////

void setup() {

  Serial.begin(115200);
  
  homeSpan.begin(Category::ShowerSystems,"HomeSpan Shower");

  SPAN_ACCESSORY("Shower Test");

  // 下文创建两个版本的配件：第一个将阀门关联至水龙头，第二个仅实现各服务而不进行关联。
  // “家庭”App 中的差异非常明显。请注意，上述服务定义中的逻辑是为关联版本设计的，
  // 对于未关联的配件版本无法正常工作（控制项只会显示“Waiting...”）。

  SPAN_ACCESSORY("Shower 1");                       // 使用关联服务的淋浴器配件
    (new DEV_Faucet("Linked Shower"))               // 由于只有一个独立服务，“家庭”App 将使用此名称作为卡片名称
    ->addLink(new DEV_Valve("Overhead"))            // “家庭”App 不显示关联服务的名称，但可以在配件的设置面板中查找和修改
    ->addLink(new DEV_Valve("Jet 1"))
    ->addLink(new DEV_Valve("Jet 2"))
    ->addLink(new DEV_Valve(("Sprayer")));

  SPAN_ACCESSORY("Shower 2");                       // 不使用关联服务的淋浴器配件
    new DEV_Faucet("Unlinked Shower");              // 由于存在多个独立服务，“家庭”App 将保留“Shower 2”作为卡片名称，但不会在控制项上显示此名称
    new DEV_Valve("Overhead");                      // 由于存在多个同类服务，这些名称会显示在控制项上
    new DEV_Valve("Jet 1");
    new DEV_Valve("Jet 2");
    new DEV_Valve("Sprayer");

} // setup() 结束

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();
  
} // loop() 结束

//////////////////////////////////////

