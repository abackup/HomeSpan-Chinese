# Stepper_A3967

这是 **StepperControl** 的派生类，用于控制由 [Allegro A3967](https://cdn.sparkfun.com/datasheets/Robotics/A3967-Datasheet.pdf)（或等效）芯片驱动的步进电机。

Allegro A3967 是专为步进电机设计的驱动器，内置 PWM 发生器和预编程的步进模式。  使用该芯片的 [Sparkfun EasyDriver 步进电机驱动板](https://learn.sparkfun.com/tutorials/easy-driver-hook-up-guide?_ga=2.152816825.1841726212.1688220137-156607829.1686369274)接线如下：

#### **电源连接**
  * *GND* - 连接至 ESP32 的 GND 以及外部直流电源的地线
  * *M+* - 连接至驱动步进电机的外部直流电源。  板载稳压器也使用此电源为电路板其余部分提供 VCC。与 ESP32 配合使用时，必须用焊锡短接 3.3V/5V 跳线以选择 3.3V
#### **电机连接**
  *  *Motor A* - 连接至步进电机的“A”线圈
  *  *Motor B* - 连接至步进电机的“B”线圈
#### **控制连接**
  * *MS1, MS2* - 连接至 ESP32 的两个数字引脚 - 用于设置步进模式
  * *STEP, DIR* - 连接至 ESP32 的两个数字引脚 - 用于使电机步进并设置方向
  * *ENABLE* - 连接至 ESP32 的一个数字引脚 - 用于启用/禁用电机驱动器
  * *SLEEP, RESET* - EasyDriver 板上已上拉，无需连接。  如果使用其他驱动板，请确保这些引脚被上拉，否则连接至 VCC
  * *PFD* - 不使用

**Stepper_A3967** 类包含以下构造函数：
  * `Stepper_A3967(int MS1, int MS2, int STEP, int DIR, int ENABLE)`
    * 使用 ESP32 的 5 个数字引脚控制驱动板，参数指定引脚编号。  支持以下步进模式：
          
      * FULL_STEP_TWO_PHASE
      * HALF_STEP
      * QUARTER_STEP
      * EIGHTH_STEP

❗注意：A3967 芯片不支持短路制动状态。  调用 `brake()` 方法以及将 `move()` 和 `moveTo()` 方法中的 *endAction* 参数设置为 **StepperControl::BRAKE**，均不会对电机驱动器产生任何影响。
---

[↩️](../Stepper.md) 返回步进电机控制页面
