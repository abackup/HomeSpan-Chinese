
////////////////////////////////////
//   设备专用 LED 服务            //
////////////////////////////////////

struct DEV_LED : Service::LightBulb {

  int ledPin;
  SpanCharacteristic *power;
  
  DEV_LED(int ledPin) : Service::LightBulb(){

    power=new Characteristic::On();
    this->ledPin=ledPin;
    pinMode(ledPin,OUTPUT);    
    WEBLOG("Configuring LED on Pin %d",ledPin);                         // 新增！这会创建一条宣布设备配置的 Web 日志消息
    
  } // 构造函数结束

  boolean update() override {            

    digitalWrite(ledPin,power->getNewVal());    
    WEBLOG("LED on Pin %d: %s",ledPin,power->getNewVal()?"ON":"OFF");   // 新增！每当 LED 打开或关闭时都会创建一条 Web 日志消息
    return(true);
  
  } // update() 结束
};
      
//////////////////////////////////

// 关于 Web 日志的其他说明
// ---------------------------
//
// * WEBLOG() 宏通过调用 Serial.printf() 工作，因此第一个参数必须是包含类似 printf 格式指令的文本字符串。
// 其余参数（如果有）为要打印的变量。例如，不能简单地写 WEBLOG(ledPin)，否则会导致编译错误，
// 不过可以写 LOG1(ledPin) 或 LOG2(ledPin)，仅将日志消息输出至串口监视器。
//
// * 无需在格式字符串末尾添加 "\n"，因为所有 Web 日志消息在展示时都将格式化为 HTML 表格，而且 HTML 会忽略 "\n"。
//
// * 每条 Web 日志消息均记录两个时间戳。第一个时间戳相对于设备首次启动的时间，显示为 DAYS:HH:MM:SS。此时间戳
// 始终存在。第二个时间戳是采用标准 Unix 格式的绝对时钟时间，例如 "Mon Aug 10 13:52:48 2020"。只有设备时钟已设置时才显示此时间戳，否则显示为 “Unknown”。
// 请注意，上面示例中的第一条 Web 日志消息（"Configuring..."）的时钟时间戳将为 “Unknown”，尽管已使用时间服务器启用 Web 日志。
// 这是因为只有建立 WiFi 连接后才能配置时间服务器，而第一条 Web 日志消息在设备初始配置期间、建立 WiFi 连接之前就创建了。这是完全可行的。
//
// * 每条 Web 日志消息还包含发出请求的客户端 IP 地址，除非 Web 日志消息是在没有任何客户端请求的情况下生成的，
// 如上面的第一条消息。此类情况下，IP 地址将显示为 0.0.0.0。
//
// * 当 HomeSpan 日志级别设置为 1 或更高时，Web 日志消息会打印至串口监视器。因此没有理由同时
// 使用 WEBLOG() 和 LOG1() 重复输出同一条消息。
