# Stepper_ULN2003A

这是 **StepperControl** 的派生类，用于控制由 [Texas Instruments ULN2003A](https://www.ti.com/lit/ds/symlink/uln2003a.pdf)（或等效）芯片驱动的步进电机。

Texas Instruments ULN2003A 芯片包含由七对达林顿晶体管组成的阵列，每对均能将低电压/低电流数字信号转换为适合驱动步进电机的较高电压/较大电流输出。[^1]

[^1]: 驱动典型的单极性步进电机仅需使用 ULN2003A 中七对达林顿晶体管中的四对。

多家制造商已将该芯片集成到专用步进电机驱动板中，用于驱动单极性电机，例如 [28BYJ&#8209;48 5&#8209;伏步进电机](https://opencircuit.shop/product/28byj-48-5v-stepper-motor-4-phase-5-wire) 和 [28BYJ&#8209;48 12&#8209;伏步进电机](https://opencircuit.shop/product/28byj-48-12v-stepper-motor-4-phase-5-wire)。  使用该芯片的 [Opencircuit ULN2003 步进电机驱动板](https://opencircuit.shop/product/uln2003-stepper-motor-driver-module)接线如下：

#### **电源连接**[^2]
  * ➕ - 连接至驱动步进电机的外部直流电源（5-12V）
  * ➖ - 连接至 ESP32 的 GND 以及外部直流电源的地线
#### **电机连接**
  *  将电机直接插入驱动板的 5 针连接器
#### **控制连接**
  * *IN1, IN2, IN3, IN4* - 连接至 ESP32 的四个数字引脚 - 用于使电机沿任一方向步进

**Stepper_ULN2003A** 类包含以下构造函数：
  * `Stepper_ULN2003A(int IN1, int IN2, int IN3, int IN4)`
    * 仅使用 ESP32 的 4 个数字引脚控制驱动板，参数指定引脚编号。  支持以下步进模式：
      
      * FULL_STEP_ONE_PHASE
      * FULL_STEP_TWO_PHASE
      * HALF_STEP
        

❗注意：ULN2003A 芯片不支持短路制动状态。  调用 `brake()` 方法以及将 `move()` 和 `moveTo()` 方法中的 *endAction* 参数设置为 **StepperControl::BRAKE**，均不会对电机驱动器产生任何影响。<br><br>

> [!TIP]
> 如果将电机设置为非常缓慢地移动（例如每步 500ms），便可通过观察驱动板内置的四个 LED（标记为 *A, B, C, D*），跟踪在选定的*步进模式*下各电机线圈相位的电流如何通断。  关于 ULN2003A 以及如何使用它驱动 28BYJ&#8209;48 5&#8209;伏步进电机的详细介绍，另请参阅此 [Last Minute Engineers 教程](https://lastminuteengineers.com/28byj48-stepper-motor-arduino-tutorial)。


[^2]: ULN2003A 是无源芯片 - 驱动板与 ESP32 之间没有 VCC 电源连接

---

[↩️](../Stepper.md) 返回步进电机控制页面
