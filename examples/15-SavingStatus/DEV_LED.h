
////////////////////////////////////
//   设备专用 LED 服务            //
////////////////////////////////////

struct DEV_DimmableLED : Service::LightBulb {       // 可调光 LED

  // 此版本的可调光 LED 服务包含一个按钮，可用来打开或关闭 LED。LED 的电源状态和亮度状态均存储在 NVS 中，以便设备重启时还原。
  
  LedPin *LED;                                      // 对 LedPin 的引用
  SpanCharacteristic *power;                        // 对 On() 特征的引用
  SpanCharacteristic *level;                        // 对 Brightness() 特征的引用
 
  DEV_DimmableLED(int ledPin, int buttonPin) : Service::LightBulb(){

    power=new Characteristic::On(0,true);           // 新增！第二个参数为 true，因此 On() 特征的值（初始设为 0）将保存至 NVS
    level=new Characteristic::Brightness(5,true);   // 新增！第二个参数为 true，因此 Brightness() 特征的值（初始设为 5）将保存至 NVS

    new SpanButton(buttonPin);                      // 创建新的 SpanButton，使用引脚 "buttonPin" 上的按钮控制电源

    this->LED=new LedPin(ledPin);                   // 配置 PWM LED，使其输出到引脚 "ledPin"

    LOG0("Configuring Dimmable LED: Pin=%d\n",LED->getPin());    // 初始化消息

    LED->set(power->getVal()*level->getVal());      // 新增！重要：启动时将 LED 设置为初始状态。请注意，这里使用 getVal()，因为实例化时已设置值。
    
  } // 构造函数结束

  boolean update() override {                              // update() 方法

    LOG1("Updating Dimmable LED on pin=%d  Current Power=%s  Current Brightness=%d%%  |",LED->getPin(),power->getVal()?"ON":"OFF",level->getVal());
  
    if(power->updated())
      LOG1("  New Power=%s",power->getNewVal()?"ON":"OFF");

    if(level->updated())
      LOG1("  New Brightness=%d%%",level->getNewVal()); 

    LOG1("\n");
    
    LED->set(power->getNewVal()*level->getNewVal());       // 更新实际 LED，以反映新的值
   
    return(true);                               // 返回 true
  
  } // update() 结束

  void button(int pin, int pressType) override {

    if(pressType==SpanButton::SINGLE){                      // 仅响应单击
      power->setVal(1-power->getVal());                     // 切换电源特征的值
      LED->set(power->getVal()*level->getVal());            // 更新实际 LED，以反映新的值
    }   

  } // button() 结束

};
      
//////////////////////////////////
