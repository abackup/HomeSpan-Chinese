# HomeSpan API 概览

HomeSpan 程序的基本结构如下：

```C++
#include "HomeSpan.h"         // include the HomeSpan library

void setup() {     
 
  Serial.begin(115200);       // start the Serial interface
  
  /// HOMESPAN SETUP CODE GOES HERE ///
  
} // end of setup()

void loop(){

  /// HOMESPAN LOOP CODE GOES HERE ///

} // end of loop()
```

包含 HomeSpan.h 会创建一个名为 `homeSpan` 的全局对象，它实现了多种方法。  其中最重要的两个方法是 `begin()` 和 `poll()`。  `begin()` 方法接受多个可选参数，用于初始化 HomeSpan，放在 `setup()` 部分开头附近。  `poll()` 方法不接受任何参数，放在 `loop()` 内，用于让 HomeSpan 运行其全部代码。  通常，这是放在 `loop()` 部分中的唯一函数。  我们的程序现在如下所示：

```C++
#include "HomeSpan.h"         // include the HomeSpan library

void setup() {     
 
  Serial.begin(115200);       // start the Serial interface
  
  homeSpan.begin();           // initialize HomeSpan
  
  /// DEFINITION OF HAP ACCESSORY ATTRIBUTE DATABASE GOES HERE ///
  
} // end of setup()

void loop(){

 homeSpan.poll(); 

} // end of loop()
```

请注意，作为*替代方案*，可以让 HomeSpan 创建一个单独的任务，在后台反复调用 `homeSpan.poll()`。  为此，在 `setup()` 函数末尾调用 `homeSpan.autoPoll()`，**替换**主 `loop()` 中对 `homeSpan.poll()` 的调用：

```C++
#include "HomeSpan.h"         // include the HomeSpan library

void setup() {     
 
  Serial.begin(115200);       // start the Serial interface
  
  homeSpan.begin();           // initialize HomeSpan
  
  /// DEFINITION OF HAP ACCESSORY ATTRIBUTE DATABASE GOES HERE ///
  
 homeSpan.autoPoll();         // start a task that repeatedly calls `homeSpan.poll()` in the background

} // end of setup()

void loop(){

} // end of loop()
```

在使用双核处理器时，这种方法尤其高效，因为 HomeSpan 将在原本不执行任何其他 Arduino 功能的“空闲”处理器上运行轮询任务。

## 创建 HAP 配件属性数据库

下一步是实现定义 HAP 配件属性数据库的代码。实际上它并非真正的数据库，只是该 HomeSpan 设备所实现的所有 HAP 配件对象、服务对象及特征对象的列表。

通过实例化新的 `SpanAccessory` 对象来创建一个新的 HAP 配件，如下所示：

```C++
new SpanAccessory();
```

SpanAccessory 可以在不提供任何参数的情况下实例化，而且不必将该对象保存到变量中，因为 HomeSpan 会自动将配件注册到 `homespan` 对象中。

HAP 配件创建完成后，就可以通过实例化 HomeSpan 的服务和特征对象，开始添加 HAP 服务及 HAP 特征。  HomeSpan 支持的每个 HAP 服务均定义在 `Service` 命名空间中。  HomeSpan 支持的每个 HAP 特征均定义在 `Characteristic` 命名空间中。  完整列表请参阅 [HomeSpan 服务与特征](ServiceList.md)。  

例如，要向配件添加 HAP 二氧化碳传感器服务，只需实例化对应的 HomeSpan CarbonDioxideSensor() 服务对象，如下所示：

```C++
new Service::CarbonDioxideSensor();
```

HomeSpan 服务对象不接受参数，而且无需将对象保存在变量中。  HomeSpan 将自动注册此服务，并将其附加到你最后定义的配件上。

以类似方式将 HAP 特征添加至服务中。  例如，要添加 HAP 检测到二氧化碳特征，只需实例化相应的 HomeSpan CarbonDioxideDetected() 特征对象，如下所示：

```C++
new Characteristic::CarbonDioxideDetected();
```

HomeSpan 将自动注册此特征，并将其附加到你最后定义的服务上。  不过，与配件和服务对象不同，特征接受可选参数（上文未展示），用于在启动时初始化和/或恢复特征值。  如果未指定参数，HomeSpan 将使用合理的默认值。

因此，只需实例化一个或多个 SpanAccessory 对象，每个对象拥有一个或多个服务对象，同时每个服务对象又包含一个或多个特征对象，即可定义完整的 HAP 配件属性数据库。  例如，可以按如下所示实现一台 HomeSpan 设备，该设备支持带不可调光顶灯的可变速、可反转吊扇，以及带可调光灯泡的台灯：

