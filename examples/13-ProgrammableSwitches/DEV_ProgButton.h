
////////////////////////////////////////////////////
//   设备专属可编程开关服务                       //
////////////////////////////////////////////////////

struct DEV_ProgButton : Service::StatelessProgrammableSwitch {       // 无状态可编程开关
 
  SpanCharacteristic *switchEvent;                  // 指向 ProgrammableSwitchEvent() 特征的引用
  
  DEV_ProgButton(int buttonPin, int index) : Service::StatelessProgrammableSwitch(){

    switchEvent=new Characteristic::ProgrammableSwitchEvent();  // 可编程开关事件特征（将设置为 SINGLE、DOUBLE 或 LONG）
    new Characteristic::ServiceLabelIndex(index);               // 设置服务标签索引（仅在每项服务具有多个无状态可编程开关时才需要）
                
    new SpanButton(buttonPin);                                  // 创建新的 SpanButton

    LOG0("Configuring Programmable Pushbutton: Pin=%d  Index=%d\n",buttonPin,index);  // 初始化消息
    
  } // 构造函数结束

  // 我们不需要实现 update() 或 loop() 方法，只需实现 button() 方法：

  void button(int pin, int pressType) override {

    LOG0("Found button press on pin: %d  type: %s\n",pin,pressType==SpanButton::LONG?"LONG":(pressType==SpanButton::SINGLE)?"SINGLE":"DOUBLE");

    // 所有操作都发生在下方这一行。只需将可编程开关事件特征的值设为 pressType 所提供的值。
    // pressType 的值（0=SpanButton::SINGLE，1=SpanButton::DOUBLE，2=SpanButton::LONG）设计为与可编程开关事件特征所需的值一致。

    switchEvent->setVal(pressType);                // 设置 switchEvent 特征值

  }

};
      
//////////////////////////////////
