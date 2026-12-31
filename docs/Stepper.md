# 步进电机控制

HomeSpan 包含若干专用类，可轻松控制通过步进电机驱动板连接到 ESP32 的步进电机。  这些类允许一个或多个步进电机在后台平稳地异步运行，同时 HomeSpan 继续在前台运行。  在双处理器设备上，步进电机控制可以在与 HomeSpan 相同或不同的处理器上运行。

包含所有控制步进电机方法的 HomeSpan 类称为 **StepperControl**。  不过，这是一个抽象类，无法直接实例化。  你需要改用特定驱动的子类（派生自 **StepperControl**）实例化步进电机对象，这些子类包含配置和操作特定驱动板的所有逻辑。  各子类均支持一个或多个构造函数，以便指定 ESP32 设备上的哪些输出引脚将连接至驱动板上所需的引脚。

HomeSpan 当前包含以下驱动：

* **[Stepper_TB6612](StepperDrivers/Stepper_TB6612.md)**
  * 此类用于控制由 [Toshiba TB6612](https://cdn-shop.adafruit.com/datasheets/TB6612FNG_datasheet_en_20121101.pdf)（或等效）芯片驱动的步进电机
  * 可以使用或不使用 ESP32 的 PWM 引脚
  * 例如，请参阅 [Adafruit TB6612 1.2A 直流/步进电机驱动扩展板](https://www.adafruit.com/product/2448)
  
* **[Stepper_A3967](StepperDrivers/Stepper_A3967.md)**
  * 此类用于控制由 [Allegro A3967](https://cdn.sparkfun.com/datasheets/Robotics/A3967-Datasheet.pdf)（或等效）芯片驱动的步进电机
  * 例如，请参阅 [Sparkfun EasyDriver 步进电机驱动板](https://www.sparkfun.com/products/12779)

* **[Stepper_ULN2003A](StepperDrivers/Stepper_ULN2003A.md)**
  * 此类用于控制由 [Texas Instruments ULN2003A](https://www.ti.com/lit/ds/symlink/uln2003a.pdf)（或等效）芯片驱动的步进电机
  * 例如，请参阅 [Opencircuit ULN2003 步进电机驱动板](https://opencircuit.shop/product/uln2003-stepper-motor-driver-module)

* **[Stepper_UNIPOLAR](StepperDrivers/Stepper_UNIPOLAR.md)**
  * 此类提供一种通用驱动器，适用于任何具有中心抽头的单极性步进电机
  * 需使用能够将 ESP32 的 4 个引脚输出的低电压/低电流数字信号转换为较高电压/较大电流信号的驱动板，以便驱动步进电机
  

单击以上任意特定驱动类，查看如何为特定驱动板接线和配置的完整详情。

## StepperControl 方法

**StepperControl** 类提供以下方法，以操作和控制使用上述任一特定驱动类实例化的步进电机对象：

* `StepperControl *enable()`
  * 启用流向步进电机线圈的电流，主动保持电机的位置
  * 返回指向自身的指针，以便链式调用方法
    * 示例：`myMotor=(new Stepper_TB6612(23,32,22,14,33,27))->enable();`
  
* `StepperControl *disable()`
  * 禁用流向步进电机线圈的电流，并使线圈处于高阻抗状态，允许电机自由转动
  * 返回指向自身的指针，以便链式调用方法
    * 示例：`myMotor=(new Stepper_TB6612(23,32,22,14,33,27))->disable();`

* `StepperControl *brake()` 
  * 禁用流向步进电机线圈的电流，但使线圈处于低阻抗状态，阻止电机自由转动
  * 仅适用于支持“短路制动”模式的驱动芯片，否则没有任何效果
  * 返回指向自身的指针，以便链式调用方法
    * 示例：`myMotor=(new Stepper_TB6612(23,32,22,14,33,27))->brake();`

* `void move(int nSteps, uint32_t msDelay, endAction_t endAction=NONE)`
  * 启用步进电机并使其转动 *nSteps* 步。  请注意，这是一个 **非阻塞** 函数，调用后会立即返回，而电机会在后台转动 *nSteps* 步
    
    * *nSteps* - 要转动的步数。  正数使电机沿一个方向转动；负数使电机沿相反方向转动；当电机正在转动时，零值使电机 *停止*
    * *msDelay* - 步距之间暂停的延时，以毫秒为单位。  必须大于零。  在电机自身性能允许的范围内，数值越小，电机转动越快
    * *endAction* - 电机完成 *nSteps* 步移动 *之后* 执行的可选操作。  选项包括：
    
      *  **StepperControl::NONE** - 不采取任何操作；步进电机保持启用状态（默认值）
      *  **StepperControl::DISABLE** - 禁用流向步进电机的电流
      *  **StepperControl::BRAKE** - 将步进电机置于制动状态
  * 如果在步进电机已经转动时调用此方法，则要转动的步数将重置为新的 *nSteps* 值。  可以在电机转动时更改 *nSteps* 的符号以反转电机方向，不过具体是否合适取决于实际应用中连接到电机的设备
  * 在电机已经转动时，以 *nSteps=0* 调用此方法会使电机停止。  如果电机未转动，以 *nSteps=0* 调用此方法将直接启用电机，然后立即执行 *endAction*（如果指定）。
  * 示例：`myMotor.move(200,5,StepperControl::BRAKE);` 使电机开始转动 200 步，每步之间延时 5ms。  当电机完成全部 200 步后，将置于制动状态。 
  
* `int stepsRemaining()`
  * 返回剩余需要转动的步数
  * 可能为正值或负值，具体取决于电机的转动方向
  * 如果电机未转动，则返回零
  * 示例：`myMotor.move(200,5); while(myMotor.stepsRemaining()!=0); myMotor.move(-300,5);` 使电机开始转动，等待完成全部 200 步，然后沿相反方向转动 300 步

* `int position()`
  * 返回步进电机的绝对位置，其定义为自初始启动以来所转动的所有正向和反向步数的累加和
  * 可以在电机转动或停止时调用
  * 示例：`myMotor.move(-800,5); while(myMotor.stepsRemaining()); myMotor.move(200,5); while(myMotor.stepsRemaining()); Serial.print(myMotor.position())` 将在电机完成转动后打印值 -600（先沿一个方向转动 800 步，再沿另一方向转动 200 步）

* `void setPosition(int pos)`
  * 将当前位置计数器重置为 *pos*
  * 此方法 *不会* 使电机转动；仅重置 `position()` 所返回的内部位置计数器
  * 此方法仅在电机 **未转动** 时有效（如果在电机转动时调用，则内部位置计数器保持不变）
  * 示例：`myMotor.move(300,5); while(myMotor.stepsRemaining()); myMotor.setPosition(-200); myMotor.move(600,5); while(myMotor.stepsRemaining()); Serial.print(myMotor.position())` 将在电机完成转动后打印值 +400
  
* `void moveTo(int nPosition, uint32_t msDelay, endAction_t endAction=NONE)`
  * 启用步进电机并使其转动至位置 *nPosition*。  请注意，这是一个 **非阻塞** 函数，调用后会立即返回，而步进电机会继续转动直到达到 *nPosition*
    
    * *nPosition* - 步进电机应转动到的位置，位置定义为自初始启动以来电机转动的正向和反向步数的累加值，即 `position()` 的返回值
    * *msDelay* - 步距之间暂停的延时，以毫秒为单位。  必须大于零。  在电机自身性能允许的范围内，数值越小，电机转动越快
    * *endAction* - 电机到达 *nPosition* 位置 *之后* 执行的可选操作。  选项包括：
      
      *  **StepperControl::NONE** - 不采取任何操作；步进电机保持启用状态（默认值）
      *  **StepperControl::DISABLE** - 禁用流向步进电机的电流
      *  **StepperControl::BRAKE** - 将步进电机置于制动状态
  * 可以在步进电机已经转动时调用此方法；电机将继续沿相同方向转动，或反转方向，直至到达指定的 *nPosition*
  * 调用 `moveTo()` 之后再调用 `stepsRemaining()` 时，其行为符合预期 - 返回值将是电机到达指定的 *nPosition* 前的剩余步数
  * 请注意，`moveTo(nPosition)` 在数学上等同于 `move(nPosition-position())`，但 `moveTo()` 方法更精确，因为它在实际控制电机的任务内部直接计算电机的位置

* `StepperControl *setAccel(float accelSize, float accelSteps)`
  * 在步距之间增加一组额外延时，使电机在启动时逐渐加速，并在停止时逐渐减速
  
    * *accelSize* - 额外延时的最大值，以乘以 `move()` 和 `moveTo()` 中所用的 *msDelay* 参数的系数表示。  必须是大于或等于 0 的值。  数值越大，加速和减速的幅度越大。零值表示不进行加速/减速
      
    * *accelSteps* - *accelSize* 系数按指数衰减所跨越的步数，达到该阶段后电机将开始以 *msDelay* 参数指定的全速转动。  必须是大于或等于 1 的值。  数值越大，加速和减速时段越长
    
  * 步距之间的总延时（当 *stepsRemaining* 不为零时）由以下公式给出：
    $$totalDelay = msDelay \times (1 + accelSize \times (e^{\frac{-\mid nSteps-stepsRemaining \mid}{accelSteps}} + e^{\frac{-(\mid stepsRemaining \mid - 1)}{accelSteps}}))$$
    
  * 示例：`myMotor.setAccel(10,20); myMotor.move(200,5);`
    * 第一步后产生 55ms 延时、第二步后产生 52ms 延时、第三步后产生 50ms 延时，以此类推，直到第 82 步时额外延时完全衰减，使步距之间的延时固定在指定的 *msDelay* 参数 5ms。  然后，从第 118 步（剩余 82 步）开始，延时增至 6ms；第 134 步时进一步增至 7ms，以此类推，直到电机在第 200 步停止转动之前，第 199 步时的延时再次达到最大值 55ms

  * 返回指向自身的指针，以便链式调用方法
    * 示例：`myMotor=(new Stepper_TB6612(23,32,22,14,33,27))->setAccel(10,20);`
  
* `StepperControl *setStepType(int mode)`
  * 将电机的步进类型设置为下列 *mode* 枚举之一：
    
    * **StepperControl::FULL_STEP_ONE_PHASE** (0)      
    * **StepperControl::FULL_STEP_TWO_PHASE** (1)
    * **StepperControl::HALF_STEP** (2)
    * **StepperControl::QUARTER_STEP** (4)
    * **StepperControl::EIGHTH_STEP** (8)      
  * *mode* 可以使用枚举名称或其等效整数指定
  * 返回指向自身的指针，以便链式调用方法
    * 示例：`myMotor=(new Stepper_TB6612(23,32,22,14,33,27))->setStepType(StepperControl::HALF_STEP);`
  * 更小的步距类型可使电机运行更加平稳，但转动一整圈需要更多步数
    * 并非所有驱动芯片均支持所有 *模式*
    * 四分之一步进和八分之一步进模式需要 PWM 微步进功能
  * 可以在电机转动时更改步进模式 *mode*，但不建议这样做
  * 关于通常如何驱动步进电机的基本介绍，请参阅 [步进电机模式](StepperModes.md)

### CPU 和任务优先级

所有 **StepperControl** 构造函数均支持 *可选的* 最后一个参数，该参数由一对 *用花括号括起* 的数值组成（上文未显示）。  花括号中的第一个数值指定用于控制步进电机的后台任务的 *优先级*。  花括号中的第二个数值指定 **StepperControl** 用于运行后台控制任务的 CPU（0 或 1）（对于单处理器芯片，忽略此值）。  此可选的最后一个参数的默认值（推荐值）为 {1,0}。  示例：

* `new Stepper_TB6612(23,32,22,14,{0,1})` 实例化对由 TB6612 芯片驱动的步进电机的控制，其中 ESP32 的引脚 23、32、22 和 14 分别连接至 TB6612 的 AIN1、AIN2、BIN1 和 BIN2 引脚；后台任务的优先级设为 0；任务将在 CPU 1 上运行（仅适用于双处理器芯片） 

## 示例程序

下面是一个展示上述方法的简单程序：

```C++
// StepperControl Example using TB6612-based Driver Board with HALF STEP PWM MODE

#include "HomeSpan.h"         // HomeSpan includes all the StepperControl classes

StepperControl *motor;        // create a global pointer to StepperControl so it can be accessed in both setup() and loop()

///////////////////

void setup() {

  Serial.begin(115200);
  delay(1000);
  Serial.printf("\nHomeSpan Stepper Control\n\n");

  motor=new Stepper_TB6612(23,32,22,14,33,27);      // instantiate the motor object with optional PWM pin specified (33 and 27)

  motor->setStepType(StepperControl::HALF_STEP);    // set the mode to HALF STEP, which means 400 steps are needed for a complete revolution of a 200-step motor
  motor->setAccel(10,20);                           // add acceleration parameters: extra delay is 10x, decaying over 20 steps

  Serial.printf("Moving motor 400 steps and waiting until motor stops...\n");
  
  motor->move(-400,5);              // move the motor -400 steps (1 revolution), with 5ms between steps.
  while(motor->stepsRemaining());   // wait until there no remaining steps

  Serial.printf("Moving motor to absolute position of +1200 (i.e reverse direction for 1600 steps, or 4 revolutions) without waiting...\n");
  
  motor->moveTo(1200,2,StepperControl::BRAKE);    // move the motor to an absolute position of 1200 steps with 2ms between steps; enter brake state when done

  // Motor will continue moving in background even once setup() exits and loop() below starts
}

///////////////////

void loop(){
  
  Serial.printf("Motor has %d remaining steps\n",motor->stepsRemaining());
  
  delay(1000);      // motor is unaffected by delay()
  
  if(motor->position()==1200){
    Serial.printf("Motor has reached final position and is now stopped.\n");
    while(1);
  }
}
```

### 电动窗帘示例

在 Arduino IDE 的 [*File → Examples → HomeSpan → Other Examples → MotorizedWindowShade*](../examples/Other%20Examples/MotorizedWindowShade) 中，可以找到一个完整的示例，介绍如何在完整 HomeSpan 程序内使用 *StepperControl* 类，通过 TB6612 和 A3967 驱动板控制电动窗帘。

## 创建你自己的 **StepperControl** 驱动

如果以上电机驱动类都不适用于你的特定芯片或驱动板，则可以相对简单地创建新的驱动以在程序中使用。  这是因为在后台运行步进电机的所有逻辑已经嵌入抽象 **StepperControl** 类中。  要创建自己的驱动，请首先创建一个派生自 **StepperControl** 的子类。  接下来，添加构造函数，定义引脚并在必要时执行初始化。  最后，定义 **StepperControl** 为控制电机而调用的以下方法：

* `void onStep(boolean direction)` - 包含根据 *direction* 参数使电机前进一步的逻辑
* `void onEnable()` - 包含启用电机驱动器的逻辑
* `void onDisable()` - 包含禁用电机驱动器的逻辑
* `void onBrake()` - 包含使电机处于短路制动状态的逻辑
* `StepperControl *setStepType(int mode)` - 包含根据 *mode* 参数设置步进模式的逻辑

只需定义第一个方法 `onStep()`。  如果其他任何方法不适用于你的特定驱动板，可以不定义这些方法。  当然也可以创建额外的方法来体现驱动板可能支持的其他功能。

作为示例，以下是 **Stepper_A3967** 类的完整代码：

```C++
#include "HomeSpan.h"

//////////////////////////
 
struct Stepper_A3967 : StepperControl {

  int m1Pin;
  int m2Pin;
  int stepPin;
  int dirPin;
  int enablePin;

//////////////////////////

  Stepper_A3967(int m1Pin, int m2Pin, int stepPin, int dirPin, int enablePin, std::pair<uint32_t, uint32_t> taskParams = {1,0}) : StepperControl(taskParams.first,taskParams.second){
    this->m1Pin=m1Pin;
    this->m2Pin=m2Pin;
    this->stepPin=stepPin;
    this->dirPin=dirPin;
    this->enablePin=enablePin;

    pinMode(m1Pin,OUTPUT);
    pinMode(m2Pin,OUTPUT);
    pinMode(stepPin,OUTPUT);
    pinMode(dirPin,OUTPUT);
    pinMode(enablePin,OUTPUT);

    setStepType(FULL_STEP_TWO_PHASE);
  }

//////////////////////////

  void onStep(boolean direction) override {
    digitalWrite(dirPin,direction);
    digitalWrite(stepPin,HIGH);
    digitalWrite(stepPin,LOW);      
  }

//////////////////////////

  void onEnable() override {
    digitalWrite(enablePin,0);
  }

//////////////////////////

  void onDisable() override {
    digitalWrite(enablePin,1);
  }

//////////////////////////

  StepperControl *setStepType(int mode) override {
    switch(mode){
      case FULL_STEP_TWO_PHASE:
        digitalWrite(m1Pin,LOW);
        digitalWrite(m2Pin,LOW);
        break;
      case HALF_STEP:
        digitalWrite(m1Pin,HIGH);
        digitalWrite(m2Pin,LOW);
        break;
      case QUARTER_STEP:
        digitalWrite(m1Pin,LOW);
        digitalWrite(m2Pin,HIGH);
        break;
      case EIGHTH_STEP:
        digitalWrite(m1Pin,HIGH);
        digitalWrite(m2Pin,HIGH);
        break;
      default:
        ESP_LOGE(STEPPER_TAG,"Unknown StepType=%d",mode);
    }
    return(this);
  }
  
};
```

---

[↩️](../README.md#resources) 返回欢迎页面
