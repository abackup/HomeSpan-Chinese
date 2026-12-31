# 消息日志记录

HomeSpan 包含多种不同详细程度的消息日志，以及用于创建自定义日志消息和 Web 日志的内置方法。

## HomeSpan 日志消息

HomeSpan 日志消息通常直接输出到 Arduino 串口监视器，有三个可选的详细程度等级：

|日志级别|输出内容|
|---------|------|
|级别 0|HomeSpan 配置数据及一些基本状态信息|
|级别 1|级别 0 的全部内容，以及更多且更详细的状态消息|
|级别 2|级别 1 的全部内容，以及 HomeSpan 设备发送和接收的所有 HAP 通信数据包|

你可以使用方法 `homeSpan.setLogLevel(uint8_t level)` 在程序中设置*日志级别*，详见 [HomeSpan API 参考](Reference.md)。  级别 0 消息始终输出；只有将*日志级别*设为 1 或更高时，才输出级别 1 消息；只有将*日志级别*设为 2 时，才输出级别 2 消息。  也可以随时通过串口监视器动态更改*日志级别*，输入 'L0'、'L1' 或 'L2' 即可，详见 [HomeSpan 命令行界面](CLI.md)。

也可以将*日志级别*设置为 -1，以完全禁止 HomeSpan 生成的所有日志消息（以及用户自定义的所有日志消息 - 见下文），方法是在 HomeSpan CLI 中输入 'L-1'，或在程序中调用 `homeSpan.setLogLevel(-1)`。  如果 ESP32 正在控制独立的串口外设，禁止所有日志消息输出至串口监视器可能非常有用。  在此类情况下，你可以在设备上实现一个能够自动将日志级别设置为 0 或 -1 的实体开关，这样每次要启用/禁用 HomeSpan 日志消息时，都无需重新编译程序。

注意，*日志级别*设置不影响程序中 `Serial.print()` 或 `Serial.printf()` 语句输出的消息。  为确保可以通过*日志级别*设置控制此类消息，请使用下面的 `LOG()` 宏。  还应注意，*日志级别*设置不会影响 ESP32 操作系统本身生成的任何诊断消息。  这些消息由编译时 Arduino IDE 工具菜单下指定的*Core Debug Level*（核心调试级别）控制。

## 用户自定义日志消息

可以使用 HomeSpan 的 **LOG0()**、**LOG1()** 和 **LOG2()** 宏向任意程序添加自定义日志消息。  使用这些宏创建的消息将按照上述*日志级别*设置输出到 Arduino 串口监视器。  根据所指定的参数数量，每个 **LOGn()** 宏（其中 n=\[0,2\]）有两种形式：

* `LOGn(val)` - 仅指定一个参数时，HomeSpan 使用标准的 Arduino `Serial.print(val)` 方法输出 *val*，即 *val* 可以是几乎任意变量类型。  缺点是无法控制输出格式。  例如，只要将*日志级别*设置为 1 或更高，`int n=255; LOG1(n);` 就会向 Arduino 串口监视器输出数值 "255"。

* `LOGn(const char *fmt, ...)` - 指定多个参数时，HomeSpan 使用 ESP32 的 `Serial.printf(fmt, ...)` 方法输出消息，允许使用标准 C++ *printf* 约定来格式化具有可变数量参数的消息。  例如，只要将*日志级别*设置为 2，`int n=255; LOG2("The value is 0x%X",n);` 就会向 Arduino 串口监视器输出消息 "The value is 0xFF"。