```C++
#include "HomeSpan.h"         // include the HomeSpan library

void setup() {     
 
  Serial.begin(115200);       // start the Serial interface
  
  homeSpan.begin();           // initialize HomeSpan

  new SpanAccessory();        // Reversible, Variable-Speed Ceiling Fan with Non-Dimmable Ceiling Light
   new Service::Fan();       
    new Characteristic::Active();          
    new Characteristic::RotationSpeed(100);   // initialize default speed to be 100%
    new Characteristic::RotationDirection();
   new Service::LightBulb();
    new Characteristic::On();
    
  new SpanAccessory();        // Table Lamp with Dimmable Light
   new Service::LightBulb();
    new Characteristic::On();
    new Characteristic::Brightness(50);     // initializes default brightness to be 50%
  
} // end of setup()

void loop(){

 homeSpan.poll(); 

} // end of loop()
```

如你所见，不需要为任何对象命名，也不需要指定任何 HAP 参数，例如格式类型、UUID 代码等。  不过，实例化对象的*顺序*至关重要。  特征会自动与最后实例化的服务关联，而服务会自动与最后实例化的配件关联。

> :heavy_check_mark: HomeSpan 具有全面的错误检查功能。  启动时，HomeSpan 会验证你所实例化的 HAP 配件属性数据库的配置，确保每个配件都具有所有必需的服务，并且每项服务都具有其所有必需的特征。  如果 HomeSpan 发现某个配件缺少必需服务、某个服务缺少必需特征，或者将既非必需也非可选的某项特征添加到了不支持该特征的服务中，HomeSpan 将报告这些错误并停止程序。

事实上，如果尝试运行上述程序，就会发现它无法通过验证。  这是因为每个配件都缺少一项必需的服务和特征 - HAP AccessoryInformation() 服务和 Identify() 特征。  下面是一个简单但完整的示例，展示实现包含单个灯泡的台灯配件所需的全部服务与特征：

```C++
/* HomeSpan Table Lamp Example */

#include "HomeSpan.h"         // include the HomeSpan library

void setup() {     
 
  Serial.begin(115200);       // start the Serial interface
  
  homeSpan.begin();           // initialize HomeSpan

  new SpanAccessory();        // Table Lamp Accessory
 
    new Service::AccessoryInformation();            // HAP requires every Accessory to implement an AccessoryInformation() Service  
      new Characteristic::Identify();                 // HAP requires the AccessoryInformation() Service to include the Identify Characteristic
      new Characteristic::Name("My Lamp");            // Optional Characteristic to provide a name for the Accessory Tile in Home App
        
    new Service::LightBulb();                       // Create the LightBulb() Service
      new Characteristic::On();                       // Characteristic that stores that state of the light bulb: ON or OFF
  
} // end of setup()

void loop(){

 homeSpan.poll(); 

} // end of loop()
```

## 将 HomeSpan 连接至实际电器

上述台灯示例是一个功能完整的 HomeSpan 程序。  如果将其上传至 ESP32 设备并与 HomeKit 配对，会发现“家庭”App 中出现一个名为 "My Lamp" 的新卡片。  该卡片可以操作。  点击一次，会显示灯光打开。  再点击一次，会显示灯光关闭。  当然，现实中并没有发生任何事情 - 尚未编写让 HomeSpan 控制实际灯具的代码。

当点击“家庭”App 中的卡片时，HomeKit 会向 HomeSpan 发送请求，*更新*一个或多个特征。  在上述示例中，点击卡片会使 HomeKit 明确请求将 LightBulb() 服务的 On() 特征更新为 true（开）或 false（关）。  HomeSpan 收到更新一个或多个特征的请求时，不会依次调用代码来分别更新每个特征，而是按各自所属的服务对请求进行分组，并调用相应服务的 `update()` 方法。  这是因为许多服务支持多个在物理意义上相关的特征。  例如，打开灯并将亮度设为 50%，需要更新两个特征（On 和 Brightness）。  在按顺序处理这些请求的系统中，用户必须编写复杂的代码来保存中间状态：如果收到开灯请求，却还不知道紧接着是否会收到设置亮度的请求，就必须判断接下来应如何处理。

HomeSpan 采用的*以服务为中心*的方法，使得实现用于处理更新的代码变得更加容易。  无需编写响应单个特征更新的代码，而是编写响应整个服务更新的代码，并利用相应方法了解哪些特征被请求更新以及它们各自的新值。

