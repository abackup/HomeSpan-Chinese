# 使用二维码配对

使用 HomeKit 设备的 8 位数字*设置代码*进行配对，需要执行以下操作：

* 从“家庭”App 在本地网络上找到的未配对 HomeKit 设备列表中，选择要配对的特定 HomeKit 设备
* 将该设备的*设置代码*输入“家庭”App。

上述步骤的顺序取决于你是手动输入*设置代码*，还是从打印的标签上扫描。

相比之下，使用**二维码**配对 HomeKit 设备时，只需扫描二维码。  不需要识别想要配对的设备。  “家庭”App 将在本地网络中搜索该设备，并在找到后自动与其配对。

之所以能够这样做，是因为二维码包含一个由 4 个字符组成的*设置 ID*，它对于与该二维码关联的设备是唯一的。  二维码还嵌入设备的其他配对信息，例如其类别（如灯具、风扇、门）以及其 8 位数字*设置代码*。

HomeSpan 支持使用二维码进行配对，并将 "HSPN" 用作默认*设置 ID*。  不过，如果准备通过二维码配对多台设备，则需要确保每台设备都具有唯一的*设置 ID*。  可以使用以下两种方法之一更改设备上的*设置 ID*：

* 在 HomeSpan [命令行接口](https://github.com/HomeSpan/HomeSpan/blob/master/docs/CLI.md) 中输入 'Q \<code\>'，将新代码存储在设备的 NVS 中；或者
* 在程序中使用 `homeSpan.setQRID(const char *ID)` 方法直接指定二维码的*设置 ID*。 
  

优先顺序如下：  如果程序中包含对 `homeSpan.setQRID(const char *ID)` 的调用，则使用指定的 ID。  否则，HomeSpan 将在 NVS 中搜索已存储的*设置 ID*。  如果没有找到，HomeSpan 默认使用 "HSPN" 作为*设置 ID*。

请注意，如果不打算使用二维码配对设备，所有设备都可以保留默认*设置 ID* "HSPN"，因为此 ID 仅用于通过二维码启动配对过程，没有其他用途。

### 创建可扫描的二维码

正如可以根据 HomeSpan 设备的*设置代码*创建自己的可扫描标签一样（参阅 [HomeSpan 用户指南](https://github.com/HomeSpan/HomeSpan/blob/master/docs/UserGuide.md#creating-a-scannable-tag)），也可以创建自己的可扫描二维码来配对 HomeSpan 设备。  最简单的方法可能是使用 Apple 的 Xcode 附加组件 [HomeKit 配件模拟器](https://developer.apple.com/documentation/homekit/testing_your_app_with_the_homekit_accessory_simulator) 中附带的 HomeKit 二维码生成器。

![二维码生成器](images/QRCode.png)

如上图所示，模拟器的二维码生成器需要输入以下字段：

* **Version（版本）**。  始终设为零，否则“家庭”App 无法识别二维码。
* **Reserved（保留）**。  始终设为零，否则“家庭”App 无法识别二维码。
* **Category（类别）**。  将此项设置为与 HomeSpan 设备的类别相匹配（例如灯泡、风扇、门锁）。  请注意，“家庭”App 只在首次扫描二维码时将此项用于显示。  “家庭”App 实际上不会检查二维码中列出的类别是否与正在配对的设备类别一致。
* **Setup Flags（设置标志）**。  这些标志提供有关 HomeKit 设备支持哪些配对方法的信息。  HomeSpan 仅支持 IP 配对，因此应选中该复选框，并将其他两个留空。  不过，无论勾选哪些复选框（甚至不勾选），看起来都无关紧要，因为“家庭”App 似乎不会将此信息用于任何用途。
* **Setup Code（设置代码）**。  这是通过 [HomeSpan 命令行接口 (CLI)](https://github.com/HomeSpan/HomeSpan/blob/master/docs/CLI.md) 或 [HomeSpan WiFi 设置网页](https://github.com/HomeSpan/HomeSpan/blob/master/docs/UserGuide.md#setting-homespans-wifi-credentials-and-setup-code) 为设备设定的 8 位数字*设置代码*。  请注意，上方截图中显示的代码是未自行设置代码时 HomeSpan 使用的默认值。
* **Setup ID（设置 ID）**。  这是在程序中使用 `homeSpan.setQRID(const char *id)` 方法为 HomeSpan 设备设定的 4 字符*设置 ID*。  如果没有在程序中指定二维码设置 ID，HomeSpan 将使用默认值 "HSPN"（如上面的示例所示），除非已通过 [CLI](CLI.md) 使用 'Q' 命令更新了此设备的默认值。  请注意大小写有区别！  HSPN 与 "hspn" 不同。
* **Setup Payload（设置载荷）**。  这是上述输入所产生的输出结果，也是显示的二维码所代表的文本。  HomeKit 设备的设置载荷始终以 "X-HM://" 开头，随后是 9 个字母数字字符，最后是明文形式的*设置 ID*。  如果没有更改 HomeSpan 的默认*设置代码*或*设置 ID*，就可以通过“家庭”App 扫描此图形来配对设备。  更简单的方法是直接使用相机扫描 - iPhone 会识别出这是 HomeKit 二维码，并为你打开“家庭”App。

你可能已经注意到，二维码含有附加图形，例如左上角的 Apple HomeKit 标志。  这完全是出于美观目的，“家庭”App 配对时不需要它。  同样，在右上角以大号数字显示设备的 8 位数字*设置代码*，也仅用于美观，并非配对所必需；不过，如果扫描二维码有困难，希望手动将*设置代码*输入“家庭”App，这可能很方便。

“家庭”App 实际扫描的完整图形中，只有二维码本身这一部分，这意味着可以使用任何允许输入任意文本的通用二维码生成器来创建兼容 HomeKit 的二维码。  需要输入这种二维码生成器的文本当然就是设置载荷。  有一种相对简单的算法可以为每台 HomeSpan 设备生成正确的设置载荷文本，但让 HomeSpan 来完成更为简单。

这是因为每当设置或更改*设置代码*时，HomeSpan 都会自动在 Arduino 串口监视器上显示 HomeSpan 设备所需的设置载荷文本。  **只需将串口监视器上显示的设置载荷文本复制到通用二维码生成器中，就大功告成了 — 你已创建好可以用来配对 HomeSpan 设备的可扫描二维码。**

### 设置载荷算法（*选读*）

HomeKit 设备的设置载荷始终以 "X-HM://" 开头，随后是九个 36 进制数字，编码设备的所有配对参数，最后是设备的明文*设置 ID*。

> 36 进制数字使用字符 0-9 和 A-Z（仅大写！）表示数字 0-35，就像十六进制数字 0-9 和 A-F 表示数字 0-15 一样。  例如，十进制数 91 在 36 进制中表示为 2S (91 = 2 * 36 + 19)

九个 36 进制数字应编码由以下数据元素组成的一个 45 位字（按最高有效位至最低有效位的顺序排列）：

* 第 45-43 位 -  "Version"（版本）字段 (0-7)。  始终设为 0
* 第 42-39 位 -  "Reserved"（保留）字段 (0-15)。  始终设为 0
* 第 38-31 位 -  设备的配件类别 (0-255)
* 第 30 位 -  始终设为 0
* 第 29 位 -  如果设备支持 BLTE 配对，则设为 1，否则设为 0
* 第 28 位 -  如果设备支持 IP 配对，则设为 1，否则设为 0
* 第 27 位 -  如果设备支持 NFC 配对，则设为 1，否则设为 0
* 第 26-0 位 - 设备的 8 位数字*设置代码*（0-99999999）

结果必须为 9 位，不足时在前面补零。

---

（译者注）一个配对二维码在线生成网页 [homekit-code-generator](https://luisfontes19.github.io/homekit-code-generator/) ,遗憾的是没有设置 ID 选项，需要修改的可以另存为网页修改代码实现。

[↩️](../README.md#resources) 返回欢迎页面
