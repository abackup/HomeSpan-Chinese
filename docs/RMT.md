# 遥控器射频 / 红外信号生成

ESP32 内置了遥控 (RMT) 信号发生器，用于驱动 RF 或 IR 发射器。  HomeSpan 包含一个专用且易用的类 **RFControl()**，该类与 ESP32 的 RMT 外设对接，因此只需添加几种电子元件，即可创建一个能够通过 iPhone 上的“家庭”App 或 Siri 直接控制 RF 或 IR 家电的 HomeSpan 设备。

## *RFControl(int pin, boolean refClock=true)*

创建此 **类** 的实例会初始化 RF/IR 信号发生器，并指定输出信号的 ESP32 引脚 *pin*。  在资源允许的情况下，若驱动多个 RF/IR 发射器（分别连接到不同的 *pin*），可以创建此类的多个实例。  可选参数 *refClock* 将在下文的 `start()` 方法中详细介绍。

信号定义为一系列 HIGH 和 LOW 阶段，这些阶段共同构成脉冲序列。其中，你可以指定每个 HIGH 和 LOW 阶段的持续时间（以 *时钟节拍* 为单位），如下图中的 H1-H4 和 L1-L4 所示：  

![脉冲序列](images/pulseTrain.png)

由于大多数 RF/IR 信号都会重复发送同一脉冲序列一次以上，最后一个 LOW 阶段的持续时间应延长，以计入脉冲序列重复之间的延时。  脉冲序列编码为由 32 位字构成的顺序数组，每个 32 位字使用以下协议表示一个独立脉冲：

  * 第 0-14 位：要传输的脉冲第一部分的持续时间，以 *时钟节拍* 为单位，范围为 0-32767
  * 第 15 位：表示要传输的脉冲第一部分为 HIGH (1) 还是 LOW (0)
  * 第 16-30 位：要传输的脉冲第二部分的持续时间，以 *时钟节拍* 为单位，范围为 0-32767
  * 第 31 位：表示要传输的脉冲第二部分为 HIGH (1) 还是 LOW (0)

HomeSpan 提供了两种简单的方法来创建、存储和传输脉冲序列。  第一种方法利用每个 RFControl 实例均具有自己的内部内存结构来存储任意长度的脉冲序列这一特性。  下文的 `clear()`、`add()` 和 `pulse()` 函数允许你使用此内部内存结构创建脉冲序列。  然后使用 `start()` 函数开始传输完整的脉冲序列。  由于每个 RFControl 实例同时只能存储单个脉冲序列，因此通常在需要即时创建脉冲序列时使用此方法。

采用第二种方法时，你可以使用上述协议，在由 32 位字构成的外部数组中创建一个或多个脉冲序列。  要开始传输特定的脉冲序列，请调用 `start()` 函数，并传入指向包含该脉冲序列的外部数组的指针。  此方法通常用于希望预先计算多个不同的脉冲序列并在需要时随时传输的情况。  请注意，此方法要求数组存储在 RAM 中，而非 PSRAM 中。

各函数的详细信息如下：

* `void clear()`

  * 清除特定 RFControl 实例的脉冲序列内存结构

* `void phase(uint32_t numTicks, uint8_t phase)`

  * 将 HIGH 或 LOW 阶段追加到特定 RFControl 实例的脉冲序列内存缓冲区

    * *numTicks* - 脉冲阶段的持续时间（以 *时钟节拍* 为单位）。  允许持续时间大于 32767 个时钟节拍（系统会自动创建持续时间均不超过 32767 个时钟节拍的重复脉冲，直到达到 *numTicks* 指定的持续时间）
    
    * *phase* - 设置为 0 可创建 LOW 阶段；设置为 1（或任意非零值）可创建 HIGH 阶段
    
  * 允许同类型阶段重复出现（例如 HIGH 后又跟随一个 HIGH），并会产生单个 HIGH 或 LOW 阶段，持续时间等于各重复阶段指定的 *numTicks* 之和（这在生成曼彻斯特编码信号时很有用）

* `void add(uint32_t onTime, uint32_t offTime)`

  * 将一个持续时间为 *onTime* 随后为 *offTime* 的 HIGH/LOW 脉冲追加到特定 RFControl 实例的脉冲序列。  这在功能上等同于调用上面定义的 `phase(onTime,HIGH);`，随后调用 `phase(offTime,LOW);`

* `void enableCarrier(uint32_t freq, float duty=0.5)`

  * 启用使用“方形”载波对脉冲序列进行调制的功能。  实际应用中仅用于 IR 信号（不用于 RF）
  
    * *freq* - 载波频率，以 Hz 为单位。  如果 freq=0，则禁用载波
    
    * *duty* - 载波占空比，范围为 0-1。  若未指定，则默认值为 0.5

  * 如果指定的频率和占空比组合超出支持的配置范围，RFControl 将报告错误

* `void disableCarrier()`

  * 禁用载波。  等同于 `enableCarrier(0);`