每个 HomeSpan 服务都实现一个虚方法 `update()`，默认情况下该方法不执行任何操作。  要实现自己的逻辑，可以使用自己的代码重写 `update()`。  最简单的方法是创建一个派生自需要定制的服务的新服务，并使用自己的 `update()` 方法。  例如，可以如下所示，从 LightBulb 派生一个名为 TableLamp 的新服务：

```C++
struct TableLamp : Service::LightBulb {};
```

在此新的结构体中，可以创建自己的构造函数，并可包含一个或多个参数。  构造函数可以存储一些特定于设备的参数，例如用于驱动继电器（控制台灯开关）的 ESP32 引脚编号。  构造函数还应定义该服务所需的所有特征。  还需要将至少一部分特征对象保存为命名变量，以便稍后在 `update()` 方法中引用。  所有 HomeSpan 特征的基类是 `SpanCharacteristic`，因此创建用于保存 HomeSpan 特征的变量的一种方法是将其定义为 ``SpanCharacteristic *``，然后在构造函数中使用 `new` 和特定的特征对其进行实例化。  综合以上内容，目前我们得到：

```C++
struct TableLamp : Service::LightBulb {

  int lampPin;                               // store the pin number connected to a hypothetical relay that turns the Table Lamp on/off
  SpanCharacteristic *lampPower;             // store a reference to a generic SpanCharacteristic that will be instantiated as the On() Characteristic in the constructor()
  
  TableLamp(int lampPin) : Service::LightBulb() {       // constructor() method for TableLamp defined with one parameter.  Note we also call the constructor() method for the LightBulb Service.

    lampPower=new Characteristic::On();      // instantiate the On() Characteristic and save it as lampPower
    this->lampPin=lampPin;                   // save the pin number for the hypothetical relay
    pinMode(lampPin,OUTPUT);                 // configure the pin as an output using the standard Arduino pinMode function                       
    
  } // end constructor
};
```

现在可以实现 `update()` 方法了。  虽然 `update()` 不接受任何参数，但它确实具有布尔返回值，让 HomeKit 知道更新台灯的请求是成功（true）还是失败（false）。  在 `update()` 方法中，可以访问服务中的所有特征，此时仅包含我们命名为 lampPower 的 On() 特征。  HomeSpan 特征实现多种方法，提供有关特征状态、是否有更新请求，以及更新值应是什么的信息。  因为我们的 TableLamp 服务仅定义了一个特征，所以每当调用 `update()` 时，就必定存在 HomeKit 对 On() 特征的更新请求，无需检查它是否正在被更新。  不过，确实需要知道 HomeKit 请求的值。  要获取此值，使用 `getNewVal()` 方法，如 `lampPower->getNewVal()`。  它返回 HomeKit 请求的 On() 特征新值。  该值为 true（1）或 false（0），具体取决于 HomeKit 希望打开还是关闭灯具。  因此可以使用此值相应地更新 lampPin。  现在，完整的 TableLamp 服务如下所示：

```C++
struct TableLamp : Service::LightBulb {

  int lampPin;                               // store the pin number connected to a hypothetical relay that turns the Table Lamp on/off
  SpanCharacteristic *lampPower;             // store a reference to a generic SpanCharacteristic that will be instantiated as the On() Characteristic in the constructor()
  
  TableLamp(int lampPin) : Service::LightBulb() {       // constructor() method for TableLamp defined with one parameter.  Note we also call the constructor() method for the LightBulb Service.

    lampPower=new Characteristic::On();      // instantiate the On() Characteristic and save it as lampPower
    this->lampPin=lampPin;                   // save the pin number for the hypothetical relay
    pinMode(lampPin,OUTPUT);                 // configure the pin as an output using the standard Arduino pinMode function                       
    
  } // end constructor()
  
  boolean update() override {                          // update() method

    digitalWrite(lampPin,lampPower->getNewVal());      // use standard Arduino digitalWrite function to change the ledPin to either high or low based on the value requested by HomeKit
   
    return(true);                            // return true to let HomeKit (and the Home App Client) know the update was successful
  
  } // end update()
  
};
```

最后，将派生的 TableLamp 服务放到原始程序之前，并将通用 LightBulb() 服务和 On() 特征的实例化代码：

```C++
new Service::LightBulb();                       // Create the Light Bulb Service
  new Characteristic::On();                       // Characteristic that stores that state of the light bulb: ON or OFF
```

替换为如下 TableLamp 服务的实例化代码：

```C++
new TableLamp(17);
```

其中，17 指定与用于打开和关闭台灯的假设继电器相连的 ESP32 引脚编号。

下面完整展示用于控制台灯的 HomeSpan 程序。  请注意，也可在 Arduino IDE 的 [*File → Examples → HomeSpan → Other Examples → TableLamp*](../examples/Other%20Examples/TableLamp)（文件 → 示例 → HomeSpan → 其他示例 → TableLamp）中找到此示例。

