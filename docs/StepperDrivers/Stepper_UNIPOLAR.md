# Stepper_UNIPOLAR

此类提供一种通用驱动器，适用于任何具有中心抽头的单极性步进电机。  需要使用能够将 ESP32 的 4 个引脚输出的低电压/低电流数字信号转换为较高电压/较大电流的输出信号的驱动板，以便直接连接步进电机中每个线圈（*1* 和 *2*）的两个相位（*A* 和 *B*）。

**Stepper_UNIPOLAR** 类包含以下构造函数：
  * `Stepper_UNIPOLAR(int coil1A, int coil1B, int coil2A, int coil2B)`
    * 使用 ESP32 的 4 个数字引脚控制驱动板，参数指定引脚编号
    * 应按照如下方式连接和配置驱动电路：当上述 ESP32 引脚中的任何一个被设置为 HIGH 时，电流流过对应的线圈/相位。同样，当引脚设置为 LOW 时，驱动电路应停止对应线圈/相位的电流。
    * 支持的模式如下：
      
      * FULL_STEP_ONE_PHASE
      * FULL_STEP_TWO_PHASE
      * HALF_STEP
        

❗注意：此类不支持短路制动状态。  调用 `brake()` 方法以及将 `move()` 和 `moveTo()` 方法中的 *endAction* 参数设置为 **StepperControl::BRAKE**，均不会对电机驱动器产生任何影响。<br><br>

> [!WARNING]
> **注意构造函数参数的顺序！**  前两个参数指定控制 ***线圈 1*** 的 *A* 和 *B* 相位电流的 ESP32 引脚；后两个参数用于 ***线圈 2*** 的 *A* 和 *B* 相位。

只要前两个参数对应一个线圈，后两个参数对应另一个线圈，哪个线圈定义为 *1* 或 *2*、哪一侧称为 *A* 或 *B* 都*不*重要。  如果引脚顺序指定错误，电机就会来回振动，而不是顺时针或逆时针转动。

## 技术细节

此类将指定引脚设置为 HIGH 和 LOW 的模式取决于所选的*步进模式*，具体如下：

#### FULL_STEP_ONE_PHASE

* 4 步一个周期，每一步电流仅流经**一个**线圈的**一个**相位

<table>
<tr><th></th><th colspan="2">A 相</th><th colspan="2">B 相</th></tr>
<tr><th></th><th>线圈 1</th><th>线圈 2</th><th>线圈 1</th><th>线圈 2</th></th></tr>
<tr><th>第 1 步</th><td align="center">HIGH</td><td align="center">-</td><td align="center">-</td><td align="center">-</td></td></tr>
<tr><th>第 2 步</th><td align="center">-</td><td align="center">HIGH</td><td align="center">-</td><td align="center">-</td></td></tr>
<tr><th>第 3 步</th><td align="center">-</td><td align="center">-</td><td align="center">HIGH</td><td align="center">-</td></td></tr>
<tr><th>第 4 步</th><td align="center">-</td><td align="center">-</td><td align="center">-</td><td align="center">HIGH</td></td></tr>
</table>
<br>

#### FULL_STEP_TWO_PHASE

* 4 步一个周期，每一步电流流经**每个**线圈的**一个**相位

<table>
<tr><th></th><th colspan="2">A 相</th><th colspan="2">B 相</th></tr>
<tr><th></th><th>线圈 1</th><th>线圈 2</th><th>线圈 1</th><th>线圈 2</th></th></tr>
<tr><th>第 1 步</th><td align="center">HIGH</td><td align="center">HIGH</td><td align="center">-</td><td align="center">-</td></td></tr>
<tr><th>第 2 步</th><td align="center">-</td><td align="center">HIGH</td><td align="center">HIGH</td><td align="center">-</td></td></tr>
<tr><th>第 3 步</th><td align="center">-</td><td align="center">-</td><td align="center">HIGH</td><td align="center">HIGH</td></td></tr>
<tr><th>第 4 步</th><td align="center">HIGH</td><td align="center">-</td><td align="center">-</td><td align="center">HIGH</td></td></tr>
</table>
<br>

#### HALF_STEP

* 8 步一个周期，由 FULL_STEP_ONE_PHASE 模式的 4 步和 FULL_STEP_TWO_PHASE 模式的 4 步交错组成

<table>
<tr><th></th><th colspan="2">A 相</th><th colspan="2">B 相</th></tr>
<tr><th></th><th>线圈 1</th><th>线圈 2</th><th>线圈 1</th><th>线圈 2</th></th></tr>
<tr><th>第 1 步</th><td align="center">HIGH</td><td align="center">-</td><td align="center">-</td><td align="center">-</td></td></tr>
<tr><th>第 2 步</th><td align="center">HIGH</td><td align="center">HIGH</td><td align="center">-</td><td align="center">-</td></td></tr>
<tr><th>第 3 步</th><td align="center">-</td><td align="center">HIGH</td><td align="center">-</td><td align="center">-</td></td></tr>
<tr><th>第 4 步</th><td align="center">-</td><td align="center">HIGH</td><td align="center">HIGH</td><td align="center">-</td></td></tr>
<tr><th>第 5 步</th><td align="center">-</td><td align="center">-</td><td align="center">HIGH</td><td align="center">-</td></td></tr>
<tr><th>第 6 步</th><td align="center">-</td><td align="center">-</td><td align="center">HIGH</td><td align="center">HIGH</td></td></tr>
<tr><th>第 7 步</th><td align="center">-</td><td align="center">-</td><td align="center">-</td><td align="center">HIGH</td></td></tr>
<tr><th>第 8 步</th><td align="center">HIGH</td><td align="center">-</td><td align="center">-</td><td align="center">HIGH</td></td></tr> 
</table>

---

[↩️](../Stepper.md) 返回步进电机控制页面
