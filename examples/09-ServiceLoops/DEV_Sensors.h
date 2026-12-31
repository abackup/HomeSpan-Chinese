
////////////////////////////////////
//   设备专属 LED 服务            //
////////////////////////////////////

struct DEV_TempSensor : Service::TemperatureSensor {     // 独立温度传感器

  SpanCharacteristic *temp;                         // 指向当前温度特征的引用
  
  DEV_TempSensor() : Service::TemperatureSensor(){       // constructor() 方法
    
    // 首先实例化温度传感器的主要特征，即当前温度，并将初始值设置为 20 度。对于实际传感器，我们会读取实际数值，并用该值初始化。
    // 注意：HomeKit 的所有温度设置均使用摄氏度。HomeKit 会根据 iPhone 的设置，在 HomeKit App 中显示温度。
    // 虽然 HAP 文档包含一个看似允许设备为每项服务指定摄氏或华氏显示方式以覆盖该设置的特征，但它似乎并未按所述方式工作。
    
    temp=new Characteristic::CurrentTemperature(-10.0);        // 实例化当前温度特征
    temp->setRange(-50,100);                                   // 将范围从 HAP 默认的 0-100 扩展到 -50 至 100，以允许负温度
        
    LOG0("Configuring Temperature Sensor\n");                  // 初始化消息

  } // 构造函数结束

  // 接下来创建 loop() 方法。此方法不接受参数，也不返回值。为了模拟实际传感器的温度变化，我们使用 getVal() 函数（以 <float> 为模板参数）读取 temp 特征当前值，
  // 增加 0.5 摄氏度，然后将结果存入名为 "temperature" 的 float 变量。这会模拟每次增加 0.5 摄氏度（略小于 1 华氏度）。
  // 我们将最高温度限制为 35.0°C，之后重置为 10.0 并重新开始。最重要的是，通过 timeVal() 检查自上次修改以来经过的时间，每 5 秒执行一次。

  // 所有操作都发生在 setVal() 所在的行，我们将 temp 特征设置为新的 temperature 值。
  // 这会通知 HomeKit 向所有可用控制器发送事件通知消息，让它们获知新温度。注意，setVal() 不是模板函数，无需将 <float> 指定为模板参数，
  // 因为 setVal() 可以根据指定的参数确定类型。如存在歧义，始终可以显式转换参数类型，例如：setVal((float)temperature)。

  void loop() override {

    if(temp->timeVal()>5000){                               // 检查自上次更新以来经过的时间，仅在大于 5 秒时继续
      float temperature=temp->getVal<float>()+0.5;          // “模拟”半度的温度变化……
      if(temperature>35.0)                                  // ……但将最高值限制在 35°C，之后从 -30°C 重新开始
        temperature=-30.0;
      
      temp->setVal(temperature);                            // 设置新温度；这会生成事件通知并重置计时器
      
      LOG1("Temperature Update: %.1f F\n",temperature*9/5+32);
    }
    
  } // loop() 结束
  
};
      
//////////////////////////////////

struct DEV_AirQualitySensor : Service::AirQualitySensor {     // 独立空气质量传感器

  // 空气质量传感器与温度传感器类似，但支持多种测量值。
  // 我们将使用其中三项。第一项必需，后两项可选。

  SpanCharacteristic *airQuality;                 // 指向空气质量特征的引用，其值为从 0 到 5 的整数
  SpanCharacteristic *o3Density;                  // 指向臭氧浓度特征的引用，其值为从 0 到 1000 的浮点数
  SpanCharacteristic *no2Density;                 // 指向二氧化氮特征的引用，其值为从 0 到 1000 的浮点数
  
  DEV_AirQualitySensor() : Service::AirQualitySensor(){       // constructor() 方法
    
    airQuality=new Characteristic::AirQuality(1);                         // 实例化空气质量特征并设置初值为 1
    o3Density=new Characteristic::OzoneDensity(300.0);                    // 实例化臭氧浓度特征并设置初值为 300.0
    no2Density=new Characteristic::NitrogenDioxideDensity(700.0);         // 实例化二氧化氮浓度特征并设置初值为 700.0
    
    LOG0("Configuring Air Quality Sensor\n");                 // 初始化消息

  } // 构造函数结束

  void loop() override {

    // 注意，我们不更新二氧化氮浓度特征，因此它应保持初值 700.0 不变。

    if(airQuality->timeVal()>5000)                            // 每 5 秒修改一次空气质量特征
      airQuality->setVal((airQuality->getVal()+1)%6);         // 通过将当前值加 1，并将其保持在 0-5 范围内来模拟空气质量变化

    if(o3Density->timeVal()>10000)                            // 每 10 秒修改一次臭氧浓度特征值
      o3Density->setVal((double)random(200,500));             // 使用 200 到 499 之间的随机值模拟变化。注意使用 (double) 类型转换，因为 random() 返回整数
       
  } // loop() 结束

};
      
//////////////////////////////////

// 你应该在“家庭”App 中看到的内容
// -----------------------------------

// 如果加载上述示例，“家庭”App 应显示两个新图标（而不是卡片）：标签分别为 "Room Temp" 和 "Room Air"。
// 温度传感器图标应显示 10°C 到 35°C（50°F 到 95°F）的温度，并每 5 秒自动递增及更新 0.5°C。
// 空气质量图标应每 10 秒循环切换“质量”状态。HomeKit 中显示的状态为 "Unknown"、"Excellent"、"Good"、"Fair"、"Inferior" 和 "Poor"。

// 注意，对于支持多个数值型特征的传感器服务，“家庭”App 通常只在图标下显示其中一个数值。例如，空气质量传感器只显示空气质量状态。
// 若要查看臭氧浓度和二氧化氮浓度等其他特征值，需要点击图标打开设置面板，在那里应看到我们实例化的全部三个特征值：空气质量、二氧化氮浓度和臭氧浓度。
// 空气质量和臭氧浓度应每 10 秒变动一次。二氧化氮浓度应保持初值 700.0 不变，因为我们从未使用 setVal() 更新该特征。

// 若以日志级别 2 运行 HomeSpan，可以看到 HomeSpan 在后台每 5 秒向所有已注册的控制器发送温度传感器的事件通知消息，并每 5 秒和 10 秒发送空气质量传感器的事件通知。
// 仔细观察会发现，空气质量传感器的事件通知消息仅包含两个数值，一个为空气质量状态，一个为臭氧浓度。
// HomeSpan 不会发送二氧化氮浓度特征的数值，因为它没有通过 setVal() 函数被更改。

// 最后注意：HomeKit 在 HomeKit App 中显示温度的小数位数与数值本身的步长无关。这似乎由 HomeKit 硬编码：
// 对于华氏温度，温度传感器卡片不显示小数，会四舍五入到最接近的整数（例如 72、73、74 度）；对于摄氏温度，卡片支持半度的分辨率并相应取整（如 22.7 显示为 22.5，22.8 显示为 23.0）。


