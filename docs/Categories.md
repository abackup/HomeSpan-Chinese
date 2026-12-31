# HomeSpan 配件类别

每个 HomeSpan 设备都必须分配一个 HomeKit 配件类别。HomeSpan 将这些类别实现为 C++ 类，其名称的拼写和大小写与 Apple 在 HAP-R2 第 13 节中规定的完全一致，只是去除了空格。  HomeSpan 的配件类别定义在 HomeSpan 的 `Category` 命名空间中。  例如，HomeSpan 将*车库门开门器（Garage Door Openers）*类别（HAP 类别 4）定义为 `Category::GarageDoorOpeners`，可以在初始化 HomeSpan 时按如下方式使用：

```C++
homeSpan.begin(Category::GarageDoorOpeners,"Acme Garage Door Lifts");
```

下表列出了 HomeSpan 的所有类别。

### 配件类别
|序号|类别|中文|
|:-:|--------------------------- | :------------------------------: |
| 1|AirConditioners | 空调 |
| 2|AirPurifiers | 空气净化器 |
| 3|Bridges |桥接|
| 4|Dehumidifiers |除湿机|
| 5|Doors |门|
| 6|Fans |风扇|
| 7|Faucets |水龙头|
| 8|Lighting |灯|
| 9|Locks| 锁|
| 10|GarageDoorOpeners |车库门开启器|
| 11|Heaters |加热器|
| 12|Humidifiers |加湿器|
| 13|IPCameras |网络摄像机|
| 14|Other |其他|
| 15|Outlets |插座|
| 16|ProgrammableSwitches |可编程开关|
| 17|SecuritySystems |安全系统|
| 18|Sensors |传感器|
| 19|ShowerSystems| 淋浴系统|
| 20|Sprinklers |洒水器|
| 21|Switches |开关|
| 22|Thermostats |恒温器|
| 23|VideoDoorbells| 可视门铃|
| 24|Windows |窗户|
| 25|WindowCoverings |窗帘|
| 26|Television |电视|

请注意，HomeKit 主要使用设备的配件类别来确定设备配对时在“家庭”App 中显示的图标。  除了这一纯粹的外观功能外，分配给设备的类别并不会以任何方式限制该设备能够实现哪些服务或特征。

---

[↩️](../README.md#resources) 返回欢迎页面
