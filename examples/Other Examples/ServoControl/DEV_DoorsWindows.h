
////////////////////////////////////
//   设备专用 LED 服务            //
////////////////////////////////////

struct DEV_WindowShade : Service::WindowCovering {     // 具有保持功能的电动窗帘

  SpanCharacteristic *current;                     // 对通用 CurrentPosition 特征的引用（多种不同服务使用该特征）
  SpanCharacteristic *target;                      // 对通用 TargetPosition 特征的引用（多种不同服务使用该特征）
  SpanCharacteristic *hTiltCurrent;                // 对窗帘水平倾斜角度当前位置的引用
  SpanCharacteristic *hTiltTarget;                 // 对窗帘水平倾斜角度目标位置的引用

  ServoPin *hTiltServo;                            // 用于控制水平倾斜角度的 ServoPin 引用

  DEV_WindowShade(uint8_t hTiltServoPin) : Service::WindowCovering(){       // constructor() 构造函数
        
    current=new Characteristic::CurrentPosition(0);     // 窗帘位置的范围为 0（完全降下）至 100（完全升起）
    target=new Characteristic::TargetPosition(0);       // 窗帘位置的范围为 0（完全降下）至 100（完全升起）
    target->setRange(0,100,10);                         // 将允许的目标位置范围设为 0–100，步进值为 10

    hTiltCurrent=new Characteristic::CurrentHorizontalTiltAngle();      // 倾斜角度以度为单位；HAP 默认范围为 -90 至 +90
    hTiltTarget=new Characteristic::TargetHorizontalTiltAngle();

    // 此处使用 HomeSpan 的 ServoPin 类定义舵机。
    // 完整说明及所有参数的列表请参阅 HomeSpan API 参考。
    
    hTiltServo=new ServoPin(hTiltServoPin);
       
    LOG0("Configuring Motorized Window Shade\n");   // 初始化消息

  } // 构造函数结束

  boolean update() override {                         // update() 方法

    if(target->updated()){                            // 检查窗帘目标位置是否已更新
      if(target->getNewVal()>current->getVal()){      // 如果请求的目标位置大于当前位置，只需记录一条“raise”消息
        LOG1("Raising Shade\n");                      // ** 无需执行其他操作——HomeKit 会跟踪当前位置，因此知道需要升起
      } else 
      if(target->getNewVal()<current->getVal()){      // 如果请求的目标位置小于当前位置，只需记录一条“raise”消息
        LOG1("Lowering Shade\n");                     // ** 无需执行其他操作——HomeKit 会跟踪当前位置，因此知道需要降下
      }
    }

    if(hTiltTarget->updated()){                         // 检查窗帘倾斜角度是否已更新
      hTiltCurrent->setVal(hTiltTarget->getNewVal());   // 将当前倾斜角度设为目标值
      hTiltServo->set(hTiltTarget->getNewVal());        // <--- 使用 ServoPin->set(degrees) 方法更新舵机的实际位置
    }
        
    return(true);                               // 返回 true
  
  } // update() 结束

  void loop() override {                                // loop() 方法

    // 此处模拟窗帘需要 5 秒才能移动到新的目标位置。
    
    if(current->getVal()!=target->getVal() && target->timeVal()>5000){          // 如果目标位置上次修改后已过去 5 秒……
      current->setVal(target->getVal());                                        // ……将当前位置设为目标位置
    }
    
  } // loop() 结束
  
};
