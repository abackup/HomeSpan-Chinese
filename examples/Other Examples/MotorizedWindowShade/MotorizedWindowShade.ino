/*********************************************************************************
 *  MIT License
 *  
 *  Copyright (c) 2023-2026 Gregg E. Berman
 *  
 *  https://github.com/HomeSpan/HomeSpan
 *  
 *  Permission is hereby granted, free of charge, to any person obtaining a copy
 *  of this software and associated documentation files (the "Software"), to deal
 *  in the Software without restriction, including without limitation the rights
 *  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *  copies of the Software, and to permit persons to whom the Software is
 *  furnished to do so, subject to the following conditions:
 *  
 *  The above copyright notice and this permission notice shall be included in all
 *  copies or substantial portions of the Software.
 *  
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *  SOFTWARE.
 *  
 ********************************************************************************/
 
// 本示例通过实现电动窗帘配件，演示如何使用 HomeSpan 的 StepperControl 类控制实际步进电机。

// 以下程序基于教程示例 10 中有更详尽注释的 WindowShade 配件（此程序仅包含与使用步进电机相关的注释）。

// 此配件将使用两个步进电机：

// * 一个用于打开/关闭窗帘，由 Adafruit TB6612 驱动板驱动（https://www.adafruit.com/product/2448）
// * 一个用于倾斜窗帘叶片，由 SparkFun A3967 驱动板驱动（https://www.sparkfun.com/products/12779）

// 关于控制这些驱动板所用类的详细信息，以及如何轻松扩展 StepperControl 以创建适用于任意驱动板的自定义驱动程序，请参阅 HomeSpan 的 StepperControl 文档。

#include "HomeSpan.h"

////////////////////////////////////

struct DEV_WindowShade : Service::WindowCovering {

  Characteristic::CurrentPosition currentPos{0,true};
  Characteristic::TargetPosition targetPos{0,true};
  Characteristic::CurrentHorizontalTiltAngle currentTilt{0,true};
  Characteristic::TargetHorizontalTiltAngle targetTilt{0,true};
  
  StepperControl *mainMotor;          // 用于打开/关闭窗帘的电机
  StepperControl *slatMotor;          // 用于倾斜窗帘叶片的电机

  DEV_WindowShade(StepperControl *mainMotor, StepperControl *slatMotor) : Service::WindowCovering(){

    this->mainMotor=mainMotor;                          // 保存指向电机的指针
    this->slatMotor=slatMotor;
           
    mainMotor->setAccel(10,20);                         // 设置主电机的加速参数
    mainMotor->setStepType(StepperControl::HALF_STEP);  // 将主电机的步进模式设为半步（HALF STEP）
        
    LOG0("Initial Open/Close Position: %d\n",currentPos.getVal());
    LOG0("Initial Slat Position: %d\n",currentTilt.getVal());
    
    mainMotor->setPosition(currentPos.getVal()*20);       // 定义主电机的初始位置
    slatMotor->setPosition(currentTilt.getVal()*11.47);   // 定义叶片电机的初始位置
  }

  ///////////
  
  boolean update() override {

    if(targetPos.updated()){
      
      // 将电机移动到绝对位置，假设每转 400 步、全开/全关行程为 5 转，则完整行程共 2000 步。
      // 指定电机到达目标位置后进入 BRAKE（制动）状态。
      // 将范围为 0–100 的 targetPos 乘以 20，换算为所需的电机步数。
    
      mainMotor->moveTo(targetPos.getNewVal()*20,5,StepperControl::BRAKE);
      LOG1("Setting Shade Position=%d\n",targetPos.getNewVal());
    }

    if(targetTilt.updated()){
      
      // 将电机移动到绝对位置，假定每转 2064 步，叶片向任一方向倾斜的完整行程为半转。
      // 将范围为 -90 至 90 的 targetPos 乘以 11.47，换算为所需电机步数。
      // 注意，此电机的驱动板不支持短路制动状态。
    
      slatMotor->moveTo(targetTilt.getNewVal()*11.47,5);
      LOG1("Setting Shade Position=%d\n",targetTilt.getNewVal());
    }

    return(true);
  }

  ///////////

  void loop() override {

    // 如果窗帘当前的位置或倾斜角度不等于目标值，但电机已停止运行，
    // 则必定已到达目标位置，因此将当前位置设为目标位置。
    
    if(currentPos.getVal()!=targetPos.getVal() && !mainMotor->stepsRemaining()){
      currentPos.setVal(targetPos.getVal());
      LOG1("Main Motor Stopped at Shade Position=%d\n",currentPos.getVal());
    }

    if(currentTilt.getVal()!=targetTilt.getVal() && !slatMotor->stepsRemaining()){
      currentTilt.setVal(targetTilt.getVal());
      LOG1("Slat Motor Stopped at Shade Tilt=%d\n",currentTilt.getVal());
    } 
            
  }
  
};

////////////////////////////////////

void setup() {

  Serial.begin(115200);

  homeSpan.begin(Category::WindowCoverings,"Motorized Shade");

  // 务必更改下方的引脚编号，使其与你的 ESP32 设备匹配！
  // 本示例指定的引脚编号适用于原始 ESP32，但可能导致 ESP32-S2、-S3 或 -C3 崩溃。

  SPAN_ACCESSORY("My Window Shade"); 
    new DEV_WindowShade(new Stepper_TB6612(23,32,22,14,33,27), new Stepper_A3967(18,21,5,4,19));   // 为每块驱动板实例化驱动程序，并指定所用的 ESP32 引脚
}

//////////////////////////////////////

void loop(){
  
  homeSpan.poll();  
}