```C++
#include "HomeSpan.h"         // include the HomeSpan library

struct TableLamp : Service::LightBulb {

  int lampPin;                               // store the pin number connected to a hypothetical relay that turns the Table Lamp on/off
  SpanCharacteristic *lampPower;             // store a reference to a generic SpanCharacteristic that will be instantiated as the On() Characteristic in the constructor()
  
  TableLamp(int lampPin) : Service::LightBulb() {       // constructor() method for TableLamp defined with one parameter.  Note we also call the constructor() method for the LightBulb Service.

    lampPower=new Characteristic::On();      // instantiate the On() Characteristic and save it as lampPower
    this->lampPin=lampPin;                   // save the pin number for the hypothetical relay
    pinMode(lampPin,OUTPUT);                 // configure the pin as an output using the standard Arduino pinMode function                       
    
  } // end constructor()
  
  boolean update() override {                          // update() method

    digitalWrite(lampPin,lampPower->getNewVal());      // use standard Arduino digitalWrite function to change the ledPin to either high or low based on the value requested by HomeKit
   
    return(true);                            // return true to let HomeKit (and the Home App Client) know the update was successful
  
  } // end update()
  
};

/////////////////////

void setup() {     
 
  Serial.begin(115200);       // start the Serial interface
  
  homeSpan.begin();           // initialize HomeSpan

  new SpanAccessory();        // Table Lamp Accessory
  
    new Service::AccessoryInformation();            // HAP requires every Accessory to implement an AccessoryInformation() Service  
      new Characteristic::Identify();                 // HAP requires the AccessoryInformation() Service to include the Identify Characteristic
      new Characteristic::Name("My Lamp");            // Optional Characteristic to provide a name for the Accessory Tile in Home App
        
    new TableLamp(17);                              // instantiate the TableLamp Service (defined above) with lampPin set to 17
  
} // end of setup()

void loop(){

 homeSpan.poll(); 

} // end of loop()
```

此功能完整的示例可以直接上传至 ESP32 设备，用于操作通过继电器连接到引脚 17 的假设台灯。  或者，可以直接将 LED 连接至引脚 17，看看它如何工作！  恭喜，你已创建了第一个 HomeSpan 程序。

## 多文件程序

将 TableLamp 的所有功能封装到单个结构体中，意味着可以将 TableLamp 代码存储在单独的文件中。  由于 TableLamp 表示 HAP 通用 LightBulb 服务的*特定设备*实现，建议的惯例是给所有此类结构体添加 DEV_ 前缀，并将它们放入具有类似 DEV_ 前缀的 \*.h 文件中。  例如，我们会将 `struct TableLamp` 更改为 `struct DEV_TableLamp`，并将其代码放到名为 *DEV_TableLamp.h* 的单独文件中。使用时只需在 \*.ino 程序文件中添加 `#include "DEV_TableLamp.h"`，通常位于 `#include "HomeSpan.h"` 之后。

通过此方式，可以为实际灯具、吊扇、窗帘、车库门开门器，甚至是一系列用于控制特定电器的开关创建特定设备结构体的“库”。  通过将每个结构体（或一组相关结构体）存储在其各自的 DEV_\*.h 文件中，并为其构造函数撰写清晰的文档，同时仅包含特定 HomeSpan 程序所需的设备专用结构体，可提高整体的可读性、可移植性和可复用性。  你会发现 HomeSpan 的整个教程示例程序均遵循此惯例。 

# 进一步探索

虽然上述示例很好地说明了基本 HomeSpan 程序的工作方式，但只触及 HomeSpan 部分功能的表面。  学习 HomeSpan 全套功能的最佳方法是探索 [HomeSpan 教程](Tutorials.md)，可以在 GitHub 上在线学习，或在 Arduino IDE 中打开各教程示例程序。  更推荐后一种方法，因为还可以编译并将教程示例程序上传到设备，观察它们的实际运行效果。

此外，应通读 [HomeSpan API 参考](Reference.md) 页面，以了解每个 HomeSpan 对象、结构体、方法和函数的完整细节，其中包括任何教程都未涉及的一些较少使用的函数。

最后，别忘了访问 [HomeSpan 命令行接口 (CLI)](CLI.md) 页面。  可以在 HomeSpan CLI 中找到实时诊断信息，并监控设备状态。  最重要的是，HomeSpan CLI 用于为设备配置家庭网络的 WiFi 凭据和 HomeKit 设置代码，从而将设备与你的家庭配对。

---

[↩️](../README.md#resources) 返回欢迎页面
