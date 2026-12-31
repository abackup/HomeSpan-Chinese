
////////////////////////////////////
//   设备专属 LED 服务            //
////////////////////////////////////

// 在这里定义新的 LED 服务！

struct DEV_LED : Service::LightBulb {               // 首先从 HomeSpan LightBulb 服务创建派生类

  int ledPin;                                       // 此变量存储为该 LED 定义的引脚编号
  SpanCharacteristic *power;                        // 此处创建名为 "power" 的 SpanCharacteristic 通用指针，下文会使用它

  // 接下来定义 DEV_LED 的构造函数。注意它接受一个参数 ledPin，用于指定 LED 所连接的引脚。
  
  DEV_LED(int ledPin) : Service::LightBulb(){

    power=new Characteristic::On();                 // 在此创建之前在 setup() 中定义的 On 特征。将其存入上述指针，供下文使用
    this->ledPin=ledPin;                            // 不要忘记保存 ledPin……
    pinMode(ledPin,OUTPUT);                         // ……并将 ledPin 的模式设置为 OUTPUT（标准 Arduino 函数）
    
  } // 构造函数结束

  // 最后重写默认 update() 方法，加入实际开关 LED 的指令。注意 update() 返回 boolean 类型

  boolean update() override {            

    digitalWrite(ledPin,power->getNewVal());        // 使用标准 Arduino 函数，根据调用 power->getNewVal() 的返回值开关 ledPin（详见下文）
   
    return(true);                                   // 返回 true 表示更新成功（若因某种原因无法点亮 LED，则编写代码返回 false）
  
  } // update() 结束
};
      
//////////////////////////////////

// update() 的工作原理：
// ------------------
//
// 每当 HomeKit 控制器请求 HomeSpan 更新特征时，HomeSpan 调用包含该特征的服务的 update() 方法。
// 即使请求更新此服务中的多个特征，也只调用一次。例如，如果要求 HomeKit 打开灯具并设置为 50% 亮度，它可能向 HomeSpan 发送两个请求：
// 一个将 LightBulb 服务的 On() 特征由 "false" 更新为 "true"，另一个将同一服务的 Brightness() 特征更新为 50。这样很低效，并且要求用户对同一服务处理多次更新。
//
// 因此，HomeSpan 将两个请求合并为对服务本身 update() 的一次调用，可同时处理所有发生变化的特征。
// 在上述示例中只需处理单个特征，因此意义不大。但后续示例会展示多特征的工作方式。

// 如何访问特征的新值和当前值
// -------------------------------------------------------
//
// HomeSpan 将特征的值存储在联合体结构中，支持不同类型（如浮点数、布尔值等）。每种特征的具体类型均由 HAP 定义。
// 查找一个特征是 uint8 还是 uint16 可能很繁琐，因此 HomeSpan 将所有这些细节抽象出来。由于 C++ 遵循严格的变量类型规则，这是通过模板方法实现的。每个特征支持以下两种方法：
//
// getVal<type>()     - 转换成 "type" 类型后返回特征的当前值
// getNewVal<type>()  - 转换成 "type" 类型后返回特征的新值（即待更新的值）
//
// 例如，无论 HomeSpan 如何存储该值，MyChar->getVal<int>() 都会将 SpanCharacteristic MyChar 的当前值作为 int 返回。
// 同样，MyChar->getVal<double>() 返回 double 类型的值，即使以布尔值存储（此时将得到 0.00 或 1.00）。
// 当然，必须了解预期值的范围，以免尝试用 getVal<uint8_t>() 读取以 2 字节 int 存储的值。
// 不过，如果 HAP 要求特征以 float 存储，但值的范围严格为 0 到 100，步长为 1，则完全可以使用 getVal<int>() 访问该值。
// 只需了解取值范围及步长，即可确定能否以 <int> 甚至 <uint8_t> 访问。
//
// 由于大多数特征值都能正确转换为 int，不指定模板参数时，getVal 和 getNewVal 都默认使用 <int>。
// 如上所示，只需调用 power->getNewVal()，即可读取 HomeKit 请求为名为 "power" 的 On() 特征设置的新值。
// 由于未指定模板参数，getNewVal() 返回 int。而 On() 特征原生以 boolean 存储，所以 getNewVal() 会返回 0 或 1，取决于 HomeKit 请求关闭还是开启该特征。
//
// 你可能还注意到，上述示例使用了 getNewVal()，但未在任何地方使用 getVal()。这是因为 HomeKit 请求开启或关闭 LED 时，我们很清楚该执行什么操作。
// LED 的当前状态（开启或关闭）无关紧要。在后续示例中会看到设备的当前状态确实重要的情况，此时需要同时访问当前值和新值。
//
// 最后，还有一个特征方法未在上文使用，但在后续示例中会用到：updated()。它返回布尔值，指示 HomeKit 是否请求更新特征。若是，getNewVal() 会包含该特征的目标新值。
// 如上述服务只有一个特征，就无需使用 power->updated() 判断 "power" 是否更新，因为调用服务的 update() 方法本身就意味着 HomeKit 请求更新，而唯一可更新的就是 "power"。
// 但对于有两个或更多特征的服务，调用 update() 时可能只请求更新其中部分特征。updated() 方法将在后续的多特征示例中发挥作用。

// 底层机制：update() 返回代码的用途
// ------------------------------------------------------
//
// HAP 要求尝试更新每个特征的值时返回特殊的 HAP 状态码。HomeSpan 会自动处理大多数错误，例如未找到特征或请求更新只读特征。这些情况下甚至不会调用 update()。
// 如果调用了该方法，HomeSpan 需要为该服务中的每个待更新特征返回 HAP 状态码。返回 "true" 会告知 HomeSpan 请求的 newValues 有效，且你已对物理设备执行所需的更新。
// 收到 true 返回值后，HomeSpan 将 "newValue" 数据元素复制到当前 "value" 数据元素中，从而更新特征本身。随后 HomeSpan 向 HomeKit 发送表示 "OK" 的 HAP 代码，告知控制器请求的新值已成功处理。
// HomeKit 在任何时候都不会要求或允许 HomeSpan 发送用于表示特征中数据的数据值。请求更新时，HomeKit 仅期待 OK HAP 状态码或其他代表错误的状态码。
// 要使 HomeSpan 向控制器发送错误代码，表明无法成功处理更新，只需让 update() 返回 "false"。HomeSpan 会将 "false" 转换为表示 "UNABLE" 的 HAP 状态码，使控制器显示设备没有响应。

// 由于 HomeSpan 或 HomeKit 本身事先完成大量检查，需要返回 "false" 的情况很少。例如 HomeKit 不允许使用控制器甚至 Siri，将 LightBulb 的亮度调到指定允许范围之外。
// 因此，收到的任何 update() 请求都只应包含在允许范围内的 newValue 数据元素。
//
