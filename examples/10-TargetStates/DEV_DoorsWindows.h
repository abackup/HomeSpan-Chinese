
////////////////////////////////////
//   设备专属 LED 服务            //
////////////////////////////////////

struct DEV_GarageDoor : Service::GarageDoorOpener {    // 车库门开启装置

  Characteristic::CurrentDoorState *current;           // 指向当前门状态特征的引用（车库门开启装置专属）
  Characteristic::TargetDoorState *target;             // 指向目标门状态特征的引用（车库门开启装置专属）
  SpanCharacteristic *obstruction;                     // 指向障碍物检测特征的引用（车库门开启装置专属）

  DEV_GarageDoor() : Service::GarageDoorOpener(){      // constructor() 方法

    // 下面使用枚举常量而非整数设置特征值。使用枚举常量意味着无需记住各状态的整数代码。
    // 可在 HomeSpan 的服务与特征页面中查看所有可用枚举常量的完整列表。请注意，使用枚举常量是可选的，始终可以改用表示各状态的整数代码。
        
    current=new Characteristic::CurrentDoorState(Characteristic::CurrentDoorState::CLOSED);      // 在此使用常量 "CLOSED" 的完全限定名称
    target=new Characteristic::TargetDoorState(target->CLOSED);                                  // 在此使用对象名称而非完全限定名称（输入内容少得多）

    // 下面必须使用枚举常量的完全限定名称，不可使用 "obstruction->NOT_DETECTED"。为什么？
    // 因为上方将 "obstruction" 声明为指向通用 SpanCharacteristic 的指针，而不是指向更具体的 Characteristic::ObstructionDetected 的指针。两种方式都可以，只是编程偏好的问题（本程序同时使用了两种约定）。
    // 但是，使用 SpanCharacteristic 声明包含枚举常量的特征的缺点是对象本身无法识别这些常量，因为所有枚举常量均唯一定义于各自特定的特征类中，
    // 而非定义于作为所有特定特征派生基类的通用 SpanCharacteristic 中。
    
    obstruction=new Characteristic::ObstructionDetected(Characteristic::ObstructionDetected::NOT_DETECTED);   // 此方式可行
//  obstruction=new Characteristic::ObstructionDetected(obstruction->NOT_DETECTED);                           // 此方式会产生编译错误（可以尝试）
    
    LOG0("Configuring Garage Door Opener\n");   // 初始化消息

  } // 构造函数结束

  boolean update() override {                       // update() 方法

    if(target->getNewVal()==target->OPEN){          // HomeKit 请求将门置于 OPEN 位置
      LOG1("Opening Garage Door\n");
      current->setVal(current->OPENING);            // 将当前状态值设为 OPENING
      obstruction->setVal(false);                   // 清除先前检测到的所有障碍物；注意这里没有使用枚举常量
    } else {
      LOG1("Closing Garage Door\n");                // 否则，HomeKit 必然是请求将门置于 CLOSED 位置
      current->setVal(current->CLOSING);            // 将当前状态值设为 CLOSING
      obstruction->setVal(false);                   // 清除先前检测到的所有障碍物
    }
    
    return(true);                               // 返回 true
  
  } // update() 结束

  void loop() override {                           // loop() 方法

    if(current->getVal()==target->getVal())        // 如果当前状态与目标状态一致，则无需操作，退出 loop()
      return;

    if(current->getVal()==current->CLOSING && random(100000)==0){    // 在此模拟随机障碍物，但仅在门正在关闭（而非打开）时
      current->setVal(current->STOPPED);                             // 如果触发模拟的障碍物，则将当前状态设置为 STOPPED
      obstruction->setVal(true);                                     // 并将障碍物检测状态设为 true
      LOG1("Garage Door Obstruction Detected!\n");
    }

    if(current->getVal()==current->STOPPED)                          // 如果当前状态为停止，则无需执行其他操作，退出 loop()
      return;

    // 只有当门处于正在打开或正在关闭的状态时，才会执行最后这段代码。
    // 如果存在障碍物，门将“停止”，在 HomeKit 控制器请求新的打开或关闭操作之前不会再启动。

    if(target->timeVal()>5000){                    // 通过监测自目标状态上次修改以来的时间，模拟需要 5 秒完成操作的车库门
      current->setVal(target->getVal());           // 将当前状态设置为目标状态

      LOG1("Garage Door %s\n",(target->getVal()==target->OPEN)?"OPEN":"CLOSED");
    }
       
  } // loop() 结束
  
};

////////////////////////////////////

struct DEV_WindowShade : Service::WindowCovering {     // 具有保持功能的电动窗帘

  SpanCharacteristic *current;                     // 指向“通用”当前位置特征的引用（由多种不同服务使用）
  SpanCharacteristic *target;                      // 指向“通用”目标位置特征的引用（由多种不同服务使用）

  DEV_WindowShade() : Service::WindowCovering(){       // constructor() 方法
        
    current=new Characteristic::CurrentPosition(0);     // 窗帘的位置范围从 0（完全降下）到 100（完全升起）
    target=new Characteristic::TargetPosition(0);       // 窗帘的位置范围从 0（完全降下）到 100（完全升起）
    target->setRange(0,100,10);                         // 将允许的目标位置范围设置为 0-100，步长为 10
        
    LOG0("Configuring Motorized Window Shade\n");   // 初始化消息

  } // 构造函数结束

  boolean update() override {                       // update() 方法

    if(target->getNewVal()>current->getVal()){      // 如果请求的目标位置大于当前位置，仅记录一条“升起”消息
      LOG1("Raising Shade\n");                      // ** 无需执行其他操作；HomeKit 会跟踪当前位置，因此知道需要升起
    } else 
    if(target->getNewVal()<current->getVal()){      // 如果请求的目标位置小于当前位置，仅记录一条“升起”消息
      LOG1("Lowering Shade\n");                     // ** 无需执行其他操作；HomeKit 会跟踪当前位置，因此知道需要降下
    }
        
    return(true);                               // 返回 true
  
  } // update() 结束

  void loop() override {                            // loop() 方法

    // 这里模拟需要 5 秒才移动至新目标位置的电动窗帘
    
    if(current->getVal()!=target->getVal() && target->timeVal()>5000){          // 若自目标位置上次修改以来已过 5 秒……
      LOG1("Shade now at %d%%\n",target->getVal());
      current->setVal(target->getVal());                                        // ……将当前位置设为与目标位置相等
    }

    // 注意，无需向 HomeKit 连续发送当前位置更新。HomeKit 不显示当前位置，而只是将当前位置值与用户在“家庭”App 中设置的目标位置值进行比较。
    // 若发现当前位置与目标位置一致，就知道窗帘已停止；否则，会根据指定目标位置大于还是小于当前状态，报告窗帘正在升起或降下。
   
  } // loop() 结束
  
};
