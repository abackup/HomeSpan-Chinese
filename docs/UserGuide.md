# HomeSpan 用户指南
1. [简介](#introduction)
2. [入门](#getting-started)
3. [HomeSpan 设备状态](#homespan-device-status)
4. [设备命令模式](#device-command-mode)
5. [设置 HomeSpan 的 WiFi 凭据和设置代码](#setting-homespans-wifi-credentials-and-setup-code)
6. [配对至 HomeKit](#pairing-to-homekit)
7. [恢复出厂设置](#factory-reset)
8. [创建可扫描标签](#creating-a-scannable-tag)

## 简介 <a name="introduction"></a>
本指南介绍如何设置和配置**已完成编程**、用于控制一台或多台电器的 HomeSpan 设备，包括如何：

* 观察 HomeSpan 状态 LED，判断设备的状态
* 使用 HomeSpan 控制按钮
* 在设备命令模式下操作设备
* 将设备连接至家庭 WiFi 网络并将 WiFi 凭据存储到设备中
* 断开设备与家庭 WiFi 网络的连接，并从设备中清除 WiFi 凭据
* 将设备与 Apple HomeKit 进行配对
* 选择你自己的设置代码，用于将设备与 Apple HomeKit 配对
* 解除设备与 Apple HomeKit 的配对
* 恢复出厂设置

本指南不涵盖 HomeSpan 设备所控制的任何电器（如灯具、风扇、窗帘等）的具体操作。  并且，以下说明假设你将通过 WiFi 将设备连接到家庭网络（而非通过以太网接口连接），且设备同时配有 HomeSpan 状态 LED 和 HomeSpan 控制按钮。

## 入门 <a name="getting-started"></a>

***欢迎使用 HomeSpan！***

HomeSpan 设备从一开始就专为 Apple HomeKit 设计，使你可以直接通过 iPhone 或 Mac 上的“家庭”App，或通过 iPhone、Mac 或 HomePod 上的 Siri 语音控制一台或多台电器，例如灯具、风扇或车库门。

要将 HomeSpan 设备与 HomeKit 配合使用，设备必须：

1. 已连接至你的家庭 WiFi 网络，并且
1. 已与你的 HomeKit 账户配对。

由于 HomeSpan 设备通常没有显示屏，HomeSpan 会通过状态 LED 的不同闪烁模式告知你正在执行的操作。  同样，由于 HomeSpan 设备通常没有键盘，你可以通过在不同时机、以不同方式按下和按住控制按钮来告诉 HomeSpan 你希望它执行什么操作。

如果你是 HomeSpan 新手，且首次配置新设备，请先阅读下文前两个章节。  然后按照后两个章节中的说明，将设备连接到家庭 WiFi 网络，并使用 iPhone 将设备与 HomeKit 账户配对。

如果正在设置一台此前以未知方式配置过的现有设备，可能需要先执行一次[恢复出厂设置](#factory-reset)，从全新的设置开始。

祝你使用愉快！

## HomeSpan 设备状态 <a name="homespan-device-status"></a>

在配置 HomeSpan 之前，需要先判断设备的状态。  HomeSpan 设备通过 HomeSpan 状态 LED 指示状态：根据设备当前状态，LED 会常亮、熄灭、慢闪或快闪。   设备的 5 种主要状态如下：

#### WIFI_NEEDED

如果状态 LED 每 3 秒亮起一次，说明设备没有存储任何 WiFi 凭据，因此无法连接到 WiFi 网络。  这是新设备以及任何已清除 WiFi 凭据的设备的正常状态。  请参阅 [设置 HomeSpan 的 WiFi 凭据和设置代码](#setting-homespans-wifi-credentials-and-setup-code)，了解如何输入家庭网络的 WiFi 名称及密码并将其存储到设备中。

#### WIFI_CONNECTING

如果状态 LED 反复亮起 1 秒、随后熄灭 1 秒，表示设备正在使用其存储的 WiFi 凭据尝试连接 WiFi 网络。   设备将保持此状态，直到：

* HomeSpan 成功连接至 WiFi 网络；
* 你通过下文的[设备命令模式](#device-command-mode)修改或清除设备的 WiFi 凭据，并重启 HomeSpan；
* 你执行[恢复出厂设置](#factory-reset)。

#### PAIRING_NEEDED

如果状态 LED 每 3 秒亮起两次，说明设备已连接到 WiFi 网络，但尚未与 Apple HomeKit 配对。  如何将设备与 Apple HomeKit 配对，请参阅[配对至 HomeKit](#pairing-to-homekit)。

#### PAIRED

如果状态 LED 处于点亮状态，但每 3 秒熄灭两次，表示设备已连接至 WiFi 网络，*并且*已与 HomeKit 配对，*但*正在等待 HomeKit 联系设备并启动安全连接。  此过程不受 HomeSpan 控制 - HomeKit 家庭中枢应自动在你的网络中搜索已配对的 HomeSpan 设备，并在找到设备时与之建立安全连接。

#### CONNECTED

如果状态 LED 常亮，说明设备已连接至本地 WiFi 网络，已与 Apple HomeKit 配对，并已建立至少一个与 HomeKit 的安全连接。  **处于此状态的设备应已完全可以正常运行。**

请注意，HomeSpan 初次启动后，HomeSpan 状态 LED 应始终有某种活动。[^states] 如果 LED 完全熄灭（甚至不闪烁），设备很可能未供电！

[^states]: 关于 HomeSpan 全部状态和状态 LED 闪烁模式的完整列表，请参阅 [HomeSpan 状态及其状态 LED](HS_STATUS.md) 页面。

## 设备命令模式 <a name="device-command-mode"></a>

设备命令模式允许执行各种配置操作，只要设备处于上述任意状态，即可随时访问此模式。

要进入设备命令模式，请按住控制按钮 3 秒，此时状态 LED 应开始快速闪烁（每秒 10 次）。  松开按钮后，设备将切换到设备命令模式。

在设备命令模式中，可以从以下五种可能的操作中选择一种：

1. *退出设备命令模式*。  如果无意中进入了设备命令模式，请选择此操作退出并返回之前的状态。

1. *重启设备*。  如果设备未按预期运行，简单重启通常就能纠正错误。

1. *启动 HomeSpan 设置接入点*。  HomeSpan 设置接入点提供临时 WiFi 网络和 Web 界面，用于输入家庭网络的 WiFi 凭据，并可选择创建自己的 HomeKit 设置代码。  分步说明请参阅[设置 HomeSpan 的 WiFi 凭据和设置代码](#setting-homespans-wifi-credentials-and-setup-code)。

1. *解除设备与 Apple HomeKit 的配对*。  正常操作时，可以通过 iPhone 或 Mac 上的“家庭”App 控制所有 HomeKit 设备的配对和解除配对。不过，在某些情况下可能需要手动解除设备配对。  通常通过对设备执行完整的[恢复出厂设置](#factory-reset)来实现，但这样也会删除 WiFi 凭据。  此操作允许在保留所有其他设备设置的同时解除设备配对。

1. *清除已存储的 WiFi 凭据*。  这可以从设备中删除 WiFi 凭据而不丢失任何 HomeKit 配对数据，之后便可以使用新的 WiFi 凭据设置设备。

首次启动设备命令模式时，状态 LED 将每秒闪烁一次，表示已选择操作 1。  要选择操作 2，请短按并松开控制按钮。  状态 LED 此时将呈现双闪模式，每组闪烁间隔一秒，表示已选择操作 2。  每按一次控制按钮，就会选择下一项操作，并使状态 LED 按操作编号闪烁。  到达操作 5 后再按一次控制按钮，将重新选择操作 1。

要执行所选操作，请按住控制按钮 3 秒，此时状态 LED 将开始快速闪烁（每秒 10 次）。  松开按钮后，HomeSpan 将执行所选操作，并改变状态 LED 的闪烁模式，以反映执行操作后设备的新状态。

如果自启动设备命令模式起 120 秒（2 分钟）内没有执行任何操作，将自动执行操作 1 并退出设备命令模式。

##	设置 HomeSpan 的 WiFi 凭据和设置代码 <a name="setting-homespans-wifi-credentials-and-setup-code"></a>

要将 HomeSpan 设备配置为连接至家庭 WiFi 网络，首先必须将 iPhone 直接连接到设备，以便输入 WiFi 凭据。[^credentials]   此连接通过 **HomeSpan 设置接入点**建立 - 这是 HomeSpan 专门为此目的启动的临时 WiFi 网络。

[^credentials]: 当设备连接至计算机时，也可以在程序中以编程方式设置 HomeSpan 设备的 WiFi 凭据和 HomeKit 设置代码，或者通过 HomeSpan 的[命令行接口](CLI.md)在串口监视器中进行设置。  详见 [HomeSpan WiFi 和以太网连接](Networks.md)。

要启动 HomeSpan 设置接入点，请进入[设备命令模式](#device-command-mode)并执行操作 3。   操作 3 执行后，状态 LED 的模式将切换至快速双闪（每秒两组），确认设置接入点已启动。

接下来，在 iPhone 上导航至“设置 → 无线局域网”，然后选择 ***Homespan-Setup*** 网络。  随后输入 ***homespan*** 作为密码，并点击“加入”。  成功连接到设备后，状态 LED 会通过明显减慢双闪节奏进行确认：从每秒两组变为每两秒一组。

连接确认后不久，iPhone 应自动加载 HomeSpan 设置网页。  从下拉框中选择你的 WiFi 网络，输入 WiFi 密码，然后点击 `SUBMIT`（提交）继续。  或者可以点击 `CANCEL`（取消）终止设置过程，此时 HomeSpan 将关闭其临时 WiFi 网络，并在不做任何更改的情况下重启设备。

点击 `SUBMIT`（提交）后，HomeSpan 将尝试连接所选 WiFi 网络，以验证 WiFi 凭据。  这时状态 LED 将开始亮起 1 秒、随后熄灭 1 秒，以表示设备正在尝试连接。  如果设备连接失败，会每隔 5 秒重试一次，直到连接成功，或者你点击 CANCEL（取消）（这将返回 HomeSpan 设置页面）。

如果 HomeSpan 成功连接至 WiFi 网络，将打开一个新的网页报告连接成功。  同一页面还让你有机会修改 HomeSpan 用于将设备与 Apple HomeKit 配对的设置代码。   可以自行选择 8 位数字代码，也可以将该字段留空以保留当前设置代码。  首次使用的用户可以将此字段留空，此时 HomeSpan 将使用其默认设置代码（有关默认设置代码的详细说明，请参阅[配对至 HomeKit](#pairing-to-homekit)）。  请注意，以后始终可以对此进行更改。

还请注意，HomeSpan 在任何时候都无法显示设置代码，所以请务必记下你所选择的代码，以便稍后将设备与 Apple HomeKit 配对时使用。

如果对所做更改感到满意，请点击 `SAVE`（保存）完成设置过程。  HomeSpan 将关闭设置接入点并重启设备，使其进入 **WIFI_CONNECTING** 状态，同时尝试使用你刚刚保存的 WiFi 凭据连接 WiFi 网络。  或者，点击 `CANCEL`（取消），在不做任何更改的情况下重启设备。

请注意，HomeSpan 设置接入点只会保持活动状态 300 秒（5 分钟）。  如果未在该时间内完成设置过程，HomeSpan 将自动终止设置接入点并重启设备，而不做任何更改。

还可以随时按住控制按钮 3 秒，强制终止 HomeSpan 设置接入点，此时状态 LED 将开始快速闪烁（每秒 10 次）。  松开按钮后，HomeSpan 将关闭设置接入点，并在不做任何更改的情况下重启设备。

##	配对至 HomeKit <a name="pairing-to-homekit"></a>

只要 HomeSpan 设备处于 **PAIRING_NEEDED** 状态，即可随时与 Apple HomeKit 配对。  如果设备处于 **WIFI_NEEDED** 状态，则必须先连接到家庭 WiFi 网络，才能与 HomeKit 配对（请参阅[设置 HomeSpan 的 WiFi 凭据和设置代码](#setting-homespans-wifi-credentials-and-setup-code)）。  如果设备已经处于 **PAIRED** 状态，但未显示在 HomeKit 中，可能需要手动解除设备配对，才能重新配对。

为了降低恶意行为者远程配对 HomeKit 设备并接管控制权的可能性，HomeKit 要求使用设备专属设置代码来授权配对过程。  此唯一的 8 位数字代码不会存储在设备本身（以防黑客提取代码），通常印在设备所附的标签上。  只有可以实际接触标签的人才能知道设置代码，进而将设备与 HomeKit 配对。 

HomeSpan 在新设备上首次运行时，默认使用 **466-37-726** 作为设置代码。   为方便配对过程，下方提供包含 HomeSpan 默认设置代码的可扫描标签：

![默认设置代码](images/defaultSetupCode.png)

即使设备恢复出厂设置，该代码也会保留。  不过，如上文所述，可以（并且应该）在首次设置设备时将其更改为唯一代码；也可以在丢失设置代码，或设备由他人设置且你不知道其使用的代码时随时更改。  关于如何修改设置代码，详见[设置 HomeSpan 的 WiFi 凭据和设置代码](#setting-homespans-wifi-credentials-and-setup-code)。  另请参阅[创建可扫描标签](#creating-a-scannable-tag)，了解如何根据你选择的代码创建可扫描标签。  请注意，这完全是可选的。  HomeKit 并不要求设备设置代码具备可扫描版本。

要开始配对过程，请在 iPhone 上打开“家庭”App，选择“添加配件”（位于“家庭”App 右上角的 + 图标下方），然后按照 iPhone 的说明扫描设置代码。

* 如果尚未修改默认设置代码，请扫描上面的标签。
* 如果已修改设置代码，并已使用该代码创建可扫描标签，请立即扫描。
* 如果已修改设置代码但未创建可扫描标签，请选择表示无法扫描代码的选项，这样就可以稍后在过程中手动输入代码。

接下来，“家庭”App 应显示可用的 HomeKit 配件列表。  选择你的 HomeSpan 设备（如果没有显示，请退出此过程并重试）。

如果已经扫描了可扫描标签上的此设备设置代码，“家庭”App 将开始配对过程。  否则，现在将要求你手动输入设置代码。

请注意，HomeSpan 不是商业设备，因此未经 Apple 认证。  “家庭”App 会就此发出警告，并询问你是否仍要添加配件。  假设选择同意，“家庭”App 随后将完成将 HomeSpan 设备作为新配件、配件组或网桥添加至 HomeKit 的过程。 

按照“家庭”App 其余说明完成此过程。  如果操作成功，设备上的状态 LED 应先显示设备从 **PAIRING_NEEDED** 状态转换为 **PAIRED** 状态，最终进入 **CONNECTED** 状态。  不久后，你的 HomeSpan 设备应在“家庭”App 中显示为一个（或多个）新卡片，随时可以控制。  恭喜！  你的设备现在已经完全可以正常工作了。

## 恢复出厂设置 <a name="factory-reset"></a>

设备处于上述 5 种主要状态中的任何一种时，均可恢复出厂设置。  要开始恢复出厂设置，请按住控制按钮 10 秒。  3 秒后，状态 LED 将开始快速闪烁（每秒 10 次）。  此时不要松开按钮，否则 HomeSpan 将进入设备命令模式！

10 秒后，状态 LED 将熄灭。  松开控制按钮后，HomeSpan 将继续清除所有存储的 WiFi 凭据和所有 HomeKit 配对数据（HomeKit 设置代码除外），随后重启设备。

## 创建可扫描标签 <a name="creating-a-scannable-tag"></a>

*本节完全为选读内容*。

可扫描标签（例如上方显示的包含 HomeSpan 默认设置代码的标签）需要一种名为 *Scancardium* 的 Apple 专用字体，并带有比例正确的边框。  幸运的是，在 Mac 上很容易创建这种标签，因为 Apple 在操作系统中附带了此字体的文件，不过在 *Pages* 或 *Keynote* 中使用前，需要先进行安装。

要安装，先打开 Mac 上的 *Finder*（访达），进入顶层文件夹（通常名为 "Macintosh HD"），然后在 *Finder* 的搜索栏输入 ***scancardium***。  这样应该会在 *Finder* 的主窗口中找到文件 **Scancardium_2.0.tff**。  接下来，双击文件，在 *Font Book*（字体册）中打开。  然后，在 *Font Book* 中点击 `Install Font`（安装字体）。  现在即可使用 *Scancardium* 字体。

要创建可扫描标签，请在 *Pages* 或 *Keynote* 中按以下尺寸构建一个带边框的简单文本框：

![设置代码格式](images/formatSetupCode.png)

只要保持相同的比例，文本框可以变大或变小。  例如，10pt 字体可以配合宽 75pt、高 25pt、边框 1pt 的文本框使用。  不要忘记将文本居中对齐，并如图所示加入必需的连字符。  这样就可得到一个能够在配对过程中通过 HomeKit 扫描的标签。

请注意，如果在 *Pages* 或 *Keynote* 的字体下拉框中找不到 *Scancardium* 选项，可以在 *Pages* 或 *Keynote* 应用的菜单栏中选择“格式 → 字体 → 显示字体”，从而调出所有已安装的字体列表，并在其中搜索、选择 *Scancardium*。

另外，作为使用可扫描标签的替代方案，HomeSpan 可以使用更现代的二维码方法进行配对。  详见[使用二维码配对](QRCodes.md)。

---

[↩️](../README.md#resources) 返回欢迎页面
