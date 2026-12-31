
////////////////////////////////////
//   设备专属 LED 服务            //
////////////////////////////////////

struct DEV_DimmableLED : Service::LightBulb {       // 可调光 LED

  // 此版本的可调光 LED 服务与示例 6 中上次使用的服务类似，但现在支持三个实体按钮来执行以下操作：
  //
  // 电源按钮：短按切换电源开启/关闭；长按保存当前亮度为收藏亮度；双击将亮度设为收藏亮度
  // 提高亮度按钮：短按提高亮度 1%；长按提高亮度 10%；双击将亮度提高至最大值
  // 降低亮度按钮：短按降低亮度 1%；长按降低亮度 10%；双击将亮度降低至最小值
  
  LedPin *ledPin;                                   // 指向 LED 引脚的引用
  int powerPin;                                     // NEW! 连接用于打开/关闭 LED 的按钮的引脚
  int raisePin;                                     // NEW! 连接用于提高亮度的按钮的引脚
  int lowerPin;                                     // NEW! 连接用于降低亮度的按钮的引脚
  SpanCharacteristic *power;                        // 指向 On 特征的引用
  SpanCharacteristic *level;                        // 指向亮度特征的引用
  int favoriteLevel=50;                             // NEW! 跟踪“收藏”亮度

  // NEW! 构造函数包含三个额外参数，用于指定电源、提高亮度以及降低亮度按钮的引脚编号
  
  DEV_DimmableLED(int pin, int powerPin, int raisePin, int lowerPin) : Service::LightBulb(){

    power=new Characteristic::On();     
                
    level=new Characteristic::Brightness(favoriteLevel);       // 初始值等于收藏亮度的亮度特征

    // NEW! 下面创建三个 SpanButton() 对象。第一个按要求指定引脚编号，但让 SpanButton() 使用 LONG（2000 ms）、SINGLE（5 ms）和 DOUBLE（200 ms）的默认值。
    // 第二个和第三个则将默认 LONG 时间改为 500 ms，这适合重复提高或降低亮度。由于未指定 triggerType，SpanButton 使用默认值 TRIGGER_ON_TOUCH，适用于按下时将引脚连接到 GROUND 的按钮。
    
    // 所有提高/降低亮度、打开/关闭电源以及设置/重置收藏亮度的逻辑均在下方 button() 方法中。

    new SpanButton(powerPin);                       // NEW! 创建新的 SpanButton，使用引脚 "powerPin" 上的按钮控制电源
    new SpanButton(raisePin,500);                   // NEW! 创建新的 SpanButton，使用引脚 "raisePin" 上的按钮提高亮度
    new SpanButton(lowerPin,500);                   // NEW! 创建新的 SpanButton，使用引脚 "lowerPin" 上的按钮降低亮度

    this->powerPin=powerPin;                        // NEW! 保存电源按钮引脚编号
    this->raisePin=raisePin;                        // NEW! 保存提高亮度按钮引脚编号
    this->lowerPin=lowerPin;                        // NEW! 保存降低亮度按钮引脚编号
    this->ledPin=new LedPin(pin);                   // 配置 PWM LED 输出至指定引脚

    LOG0("Configuring Dimmable LED: Pin=%d\n",ledPin->getPin()); // 初始化消息
    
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

  // NEW! 此处是定义所有按钮操作的 button() 方法。请注意其签名以及 "override" 关键字的用法

  void button(int pin, int pressType) override {

    LOG1("Found button press on pin: %d  type: %s\n",pin,pressType==SpanButton::LONG?"LONG":(pressType==SpanButton::SINGLE)?"SINGLE":"DOUBLE");

    int newLevel;

    if(pin==powerPin){
      if(pressType==SpanButton::SINGLE){            // 如果单击电源按钮……
        power->setVal(1-power->getVal());           // ……切换电源特征的值
      } else
      
      if(pressType==SpanButton::DOUBLE){            // 如果双击电源按钮……
        power->setVal(1);                           // ……开启电源
        level->setVal(favoriteLevel);               // ……并将亮度设为收藏亮度
      } else
      
      if(pressType==SpanButton::LONG) {             // 如果长按电源按钮……
        favoriteLevel=level->getVal();                          // ……保存当前亮度
        LOG1("Saved new brightness level=%d\n",favoriteLevel);  // ……并输出日志消息

        ledPin->set((1-power->getVal())*level->getVal());       // 让 LED 闪烁，以指示新亮度已保存
        delay(100);
        ledPin->set((1-power->getVal())*level->getVal());
      }
      
    } else

    if(pin==raisePin){                                                   
      if(pressType==SpanButton::DOUBLE){            // 如果双击提高亮度按钮……
        power->setVal(1);                           // ……开启电源
        level->setVal(100);                         // ……并将亮度设为最大值
      } else {
      
      newLevel=level->getVal()+(pressType==SpanButton::LONG?10:1);   // 获取当前亮度，并提高 10%（LONG）或 1%（SINGLE）
      if(newLevel>100)                                               // 不允许新亮度超过最大值 100%
        newLevel=100;
      level->setVal(newLevel);                                       // 将亮度特征的值设为这一新亮度
      }
      
    } else

    if(pin==lowerPin){                                                   
      if(pressType==SpanButton::DOUBLE){            // 如果双击降低亮度按钮……
        power->setVal(1);                           // ……开启电源
        level->setVal(5);                           // ……并将亮度设为最小值
      } else {
      
      newLevel=level->getVal()-(pressType==SpanButton::LONG?10:1);   // 获取当前亮度，并降低 10%（LONG）或 1%（SINGLE）
      if(newLevel<5)                                                 // 不允许新亮度低于最小值 5%
        newLevel=5;
      level->setVal(newLevel);                                       // 将亮度特征的值设为这一新亮度
      }

    }

    // 不要忘记为实际 LED 设置新的电源和亮度，上面的代码本身仅会更改 HomeKit 中的特征值！还需要对实际 LED 本身执行操作。
    
    // 注意，下面这一行与上方 update() 方法中使用的 ledPin->set 函数类似，但并不相同。在 update() 方法中，我们使用 getNewVal()，因为要更改 LED，使其符合用户通过 HomeKit 控制器请求的新值。
    // 在 update() 方法中不需要（也不能）使用 setVal() 修改这些值，因为只要在 update() 方法结束时返回 StatusCode::OK，HomeSpan 就会自动完成此操作。
    
    // 但是在 button() 方法中，getNewVal() 没有意义，因为 HomeKit 并非为了响应来自 HomeKit 控制器界面的用户请求而调用 button() 方法。
    // 我们是在响应 SINGLE、DOUBLE 和 LONG SpanButton 请求时，使用 setVal() 手动更改一个或多个特征的值。这些更改即时生效，因此可以随后调用 getVal() 获取新值，如下所示。
    // 与往常一样，HomeSpan 会向所有已注册的 HomeKit 控制器发送事件通知，告知通过 setVal() 进行的任何变更。
    
    ledPin->set(power->getVal()*level->getVal());       // 更新实际 LED，以反映新值

  }

};
      
//////////////////////////////////
