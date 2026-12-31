# 使用 Blinkable 接口创建自定义状态 LED

HomeSpan 状态 LED 通过不同的闪烁模式向用户传达 HomeSpan 的状态信息。  *homeSpan* 的 `setStatusPin()` 和 `setStatusPixel()` 方法分别允许你选择普通 LED 或 NeoPixel LED 作为状态 LED。  不过，使用 *homeSpan* 的 `setStatusDevice(Blinkable *sDev)` 方法，可以将任意实现了 **Blinkable** 接口[^1] 的对象设置为状态 LED，其中 *sDev* 是一个 Blinkable 对象。

要创建自己的 Blinkable 对象，首先创建一个派生自 **Blinkable** 的子类。  接下来，添加构造函数，定义引脚并根据需要执行初始化。  最后，定义以下 **Blinkable** 为使设备闪烁而调用的*必需*方法：

* `void on()` - 打开设备（例如使 LED 点亮）
* `void off()` - 关闭设备（例如使 LED 熄灭）
* `int getPin()` - 返回设备的引脚编号（任何数字均可，不一定是实际的 ESP32 引脚）

例如，以下代码定义了一个用于反相 LED 的 Blinkable 对象：ESP32 引脚为 LOW 时 LED *点亮*，引脚为 HIGH 时 LED *熄灭*：

```C++

// CREATE THIS STRUCTURE SOMEWHERE NEAR TOP OF SKETCH

struct invertedLED : Blinkable {        // create a child class derived from Blinkable

  int pin;                              // variable to store the pin number
  
  invertedLED(int pin) : pin{pin} {     // constructor that initializes the pin parameter
    pinMode(pin,OUTPUT);                // set the pin to OUTPUT
    digitalWrite(pin,HIGH);             // set pin HIGH (which is off for an inverted LED)
  }

  void on() override { digitalWrite(pin,LOW); }        // required function on() - sets pin LOW
  void off() override { digitalWrite(pin,HIGH); }      // required function off() - sets pin HIGH
  int getPin() override { return(pin); }               // required function getPin() - returns pin number
};

...

// THEN USE THE STRUCTURE IN SETUP() TO SET THE STATUS LED

void setup(){

  homeSpan.setStatusDevice(new invertedLED(13));    // set Status LED to be a new Blinkable device attached to pin 13

...
}
```

[^1]: 在 C++ 中，*接口*是仅包含纯虚函数的抽象类。  接口本身无法实例化，但只要定义了所有必需的虚函数，就可以实例化由该接口派生的任何子类。

---

[↩️](Reference.md) 返回到API页面
