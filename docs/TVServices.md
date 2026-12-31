# 电视服务与特征

HomeSpan 包含若干未在 HAP-R2 中记录的电视服务和特征。  虽然更广泛的 HomeKit 社区已经确定了各电视服务和特征的 UUID 及规范，但只有通过反复试验才能确定其正确用法。  此页面记录了截至 iOS 27.2 使用“家庭”App 在 HomeSpan 中试验各种电视服务和特征的结果。  此文档应当视为可靠，但 Apple 当然可能随时更改此类服务和特征在“家庭”App 中的行为，且不会另行通知。

### `Category::Television`

在 `homeSpan.begin()` 中使用类别 `Category::Television` 来指定电视配件。  这样可使“家庭”App 在配件卡片中显示电视图标。  不过，这似乎仅对第一个实现的配件有效。  如果创建含有多个电视配件的设备，或者将电视配件连接在网桥配件之后，则电视卡片的图标将变成通用 HomeKit 图标。

### `Service::Television()`

使用 `Service::Television()` 服务创建电视配件卡片。  它支持两个主要特征：

* `Characteristic::Active()` - 此 HAP-R2 标准特征用于开启或关闭电视。  它是*必需*特征。

* `Characteristic::ConfiguredName()` - 这是电视的名称，也是*必需*特征。  “家庭”App 似乎会忽略 `AccessoryInformation()` 服务下设置的一般 `Name()` 特征，而仅使用 `ConfiguredName()` 特征作为配件卡片的名称。

根据上述内容，以下代码片段定义了一个具有基本电源开/关功能的简单电视配件：

```C++
new Service::Television();
  new Characteristic::Active(0);                    // set power to OFF at start-up
  new Characteristic::ConfiguredName("Sony TV");    // set name of TV to "Sony TV"
```
使用以下*可选*特征可以实现更高级的电视控制：

* `Characteristic::RemoteKey()` - 此只写数值型特征让 HomeSpan 可以读取 iPhone 控制中心中的遥控器组件所发生的按键操作。  此组件通常用于控制 Apple TV，但似乎也能操作如上所述创建的任何电视配件。  该组件的布局（不可修改）包含 4 个箭头、一个中央选择按钮、一个播放/暂停按钮、一个较大的“返回”按钮和一个“信息”按钮。  按下某个“按键”时，“家庭”App 会向 `Characteristic::RemoteKey()` 发送更新，HomeSpan 可使用常规 `update()` 方法读取该更新。  数值如下：
  
  * 4 = 向上箭头  
  * 5 = 向下箭头
  * 6 = 向左箭头
  * 7 = 向右箭头
  * 8 = 中央选择按钮
  * 9 = 返回按钮
  * 11 = 播放/暂停按钮
  * 15 = 信息按钮
  
* `Characteristic::PowerModeSelection()` - 此只写特征使“查看电视设置”文字出现在“家庭”App 中电视配件的设置页面下。  按下该文字时，“家庭”App 会向 `Characteristic::PowerModeSelection()` 发送值为 0 的更新，HomeSpan 可使用常规 `update()` 方法读取。

* `Characteristic::ActiveIdentifier()` - 此数值型特征用于控制电视的输入源（例如 HDMI-1、HDMI-2、Netflix 等）。  仅在使用 `Service::InputSource()` 定义并关联输入源（见下文）时使用，此时它是*必需*特征。

* `Characteristic::DisplayOrder()` - 此 TLV8 特征用于控制已关联输入源在“家庭”App 中的显示顺序
  * 如果没有使用此特征指定顺序，则“家庭”App 将在选择区域（电源按钮下方）中以随机顺序显示输入源，并根据各输入源的数字标识符在配件的设置页面中按数值顺序显示
  * 此特征使用的 TLV8 对象格式为一系列 TLV8 “Identifier”记录，其中 TAG=1，VALUE 设为特定输入源的标识符；各条“Identifier”记录之间均应以 TAG=0 的空 TLV8 记录分隔
  * 例如，以下代码片段将标识符为 10、20 和 30 的三个输入源的显示顺序设置为 20、30，最后是 10：

```C++
TLV8 orderTLV;             // create an empty TLV8 object named "orderTLV"

orderTLV.add(1,20);        // TAG=1, VALUE=20 (the Identifier of the first Input Source to be displayed)
orderTLV.add(0);           // TAG=0  (empty record used as a separator)
orderTLV.add(1,30);        // TAG=1, VALUE=30 (the Identifier of the second Input Source to be displayed)
orderTLV.add(0);           // TAG=0  (empty record used as a separator)
orderTLV.add(1,10);        // TAG=1, VALUE=10 (the Identifier of the third Input Source to be displayed)

new Characteristic::DisplayOrder(orderTLV);    // instantiate the DisplayOrder Characteristic and set its value to the orderTLV object
```

### `Service::InputSource()`

使用 `Service::InputSource()` 为电视创建新的输入源选项，如 HDMI-1、HDMI-2、Netflix 等。  `Service::InputSource()` 是可选的 - 创建不具备选择不同输入源功能的电视服务完全没问题。  但是，如果使用，每个新增输入源服务都应在与其对应电视服务所在的*同一个*配件中定义，而且***必须***使用 `addLink()` 关联至相应的电视服务。  如果“家庭”App 发现任何未关联至电视服务的输入源服务，将产生非预期行为。

