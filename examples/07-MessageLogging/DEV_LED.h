
////////////////////////////////////
//   设备专属 LED 服务            //
////////////////////////////////////

struct DEV_LED : Service::LightBulb {               // 开关式 LED

  int ledPin;                                       // 为此 LED 定义的引脚编号
  SpanCharacteristic *power;                        // On 特征的引用
  
  DEV_LED(int ledPin) : Service::LightBulb(){       // constructor() 方法

    power=new Characteristic::On();                 
    this->ledPin=ledPin;                            
    pinMode(ledPin,OUTPUT);                         
    
    // 此处在首次调用构造函数时输出日志消息。
    // 使用 LOG0() 可确保无论日志级别如何，消息始终输出。注意这里使用 LOG() 的单参数形式，因此需多次调用以构成完整消息

    LOG0("Configuring On/Off LED: Pin=");       // 初始化消息
    LOG0(ledPin);
    LOG0("\n");

  } // 构造函数结束

  boolean update() override {                   // update() 方法

    // 此处每当调用 update() 时输出日志消息，当物理设备未按预期运行时，有助于调试。
    // 因为仅用于调试，所以使用 LOG1() 而非 LOG0()。注意可同时输出当前电源设置和新的电源设置。这里再次使用 LOG() 的单参数形式构建此消息

    LOG1("Updating On/Off LED on pin=");
    LOG1(ledPin);
    LOG1(":  Current Power=");
    LOG1(power->getVal()?"ON":"OFF");
    LOG1("  |  New Power=");
    LOG1(power->getNewVal()?"ON":"OFF");
    LOG1("\n");

    digitalWrite(ledPin,power->getNewVal());      
   
    return(true);                               // 返回 true
  
  } // update() 结束
};
      
//////////////////////////////////

struct DEV_DimmableLED : Service::LightBulb {       // 可调光 LED

  LedPin *ledPin;                                   // Led Pin 的引用
  SpanCharacteristic *power;                        // On 特征的引用
  SpanCharacteristic *level;                        // Brightness 特征的引用
  
  DEV_DimmableLED(int pin) : Service::LightBulb(){       // constructor() 方法

    power=new Characteristic::On();     
                
    level=new Characteristic::Brightness(50);       // Brightness 特征的初始值为 50%
    level->setRange(0,100,10);                      // 将 Brightness 范围设为最小 0%、最大 100%，步长 10%

    // 此处再次在首次调用构造函数时输出日志消息。但是这次使用 LOG() 的多参数形式，类似标准 printf() 函数，使代码更加紧凑。

    LOG0("Configuring Dimmable LED: Pin=%d\n",pin);    // 初始化消息

    this->ledPin=new LedPin(pin);                   // 配置 PWM LED，使其输出到指定引脚
    
  } // 构造函数结束

  boolean update() override {                       // update() 方法

    // 注意，由于 Dimmable_LED 有两个可更新特征，HomeKit 可能请求更新任意一个或两者。
    // 可以使用每个特征的 `updated()` 方法，仅当 HomeKit 实际请求更新该特征时才输出消息。
    // 由于服务的至少一个特征发生更新时都会调用 update()，因此调用 `updated()` 方法时，power、level 两者之一或两者均会返回 `true`。

    // 如上所述，使用 LOG() 的多参数形式创建消息。注意，对于 DimmableLED，ledPin 提供 getPin() 方法获取引脚编号，因此不必单独存储编号。

    LOG1("Updating Dimmable LED on pin=%d  Current Power=%s  Current Brightness=%d%%  |",ledPin->getPin(),power->getVal()?"ON":"OFF",level->getVal());
  
    if(power->updated())
      LOG1("  New Power=%s",power->getNewVal()?"ON":"OFF");

    if(level->updated())
      LOG1("  New Brightness=%d%%",level->getNewVal()); 

    LOG1("\n");
    
    ledPin->set(power->getNewVal()*level->getNewVal());    
   
    return(true);                               // 返回 true
  
  } // update() 结束
};
      
//////////////////////////////////
