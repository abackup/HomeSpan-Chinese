
////////////////////////////////////
//   设备专属 LED 服务            //
////////////////////////////////////

// 注意：本示例仅用于演示如何在 HomeSpan 中模拟按钮。该闪烁程序耗时远远超过 HomeSpan 应在 update() 上花费的时间。
// 要查看这对 HomeKit 有何影响，可以尝试将闪烁次数改为 50，或保持 3 次并增加 update() 中的延时时间，使闪烁程序至少耗时 10 秒。
// 激活后，如果 HomeKit 在一定时间内未收到 update() 的返回消息，就会认为该设备无响应。

// 实际应用中，模拟按钮用于非常短的操作，例如驱动红外 LED 或射频发射器向远程设备发送编码。

// 与示例 5 相比，新增和修改的行均标记为 "NEW!"

struct DEV_Blinker : Service::LightBulb {           // LED 闪烁器

  int ledPin;                                       // 为此 LED 定义的引脚编号
  int nBlinks;                                      // NEW! 闪烁次数
  
  SpanCharacteristic *power;                        // 指向 On 特征的引用
  
  DEV_Blinker(int ledPin, int nBlinks) : Service::LightBulb(){       // constructor() 方法

    power=new Characteristic::On();                 
        
    this->ledPin=ledPin;                            
    this->nBlinks=nBlinks;                           // NEW! 闪烁次数
    pinMode(ledPin,OUTPUT);                         
    
    LOG0("Configuring LED Blinker: Pin=%d  Blinks=%d\n",ledPin,nBlinks);   // 初始化消息

  } // 构造函数结束

  boolean update() override {                     // update() 方法

    // NEW! 我们不再根据 newValue 打开或关闭 LED，而是按照指定次数使其闪烁，并在完成后保持关闭状态。
    // 示例 5 中的这一行已删除……
    
    // digitalWrite(ledPin,power->getNewVal());      

    // 并替换为……

    if(power->getNewVal()){                       // 检查确保 HomeKit 正在请求“打开”此设备（否则忽略）

      LOG0("Activating the LED Blinker on pin=%d\n",ledPin);

      for(int i=0;i<nBlinks;i++){                     // 循环执行指定的闪烁次数
        digitalWrite(ledPin,HIGH);                    // 开启引脚
        delay(100);                                   // 等待 100 ms
        digitalWrite(ledPin,LOW);                     // 关闭引脚
        delay(250);                                   // 等待 250 ms
      }
      
    } // 如果 newVal=true

    // 注意，上面的 100ms 和 250ms 延时仅用于演示（从而能看到 LED 闪烁）。
    // 实际应用中，如果控制红外 LED 或射频发射器，整个信号的传输可能总共只需 10ms。
    
    return(true);                               // 返回 true
  
  } // update() 结束

  // NEW! 这里实现了一个很简单的 loop() 方法，检查电源特征是否已“开启”至少 3 秒。若是，就将其值重置为“关闭”（false）。

  void loop() override {

    if(power->getVal() && power->timeVal()>3000){   // 检查 power 是否为 true，且距离上次修改是否已超过 3 秒
      LOG0("Resetting Blinking LED Control\n");     // 日志消息
      power->setVal(false);                         // 将 power 设置为 false
    }      
    
  } // loop() 结束
  
};
      
//////////////////////////////////