请参阅[示例 7 - MessageLogging](Tutorials.md#example-7---messagelogging)，该教程示例程序演示了这些宏的用法。

## Web 日志记录 

除了将消息记录到 Arduino 串口监视器，HomeSpan 还可以选择在你指定的任意页面地址上提供 Web 日志页面。  由于 Web 日志是 HomeSpan HAP 服务器的一部分，因此其基础地址及端口与设备的相同。  例如，如果设备名称为 *http<nolink>://homespan-4e8eb8504e59.local*（假设端口为 80），并且选择 "myLog" 作为 Web 日志页面地址，则该页面将托管于 *http<nolink>://homespan-4e8eb8504e59.local/myLog*。

HomeSpan 的 Web 日志功能还内置了调用 NTP 时间服务器以设置设备时钟的功能。  此可选功能允许 HomeSpan 创建基于时钟的时间戳（例如 *Sat Apr 16 19:48:41 2022*）。

HomeSpan Web 日志页面本身由三个表格组成：

  * *信息表* - 提供 HomeSpan 生成的状态信息，如设备名称、自上次重启以来的总运行时间和各软件组件的版本号

  * *客户端连接表* - 列出所有活动的客户端连接（类似于 CLI 命令 's'）
    
  * *日志消息表* - 发布 HomeSpan 生成的日志消息以及使用 **WEBLOG()** 宏创建的消息。  此宏仅有 *printf* 风格的形式 `WEBLOG(const char *fmt, ...)`，与上述 LOG() 宏的第二种形式类似。

使用 WEBLOG() 生成的消息*也*会以与 LOG1() 消息相同的优先级回显至 Arduino 串口监视器，即*日志级别*设为 1 或更高时将输出至串口监视器。  Web 日志页面按逆时间顺序显示消息，并附带以下项目：

* *条目编号* - HomeSpan 为每条消息编号，从重启后的第一条消息（编号 1）开始
* *运行时间* - 消息的相对时间，格式为 DDD:HH:MM:SS，从重启后的 000:00:00:00 开始
* *记录时间* - 消息的绝对时间，采用标准 UNIX 格式，前提是启用 Web 日志时配置了 NTP 时间服务器（见下文）
* *客户端* - 创建 WEBLOG() 消息时已连接至 HomeSpan 的客户端 IP 地址。  仅适用于在服务的 `update()` 方法内生成的消息。  在其他所有情况下，客户端设为 '0.0.0.0'
* *消息* - 已格式化的消息文本。  例如，`int ledNumber=5; WEBLOG("Request to turn LED %d OFF\n",ledNumber);` 将产生消息 "Request to turn LED 5 OFF"

要启用 Web 日志（默认关闭），请在程序顶部附近调用方法 `homeSpan.enableWebLog()`，详见 [HomeSpan API 参考](Reference.md)。  此方法允许设置：

* 要存储的 WEBLOG() 消息总数 - 达到设定的上限后，将丢弃较旧的消息以保存较新的消息
* NTP 时间服务器的 URL - 此项可选，仅在希望设备启动时设置时钟的情况下需要
* 设备的时区 - 仅在指定 NTP 时间服务器时需要
* Web 日志页面的 URL - 如果未指定，HomeSpan 将在名为 "status" 的页面上提供 Web 日志。  如果设置为 NULL，HomeSpan 将处理 Web 日志数据，但*不会*响应任何 HTTP 请求来提供 Web 日志页面。  不过，用户仍然可以调用 `homeSpan.getWebLog()` 访问完整 HTML 页面的 Web 日志数据，详见下文

补充说明：

  * 即使*未*启用 Web 日志，也可以在程序中包含 WEBLOG() 消息。  在这种情况下，HomeSpan 不会提供 Web 日志页面，不过如果将*日志级别*设为 1 或更高，WEBLOG() 消息仍将输出至 Arduino 串口监视器
  * 消息**不**存储于 NVS，因此重启之间**不会**保存消息
  * 在浏览器中访问 Web 日志时附带可选查询字符串 *refresh=N*，将使浏览器中的 Web 日志每隔 *N* 秒自动刷新。  这是通过在提供给浏览器的 HTML 中添加 HTTP "Refresh" 响应标头实现的。  例如，*http<nolink>://homespan-4e8eb8504e59.local/myLog?refresh=10* 会让浏览器中的 Web 日志页面每 10 秒刷新一次。  如果 *refresh* 设为小于 1，或查询字符串格式不正确，则 HomeSpan 不会在 HTML 中添加 Refresh 响应标头，也不会发生刷新 
  * HomeSpan 解析浏览器发出的 Web 日志请求时不区分大小写。  例如，在上述示例中使用 *http<nolink>://homespan-4e8eb8504e59.local/MYLOG?REFRESH=10* 也能正常工作 

请参阅[示例 16 - WebLog](Tutorials.md#example-16---weblog)，该教程示例程序演示了 `homeSpan.enableWebLog()` 和 WEBLOG() 宏的用法。

### 自定义样式表 (CSS)

HomeSpan 的 Web 日志通常由浅蓝色背景上的黑色文字组成。  但是，可以调用 `homeSpan.setWebLogCSS(const char *css)` 设置自定义样式表 (CSS) 以更改格式，其中 *css* 使用包含一个或多个自定义样式元素的 [HTML 类](https://www.w3schools.com/html/html_classes.asp)构建。  HomeSpan 为 Web 日志的不同部分实现了以下四个类名：

 * *body* - 此类指定 Web 日志页面主体的样式元素，包括背景颜色和顶部标题文字（其本身的格式为 \<h2\>）
 * *infoTable* - 此类指定*信息表*的样式元素
 * *clientTable* - 此类指定*客户端连接表*的样式元素
 * *logTable* - 此类指定*日志消息表*的样式元素

例如，以下 CSS 更改了主体所使用的颜色，以及三张表中各个元素使用的各种颜色和样式：

```C++
homeSpan.setWebLogCSS(".body {background-color:lightyellow;}"
                      ".body h2 {color:blue;}"
                      ".infoTable {background-color:lightgreen;}"
                      ".clientTable {background-color:yellow;} .clientTable th {color:blue;} .clientTable td {color:black; text-align:center;}"
                      ".logTable {background-color:lightblue;} .logTable th {color:red;} .logTable td {color:darkblue; text-align:center;}"
                     );
```

注意，每当日志级别设置为 1 或更高时，HomeSpan 就会将 Web 日志 HTML 的完整内容（包括你可能在上文指定的 CSS）输出至串口监视器。  在创建自己的 CSS 时，查看此输出可能有所帮助。

### 添加用户自定义数据和/或自定义 HTML

HomeSpan 提供了访问用于生成 Web 日志的文本的钩子，可以扩展它以将自己的数据添加到**首个表格**，也可以更广泛地添加任意自定义 HTML。

要访问此文本，请使用 `homeSpan.setWebLogCallback(void (*func)(String &htmlText))` 设置 Web 日志回调，其中

  * *func* 是返回类型为 *void* 且仅接受一个 *String* 类型参数的函数，并且
  * *htmlText* 是供你添加自定义 HTML 文本的 String 引用

要将自己的数据添加至表格，只需通过添加所需数量的 `<tr>` 和 `<td>` HTML 标签将其放入 String *htmlText*。  如果想结束表格并添加任何其他 HTML，只需在 *htmlText* 中包含 `</table>` 标签，然后添加任何其他自定义 HTML。  例如，可以使用以下函数扩展 Web 日志的首个表格，显示可用 DRAM、结束表格，并提供指向 HomeSpan 代码仓库的超链接：

```C++
void extraData(String &r){
  r="<tr><td>Free DRAM:</td><td>" + String(esp_get_free_internal_heap_size()) + " bytes</td></tr>\n" +
    "</table><p><a href=\"https://github.com/HomeSpan/HomeSpan\">Click Here to Access HomeSpan Repo</a></p>";
}
```

要将此自定义 HTML 文本嵌入 Web 日志，请在程序中调用 `homeSpan.setWebLogCallback(extraData)`。

### 添加 Web 日志网站图标

可以为 Web 日志添加网站图标（favicon），使其显示在浏览器的标签页、书签、阅读列表以及浏览器地址栏中。  要添加网站图标，请在程序中调用 `homeSpan.setWebLogFavicon(const char *faviconURL)`，其中 *faviconURL* 指向包含网站图标的托管**PNG 格式**图片。  大多数浏览器支持 PNG 格式的网站图标，并会根据需要自动缩放图片。  如果调用 `setWebLogFavicon()` 时不传入任何参数，则 HomeSpan 默认使用如下地址的标准 HomeSpan 徽标：
* https://raw.githubusercontent.com/HomeSpan/HomeSpan/refs/heads/master/docs/images/HomeSpanLogo.png
  

对于在白色背景上重新居中的 HomeSpan 徽标版本，请将 *faviconURL* 设置为：
* https://raw.githubusercontent.com/HomeSpan/HomeSpan/refs/heads/master/docs/images/HomeSpanLogoW.png

对于透明背景的徽标版本，请将 *faviconURL* 设置为：
* https://raw.githubusercontent.com/HomeSpan/HomeSpan/refs/heads/master/docs/images/HomeSpanLogoX.png

注意，如果创建自己的 PNG 格式网站图标并托管于自己的 GitHub 仓库，请务必将 *faviconURL* 设置为指向“原始”图片的链接（例如 https:://raw.githubusercontent.com/...），**而不是**指向 GitHub 包装后的图片的链接（例如 http:://github.com/...）


### 从程序内部访问 Web 日志 HTML

除了让 HomeSpan 响应 HTTP 请求并提供 HTML Web 日志页面之外（或作为替代方案），用户还可以直接从程序内部访问 Web 日志页面的 HTML 文本，以进行自定义处理。  由于 Web 日志页面的 HTML 可能非常庞大，因此 HomeSpan 仅在页面被请求时生成其 HTML，并响应 Web 日志 HTTP 请求，按顺序以 1024 字节为一块流式传输 HTML。  因此，HomeSpan 无法直接向用户提供指向完整 Web 日志 HTML 文本的 `char *` 指针。  相反，HomeSpan 向用户提供以下 *homeSpan* 方法，以便在需要时触发 Web 日志页面的生成，并访问其生成的 HTML 文本：

`getWebLog(void (*f)(const char *htmlText, void *data), void *userData)`

 * *f()* - 一个用户自定义的函数，返回 `void` 并接受两个参数：
   * *htmlText* - 指向 HomeSpan 提供的一块以空字符结尾的 HTML 文本（最多 1024 字节）的 `const char *` 指针
   * *data* - 指向任意用户提供的数据 *userData* 的 `void *` 指针
 * *userData* - 指向任意可选用户提供数据的 `void *` 指针，它会作为 *f()* 的第二个参数 *data* 传递

当在程序中调用上述方法时，HomeSpan 将反复调用用户自定义函数 *f()*，并将 Web 日志页面的 HTML 文本块按顺序作为第一个参数 *htmlText* 提供。  所有 HTML 文本块发送到函数 *f()* 后，HomeSpan 会最后一次调用 *f()*，并将 *htmlText* 设为 NULL，表示不再有更多的 HTML 文本块需要发送。

此函数的主要目的是让用户自行提供 HTML Web 日志页面，例如通过安全 HTTPS 通道提供。  注意，该通道可以作为 HomeSpan 通过 HTTP 请求正常提供 Web 日志页面的补充，也可以替代它，这取决于 `homeSpan.enableWebLog()` 方法使用的 URL 参数是否设置为 NULL（禁止 HomeSpan 响应 HTTP 请求提供 Web 日志页面）。

以下伪代码片段展示 `getWebLog()` 的用法：

```C++
...
homeSpan.enableWebLog(50,"pool.ntp.org","UTC",NULL);      // this enables the Web Log for 50 entries and sets the clock, but prevents HomeSpan from responding to any HTTP requests for a Web Log page
...
IF WEBLOG NEEDED THEN{
  homeSpan.getWebLog(myWebLogHandler,NULL);               // this triggers HomeSpan to produce the HTML text for a Web Log page and stream the data to myWebLogHandler without any extra user data
}
...
void myWebLogHandler(const char *htmlText, void *args){   // this is the user-defined Web Log handler (note the optional *arg parameter is not used in this example)
  if(htmlText!=NULL){
    DO SOMETHING WITH htmlText (e.g. transmit it to the user via an HTTPS connection)
  }
  else
    PERFORM ANY CLEAN-UP PROCESSING (e.g. close the HTTPS connection)
  }
}
```

---

[↩️](../README.md#resources) 返回欢迎页面
