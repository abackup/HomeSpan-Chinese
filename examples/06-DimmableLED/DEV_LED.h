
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
    
  } // 构造函数结束

  boolean update(){                              // update() 方法

    digitalWrite(ledPin,power->getNewVal());      
   
    return(true);                               // 返回 true
  
  } // update() 结束
};
      
//////////////////////////////////

// 下面是定义 DEV_DimmableLED 的新代码 - 相对前面的更改已在注释中标明

struct DEV_DimmableLED : Service::LightBulb {       // 可调光 LED

  LedPin *ledPin;                                   // 新增！创建对下文实例化的 LED 引脚的引用
  SpanCharacteristic *power;                        // On 特征的引用
  SpanCharacteristic *level;                        // 新增！创建对下文实例化的 Brightness 特征的引用
  
  DEV_DimmableLED(int pin) : Service::LightBulb(){       // constructor() 方法

    power=new Characteristic::On();     
                
    level=new Characteristic::Brightness(50);       // 新增！实例化 Brightness 特征并将初始值设为 50%（与示例 4 相同）
    level->setRange(0,100,10);                      // 新增！将 Brightness 范围设置为最小 0%、最大 100%，步长 10%

    this->ledPin=new LedPin(pin);                   // 新增！配置 PWM LED，使其输出到指定引脚。注意不需要提前调用 pinMode()
    
  } // 构造函数结束

  boolean update() override {                       // update() 方法

    // 此处通过调用 ledPin->set(brightness) 设置 LED 亮度，其中 brightness=0-100。
    // 注意，HomeKit 分别设置 LightBulb 的开关状态和亮度，意味着 HomeKit 可以请求关闭 LightBulb，但仍保留亮度等级，以便重新打开 LightBulb 时无需再次发送亮度等级。
    
    // 将 On() 特征的 newValue（"power"，boolean 类型）与 Brightness() 特征的 newValue（"level"，int 类型）相乘，是实现控制 LED 电平逻辑的简便方法：
    // LightBulb 关闭时电平设为零，开启时电平设为当前亮度等级。
    
    ledPin->set(power->getNewVal()*level->getNewVal());    
   
    return(true);                               // 返回 true
  
  } // update() 结束
};
      
//////////////////////////////////