输入源可以出现在“家庭”App 中的两个位置。  第一个位置是打开电视的控制选项时（即长按配件卡片）显示于电源开/关按钮下方的输入源“选择器”。  可以通过它更改电视的输入源。  第二个位置是电视配件的设置页面。  在此处可以更改输入源的名称，以及选择是否在输入源选择器中显示或隐藏特定的输入源。

总体思路是，程序应实现包含全部可能输入源的电视配件，所用名称与电视上的标签相匹配，例如 "HDMI 1"、"Component 1"、"HDMI 2" 等。  如果电视遥控器具有 Netflix、HBO Max、Amazon Prime 等专用按键，也可以将这些按键添加到列表中。  创建此通用列表后，便可在需要时直接在“家庭”App 内重命名各个输入源。  例如，可以将 "HDMI 1" 重命名为 "Comcast Cable"，将 "HDMI 2" 重命名为 "Sony Blue-Ray"。  如果没有任何设备连接到 "Component 1" 输入源，可以选择将其从输入源选择器中隐藏。  这样，你便可以轻松修改电视输入源，而无需更改或更新 HomeSpan 程序。

所有这些功能均通过使用以下特征实现：

* `Characteristic::ConfiguredName()` - 与用于 `Service::Television()` 时类似，此*必需*特征允许设置输入源的默认名称

* `Characteristic::Identifier()` - 此*必需*数值型特征为每个输入源设置一个 ID。  任何无符号 32 位数值均可作为 ID，只要它是*唯一*的，且未被同一电视服务中的任何其他输入源使用。  使用“家庭”App 中的输入源选择器选择某个输入源时，`Television()` 服务（见上文）的 `Characteristic::ActiveIdentifier()` 将更新为与所选输入源对应的 ID 相匹配的值。  在 HomeSpan 中只需使用 `update()` 方法确定 `Characteristic::ActiveIdentifer()` 何时更新，并根据其值确定所选的输入源。

* `Characteristic::IsConfigured()` - 此*必需*特征确定输入源是否已配置为供电视使用。  如果 `IsConfigured()` 设为 0，则该输入源不会出现在设置页面上，也不会出现在输入源选择器的选项中。  如果 `IsConfigured()` 设为 1，则该输入源将出现在设置页面上，而是否显示为输入源选择器的选项取决于 `Characteristic::CurrentVisibilityState()` 的值，如下文所述。

* `Characteristic::CurrentVisibilityState()` - 此*必需*特征决定输入源是否会显示为输入源选择器中的选项。  如果 `CurrentVisibilityState()` 设为 0，且 `IsConfigured()` 设为 1，则该输入源将显示在输入源选择器中。  如果 `CurrentVisibilityState()` 设为 1，或 `IsConfigured()` 设为 0，则该输入源不会显示在输入源选择器中。

* `Characteristic::TargetVisibilityState()` - 如果定义此*可选*特征，将在设置页面的输入源名称旁创建复选框，允许选择在输入源选择器中显示或隐藏该输入源。  注意，`TargetVisibilityState()` 和 `CurrentVisibilityState()` 特征的协同方式与任何一对当前状态/目标状态特征基本相同。  点击某输入源名称旁的复选框会使“家庭”App 向 HomeSpan 发送更新请求；颇有意思的是，值为 0 表示复选框*已选中*，而 1 表示*未选中*（与你可能预想的相反！）。  如果在 HomeSpan 中读取此更新，则可以使用 `setVal()` 将 `CurrentVisibiltyState()` 更改为与 `TargetVisibilityState()` 一致。  `CurrentVisibilityState()` 更新之后，“家庭”App 就会相应地更新其输入源选择器中显示的输入源列表。

### `Service::TelevisionSpeaker()`

此服务允许你在通过 iPhone 遥控器组件（位于 iPhone 控制中心）操作电视时，使用 iPhone 的实体音量控制按钮调整电视音量。  与上述输入源服务类似，电视扬声器服务***必须***使用 `addLink()` 关联至电视服务。  电视扬声器服务支持以下特征：

* `Characteristic::VolumeControlType()` - 此*必需*只读特征据称用于设置音量控制行为，但似乎没有任何效果，不过如果未定义它就会出现问题！

* `Characteristic::VolumeSelector()` - 此*必需*只写特征会在用户通过 iPhone 的遥控器组件操作电视并按下实体音量控制按钮时更新。  按下音量加按钮时，“家庭”App 发送数值 0，按下音量减按钮时则发送数值 1。  可以为派生自 `TelevisionSpeaker()` 服务的类创建 `update()` 方法，以常规方式读取这些值。

* `Characteristic::Mute()` - 此*可选*特征会在用户通过 iPhone 的遥控器组件操作电视并按下静音图标时更新。  每次按下时，“家庭”App 会交替向 HomeSpan 发送 `true` 和 `false` 更新值，不过静音图标似乎并不显示其状态。  可以为派生自 `TelevisionSpeaker()` 服务的类创建 `update()` 方法，以常规方式读取这些值。

* 
### 示例

* 请参阅 [*File → Examples → HomeSpan → Other Examples → Television*](../examples/Other%20Examples/Television)，其中包含完整的可运行示例，演示上述所有服务和特征的用法。
* 有关如何使用 TLV8 记录和 DisplayOrder 特征的详细信息，请参阅[教程示例 19 - TLV8 特征](../examples/19-TLV8_Characteristics)。

### 鸣谢

非常感谢 @unreality 提交 PR，将电视相关代码及其相关功能纳入项目！

---

[↩️](../README.md#resources) 返回欢迎页面