* `void start(uint8_t _numCycles, uint8_t tickTime)`
* `void start(uint32_t *data, int nData, uint8_t nCycles, uint8_t tickTime)`

 * 第一种形式开始传输存储在指定 RFControl 实例内部内存结构中的脉冲序列，该序列使用上述 `clear()`、`add()` 和 `phase()` 函数创建。  第二种形式开始传输存储在包含 *nData* 个 32 位字的外部数组 *data* 中的脉冲序列。  信号将在 RFControl 实例化时指定的引脚上输出。  请注意，这是一个阻塞调用——该方法会等待传输完成后才返回。  由于大多数 RF/IR 脉冲序列仅持续数十毫秒，这通常不会明显延迟程序运行

   * *numCycles* - 传输脉冲序列的总次数（即数值为 3 表示脉冲序列将传输一次，随后再重复传输 2 次）。  这是可选参数，未指定时默认值为 1。
   
   * *tickTime* - 一个 *时钟节拍* 的持续时间，以 ***时钟单位*** 为单位。  这是可选参数，若未指定则默认值为 1 *时钟单位*。  有效范围为 1-255 个 *时钟单位*，或者设置为 0 表示 256 个 *时钟单位*。  一个 *时钟单位* 的持续时间由 *refClock* 参数确定（上述 RFControl 构造函数中的第二个可选参数）。  若 *refClock* 设置为 true（默认值），则 RFControl 使用 ESP32 的 1 MHz 参考时钟进行计时，因此每个 *时钟单位* 等于 1𝛍s。  若 *refClock* 设置为 false，则 RFControl 使用 ESP32 更快的 80 MHz APB 时钟，因此每个 *时钟单位* 等于 0.0125𝛍s（1/80 微秒） 
   
* 为协助创建存储在由 32 位字构成的外部数组中的脉冲序列，RFControl 包含宏 *RF_PULSE(highTicks,lowTicks)*，它返回格式正确的 32 位值，表示持续时间为 *highTicks* 随后为 *lowTicks* 的单个 HIGH/LOW 脉冲。  此宏基本等同于 `add()` 函数。  例如，下面的代码片段展示了创建并传输同一个三脉冲序列的两种方法 --- 唯一的区别在于前者使用 RFControl 的内部内存结构，后者使用外部数组：

```C++

RFControl rf(11);  // create an instance of RFControl

rf.clear();        // clear the internal memory structure
rf.add(100,50);    // create pulse of 100 ticks HIGH followed by 50 ticks LOW
rf.add(100,50);    // create a second pulse of 100 ticks HIGH followed by 50 ticks LOW
rf.add(25,500);    // create a third pulse of 25 ticks HIGH followed by 500 ticks LOW
rf.start(4,1000);  // start transmission of the pulse train; repeat for 4 cycles; one tick = 1000𝛍s 

uint32_t pulseTrain[] = {RF_PULSE(100,50), RF_PULSE(100,50), RF_PULSE(25,500)};    // create the same pulse train in an external array
rf.start(pulseTrain,3,4,1000);  // start transmission using the same parameters
```
#### 诊断消息

**RFControl** 类根据使用 Arduino IDE 编译程序时所选择的 *Core Debug Level*，向串口监视器输出 *错误 \[E\]* 消息。  当通道资源不足，无法创建新的 RFControl 对象时，将产生非致命错误消息。  对于未能正确创建的对象，调用其 `start()` 方法时将被静默忽略。

#### 资源使用

**RFControl** 类依赖 ESP32 的 RMT 外设生成所需的精确脉冲序列。  由于每个 **RFControl** 实例均占用一个 RMT 通道，因此可实例化的 **RFControl** 对象数量（每个对象控制连接到特定引脚的独立发射器）受可用 RMT 通道数量的限制，具体如下：

* ESP32 - 8 个通道；
* ESP32-S2 - 4 个通道；
* ESP32-S3 - 4 个通道；
* ESP32-C3 - 2 个通道；
* ESP32-C5 - 2 个通道；
* ESP32-C6 - 2 个通道；

请注意，**Pixel** 类也使用 ESP32 的 RMT 外设，因此任何 **Pixel** 实例也会占用 RMT 通道（例如，在 ESP32-C3 上可以创建两个 Pixel、两个 RFControl，或者一个 Pixel 和一个 RFControl）。

## RFControl 示例程序

下面是一个完整的程序，可产生两种不同的脉冲序列，信号输出连接到 ESP32 设备内置的 LED（而不是 RF 或 IR 发射器）。  为便于演示，将时钟节拍的持续时间设置为相当长的 100𝛍s，脉冲时间范围为 1000-10,000 个时钟节拍，从而可以轻松通过 LED 分辨每个独立脉冲。  请注意，此示例程序也可在 Arduino IDE 的 [*File → Examples → HomeSpan → Other Examples → RemoteControl*](../examples/Other%20Examples/RemoteControl) 中找到。

```C++
/* HomeSpan Remote Control Example */

#include "HomeSpan.h"             // include the HomeSpan library

void setup() {     
 
  Serial.begin(115200);           // start the Serial interface
  Serial.flush();
  delay(1000);                    // wait for interface to flush

  Serial.print("\n\nHomeSpan RF Transmitter Example\n\n");

  RFControl rf(13);               // create an instance of RFControl with signal output to pin 13 on the ESP32

  rf.clear();                     // clear the pulse train memory buffer

  rf.add(5000,5000);              // create a pulse train with three 5000-tick high/low pulses
  rf.add(5000,5000);
  rf.add(5000,10000);             // double duration of final low period

  Serial.print("Starting 4 cycles of three 500 ms on pulses...");
  
  rf.start(4,100);                // start transmission of 4 cycles of the pulse train with 1 tick=100 microseconds

  Serial.print("Done!\n");

  delay(2000);

  rf.clear();

  for(int i=1000;i<10000;i+=1000)
    rf.add(i,10000-i);
  rf.add(10000,10000);
  
  Serial.print("Starting 3 cycles of 100-1000 ms pulses...");
  
  rf.start(3,100);                // start transmission of 3 cycles of the pulse train with 1 tick=100 microseconds

  Serial.print("Done!\n");
  
  Serial.print("\nEnd Example");
  
} // end of setup()

void loop(){

} // end of loop()
```

---

[↩️](../README.md#resources) 返回欢迎页面
