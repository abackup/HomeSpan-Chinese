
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
    
    LOG0("Configuring On/Off LED: Pin=");       // 初始化消息
    LOG0(ledPin);
    LOG0("\n");

  } // 构造函数结束

  boolean update() override {                   // update() 方法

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

    LOG0("Configuring Dimmable LED: Pin=%d\n",pin);    // 初始化消息

    this->ledPin=new LedPin(pin);                   // 配置 PWM LED，使其输出到指定引脚
    
  } // 构造函数结束

  boolean update() override {                       // update() 方法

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

// 下方是用于控制共阴极 RGB LED 的新 DEV_RgbLED() 服务

struct DEV_RgbLED : Service::LightBulb {       // RGB LED（共阴极）

  LedPin *redPin, *greenPin, *bluePin;
  
  SpanCharacteristic *power;                   // On 特征的引用
  SpanCharacteristic *H;                       // Hue 特征的引用
  SpanCharacteristic *S;                       // Saturation 特征的引用
  SpanCharacteristic *V;                       // Brightness 特征的引用
  
  DEV_RgbLED(int red_pin, int green_pin, int blue_pin) : Service::LightBulb(){       // constructor() 方法

    power=new Characteristic::On();                    
    H=new Characteristic::Hue(0);              // 实例化 Hue 特征，将初始值设为 360 范围内的 0
    S=new Characteristic::Saturation(0);       // 实例化 Saturation 特征，将初始值设为 0%
    V=new Characteristic::Brightness(100);     // 实例化 Brightness 特征，将初始值设为 100%
    
    this->redPin=new LedPin(red_pin);          // 配置 PWM LED，使其输出到红色引脚
    this->greenPin=new LedPin(green_pin);      // 配置 PWM LED，使其输出到绿色引脚
    this->bluePin=new LedPin(blue_pin);        // 配置 PWM LED，使其输出到蓝色引脚
 
    LOG0("Configuring RGB LED: Pins=(%d,%d,%d)\n",redPin->getPin(),greenPin->getPin(),bluePin->getPin());
    
  } // 构造函数结束

  boolean update() override {                  // update() 方法

    boolean p;
    float v, h, s, r, g, b;

    h=H->getVal<float>();                      // 获取并存储全部当前值。注意使用 <float> 模板正确读取值
    s=S->getVal<float>();
    v=V->getVal<float>();                      // 虽然 H 和 S 在 HAP 中定义为 FLOAT，V（即亮度）定义为 INT，但会进行适当的类型转换
    p=power->getVal();

    LOG1("Updating RGB LED: Pins=(%d,%d,%d): ",redPin->getPin(),greenPin->getPin(),bluePin->getPin());

    if(power->updated()){
      p=power->getNewVal();
      LOG1("Power=%s->%s, ", power->getVal()?"ON":"OFF", p?"ON":"OFF");
    } else {
      LOG1("Power=%s, ",p?"ON":"OFF");
    }
      
    if(H->updated()){
      h=H->getNewVal<float>();
      LOG1("H=%.0f->%.0f, ",H->getVal<float>(),h);
    } else {
      LOG1("H=%.0f, ",h);
    }

    if(S->updated()){
      s=S->getNewVal<float>();
      LOG1("S=%.0f->%.0f, ",S->getVal<float>(),s);
    } else {
      LOG1("S=%.0f, ",s);
    }

    if(V->updated()){
      v=V->getNewVal<float>();
      LOG1("V=%.0f->%.0f  ",V->getVal<float>(),v);
    } else {
      LOG1("V=%.0f  ",v);
    }

    // 此处调用 LedPin 的静态函数，将 HSV 转换为 RGB。
    // 参数必须全部为浮点数，取值范围为 H[0,360]、S[0,1] 和 V[0,1]
    // 返回的 R、G、B 取值范围也为 [0,1]

    LedPin::HSVtoRGB(h,s/100.0,v/100.0,&r,&g,&b);   // 由于 HomeKit 以百分比提供 S 和 V，因此除以 100 进行缩放

    int R, G, B;

    R=p*r*100;                                      // 由于 LedPin 使用百分比，因此乘以 100 还原比例，并乘以电源状态（0 或 1）
    G=p*g*100;
    B=p*b*100;

    LOG1("RGB=(%d,%d,%d)\n",R,G,B);

    redPin->set(R);                      // 使用新值更新每个 ledPin
    greenPin->set(G);    
    bluePin->set(B);    
      
    return(true);                               // 返回 true
  
  } // update() 结束
};
      
//////////////////////////////////
