# TLV8 特征

大多数 HomeKit 特征存储单个数值或简单字符串。  但是，HomeKit 还支持两种存储格式：简单的字节列表（**DATA** 格式）和由标签与值构成的结构化列表（**TLV8** 格式）。  Apple 定义的特征均未使用 DATA 格式，但 HomeSpan 包含此格式，以便为非 Apple 应用创建自定义特征。

相比之下，HomeKit 在初始配对过程中，以及每次在 HomeKit 与 HomeSpan 设备之间建立新的安全（已验证）连接时，都会大量使用 TLV8 格式。  此外，还有各种 Apple 定义的特征使用 TLV8 格式存储和传输多组值，每组值均表示为任意长度的字节数组。

## TLV8 格式概述

TLV8 格式本身相当简单。  一个 TLV8 对象由一个或多个 TLV8 *记录*构成，其中记录的第一个字节代表标识标签 TAG（范围 0-255），第二个字节代表值的长度 LENGTH，其余与 LENGTH 等长的字节代表值 VALUE 本身，始终采用*字节数组*形式（即由 0 个或更多 *uint8_t* 元素组成的数组）。  TLV8 格式有以下值得注意之处：

* 由于 LENGTH 仅用一个字节存储，因此需要超过 255 字节的 VALUE 必须表示为*具有相同 TAG* 的连续 TLV8 记录
* TLV8 对象包含具有相同 TAG 的多个记录是允许的（事实上很常见），但这些记录必须*由具有不同 TAG 的记录隔开*，否则读取数据的解析器将把连续的同 TAG 记录的 VALUE 拼接成一条记录（如上所述）
* 允许 LENGTH 为零的 VALUE 记录，且其仅包含两个字节：一个 TAG 和一个零（表示零长度的 VALUE）。  带有零长度 VALUE 的 TAG 常用于分隔多个具有相同 TAG 的记录
* 如果 VALUE 的字节数组表示单个无符号整数，应采用小端字节序（即最低有效字节在前），并根据需要在末尾补零，使 VALUE 的总 LENGTH 为 1、2、4 或 8 字节（分别表示 uint8_t、uint16_t、uint32_t 和 uint64_t 值）
* 如果 VALUE 的字节数组表示字符串，则不应包含终止空字符，因为 LENGTH 已指明字符串中的字符数量
* 构成 VALUE 的字节本身可以表示另一个完整的 TLV8 对象。  一个“父级”TLV8 对象可递归嵌套任意数量的“子 TLV”
* 解析 TLV8 记录的解析器应忽略任何不符合预期的 TAG，不报错。  缺少解析器要求的 TAG 可能是错误，但包含解析器无法识别的 TAG 并不是错误
* **不**可能明确确定 TLV8 记录中的 VALUE 字节数组究竟用于表示无符号整数、字符串、任意字节序列、子 TLV 对象，还是其他内容。  对于给定 TLV8 记录，唯一的标识信息是其 TAG 编号，范围为 0-255。  不存在将 TAG 类型映射至 VALUE 类型的通用模式或 TLV8 协议。  TAG 编号是任意的，用户必须查阅每个特征的文档，了解预期的 TAG 编号，以及对于该特定特征，各个 VALUE 表示的内容
* 由于 HomeKit 的数据传输通常用 JSON 表示，而 JSON 是纯文本格式，因此 HomeKit 要求控制器与配件之间传输 JSON 时，必须先将 TLV8 记录进行 base-64 编码。

幸运的是，HomeSpan 包含专用的 TLV8 库（见下文），能够自动处理上述诸多问题，使你无需担心解析超过 255 字节的 TLV8 记录、将数值转换为小端字节序，或者对记录进行 base-64 编码/解码，就可以读取、创建和处理 TLV8 数据。

## *TLV8()*

使用上述构造函数创建 HomeSpan TLV8 **类**的实例，即可构建一个空 TLV8 对象，可以在其中添加和处理 TLV8 记录。  TLV8 对象实例化为派生自 `std::list<tlv8_t>` 的标准 C++ 链表容器，其中 *tlv8_t* 是用于存储单个 TLV8 记录的不透明结构体。[^opaque]

另外，如下所示，许多 TLV8 方法使用链表的*常量*迭代器，由类型定义 *TLV8_itc* 表示。[^iterators] 

[^opaque]:*tlv8_t* 结构体之所以不透明，是因为通常不需要直接创建该结构体或与其数据交互。  注意，除了上述 TLV8 专用方法之外，如有需要，也可以将任何 `std::list` 方法用于 TLV8 对象。

[^iterators]:使用 TLV8 库不需要深入掌握 C++ 容器和迭代器，但对容器和迭代器有基本了解，将使该库更容易学习和使用。

向 TLV8 对象添加通用 TLV8 记录的方法如下：

* `TLV8_itc add(uint8_t tag, size_t len, const uint8_t *val)`

  * 其中 *tag* 是要添加记录的 TAG 标识符，*val* 是指向包含 *len* 个元素的字节数组的指针
  * 示例：`TLV8 myTLV; uint8_t v[]={0x01, 0x05, 0xE3, 0x4C}; tlv.add(1, sizeof(v), v);
  * 将 *val* 设置为 NULL 会在 TLV8 对象中为 TLV8 记录预留 *len* 字节的空间，但不会复制任何数据
  * 此方法返回指向生成的 TLV8 记录的 TLV8 常量迭代器，以便需要时在之后引用该记录

除了上述适用于任何数据类型的通用方法外，以下方法便于添加含有特定常用数据类型的 TLV8 记录：

* `TLV8_itc add(uint8_t tag, uintXX_t val)`
  * 添加包含单个无符号数值 *val*（即 uint8_t、uint16_t、uint32_t 或 uint64_t）的 TLV8 记录
  
* `TLV8_itc add(uint8_t tag, const char *val)`
  * 添加包含以空字符结尾的字符串 *val* 中除终止空字符外所有字节的 TLV8 记录
  
* `TLV8_itc add(uint8_t tag, TLV8 &subTLV)`
  * 添加包含整个 TLV8 对象 *subTLV* 的所有字节的 TLV8 记录
  
* `TLV8_itc add(uint8_t tag)`
  * 添加仅包含 TAG 标识符的零长度 TLV8 记录

注意，如果*添加*具有相同 TAG 标识符的连续记录，TLV8 库将拼接其数据并合并成单条记录。  例如，`myTLV.add(1,13); myTLV.add(1,300)` 将合并生成一条包含数据 0x0D2C01 的 3 字节记录，其中第一个字节表示数值 13，后两个字节表示数值 300。  这或许是你想要的结果，但很可能并非你的本意。

相反，要创建两个具有相同标签值的独立记录，只需在二者之间插入具有不同 TAG 标识符的零长度记录，作为“分隔符”，如下：`myTLV.add(1,13); myTLV.add(255); myTLV.add(1,300);`  这里我们用 TAG 标识符 255 代表分隔符，但此选择是任意的，除非该 TAG 恰好被此特征用于其他用途（通常使用 0 或 255 作为分隔符的 TAG 标识符）。

在 TLV8 对象中查找包含特定 TAG 标识符的 TLV8 记录的方法如下：

* `TLV8_itc find(uint8_t tag)`

  * 其中 *tag* 是要查找的 TAG 标识符
  * 返回指向*第一条*匹配记录的 TLV8 常量迭代器；无匹配记录时返回 *end()*

要将搜索范围限制为特定记录集合，可添加可选的起始和结束迭代器 *it1* 和 *it2*：

* `TLV8_itc find(uint8_t tag [, TLV8_itc it1 [, TLV8_itc it2]])`
  
  * 返回指向常量迭代器 *it1* 至 *it2* 范围内*第一条*与指定 *tag* 匹配的记录的 TLV8 常量迭代器
  * 搜索范围包含 *it1*，但不包含 *it2*
  * 无匹配记录时返回 *it2*
  * 若未指定 *it2*，则默认为 *end()*；若未指定 *it1*，则默认为 *begin()*
  * 注意，`myTLV.find(tag)` 等效于 `myTLV.find(tag, myTLV.begin(), myTLV.end())`

使用 C++ 的 `auto` 关键字通常是保存 `find()` 和 `add()` 方法返回的 TVL8_itc 迭代器的最佳方式。  例如，`auto myIT = myTLV.find(6)` 将 *myIT* 设置为常量迭代器，指向 *myTLV* 中第一条 TAG 标识符为 6 的 TLV8 记录。

查找特定 TLV8 记录中存储的数据 VALUE 的 LENGTH 的方法如下：

* `int len(TLV8_itc it)`
  * 其中 *it* 是指向特定 TLV8 记录的常量迭代器
  * 返回相关记录中存储的数据 VALUE 的长度，对于零长度记录，可能为零
  * 如果 *it* 指向 TLV8 对象的 *end()*，则返回 -1

`len()` 方法的典型用途是同时检查 TLV8 对象是否包含特定 TAG 标识符，以及该 TAG 对应的 LENGTH 是否与预期值相符。  例如，如果某个特征要求 TAG 标识符为 6 的 TLV8 记录包含 32 字节的注册编号，可以执行以下检查：

```C++
auto myIT = myTLV.find(6);
if(myTLV.len(myIT)!=32)
  Serial.printf("Error: TAG 6 is either missing or of improper length\n");
else 
  Serial.printf("TAG 6 containing 32 bytes of data has been found\n");
```

将 TLV8 对象中的所有记录打印到串口监视器的方法如下：

* `void print()`
  
  * 将所有 TLV8 记录打印到串口监视器，每行一条
  * 输出格式为：TAG(LENGTH) VALUE [NUMERIC]，其中
    * TAG = TAG 标识符 (0-255)
    * LENGTH = VALUE 字节数组的长度（可以为零）
    * VALUE = VALUE 字节数组中所有字节按顺序组成的十六进制列表（仅在 LENGTH>0 时显示）
    * NUMERIC = 将 VALUE 中的字节按小端字节序解释所得的无符号整数
      * 仅在 LENGTH<=8 时显示此十进制数值
      * 若 LENGTH=0，则改为显示单词 "null"
    

要将打印范围限制为特定的记录集合，可添加可选的起始和结束常量迭代器 *it1* 和 *it2*：

* `void print(TLV8_itc it1 [, TLV8_itc it2])`
  
  * 打印常量迭代器 *it1* 和 *it2* 之间的所有 TLV8 记录
  * 打印范围包含 *it1*，但不包含 *it2*
  * 若未指定 *it2*，则仅打印 *it1* 所指向的记录
  * 注意，`myTLV.print()` 等效于 `myTLV.print(myTLV.begin(), myTLV.end())`

`print()` 生成的输出可能包含一些非常长的行，尤其是当部分 TLV8 记录的 VALUE 表示其他完整 TLV8 对象时（称为子 TLV 或“嵌套”TLV）。  要递归打印所有子 TLV 对象，请使用以下方法：

* `void printAll()`
  
  * 将所有 TLV8 记录递归打印到串口监视器，每行一条
  * 检查每个 TLV8 记录，并尝试将记录作为子 TLV 对象解析
    * 如果解析成功，打印记录，然后对子 TLV 调用 `printAll()`
    * 否则，打印记录并结束此递归分支
  * 每行的格式与 `print()` 相同，只是 TAG 显示该分支上所有 TAG 的完整路径
  * 注意，如果 TLV8 对象包含多层嵌套的子 TLV，则输出可能非常庞大
  * 警告：解读输出时需要谨慎[^subTLVs]
  
[^subTLVs]:`printAll()` 方法假定任何与子 TLV 格式一致的 VALUE 都必然是子 TLV，即使它只是简单的数值。  例如，`add(10,65536)` 会生成一条 TAG 标识符为 10、4 字节 VALUE 为 0x00000100 的记录。  `printAll()` 方法将显示此记录以及 NUMERIC=65536，但还会将此 VALUE 解释（进而显示）为子 TLV，其中包含一条 TAG 标识符=0 的零长度记录和另一条 TAG 标识符=1 的零长度记录，因为该 VALUE 可以被成功解析成这样的结构。

TLV8 对象管理自身的所有内部内存需求，超出作用域或被删除时，会释放全部资源和内存。  但是，如果需要“擦除”TLV8 对象的所有内容，同时保留对象以便重新填入新数据，可以使用以下方法：

* `void wipe()`
  * 擦除所有 TLV8 记录并释放所有相关内存
  * 保留一个可重新使用的空 TLV8 对象

## *TLV8_itc()*  

*TLV8_itc* 类型的对象是指向 TLV8 对象中具体 *tlv8_t* 记录（或 *end()*）的常量迭代器。  TLV8 迭代器用于访问、读取和写入任意给定 TLV8 记录的数据元素，因此是 TLV8 库的关键部分。  不过，如果正确使用 TLV8 库，你很少需要直接使用构造函数实例化 *TLV8_itc*。  可以直接使用前文提到的 C++ `auto` 关键字。

可以对 TLV8_itc 迭代器进行解引用，使用以下方法处理单个 TLV8 记录中的数据：

* `uint8_t getTag()`
  
  * 返回 TLV8 记录的 TAG 标识符 (0-255)
  * 示例：`uint8_t tag = myIT->getTag()` 或等效的 `uint8_t tag = (*myIT).getTag()`

* `size_t getLen()`
  
  * 返回 TLV8 记录的 VALUE 字节数组的 LENGTH
  * 示例：`size_t len = myIT->getLen()` 或等效的 `size_t len = (*myIT).getLen()`
  
* `uint8_t *get()`
  
  * 返回指向 TLV8 记录 VALUE 字节数组首个元素的 `uint8_t *`
  * 对于零 LENGTH 的 TLV8 记录，返回值为 NULL
  * 示例：`uint8_t *v = myIT->get();` 或等效的 `uint8_t *v = (*myIT).get();`
  * `(uint8_t *)` 类型转换运算符已重载，因此也可以直接解引用迭代器来获得同一个 `uint8_t *` 指针
    * 示例：`auto myIT = myTLV.find(6); uint8_t *v = *myIT;`
    * 注意，仅当编译器能够根据代码上下文确定需要自动转换为 `uint8_t *` 指针时，此方式才有效

* `uint8_t get()[i]`
  * 返回 VALUE 字节数组中的第 *i<sup>th</sup>* 个元素
  * 示例：`uint8_t n = myIT->get()[i]` 或等效的 `uint8_t n = (*myIT).get()[i]`
  * 下标运算符也已重载，因此可以直接解引用迭代器来获得第 *i<sup>th</sup>* 个元素
    * 示例：`uint8_t n = (*myIT)[i]`
  * 注意，没有范围检查，因此请确保 *i* 不会尝试引用 VALUE 字节数组末尾之外的元素

* `T getVal<class T>()`
  * 此模板函数假定 VALUE 字节数组以小端字节序存储无符号整数，并返回单个 *T* 类型的数值
  * *T* 可以是 *uint8_t*、*uint16_t*、*uint32_t* 或 *uint64_t*（未指定时，*T* 默认为 *uint32_t*）
  * 示例：`auto myIT = myTLV.add(50,60000); uint16_t n = myIT->getVal<uint16_t>();`
  * 只要 sizeof(*T*) >= 字节数组的 LENGTH，此方法就会返回正确的数值。例如：
    * 对于包含 2 字节的 VALUE 字节数组，将 *T=uint64_t* 设定后返回*正确*的数值
    * 对于包含 4 字节的 VALUE 字节数组，将 *T=uint16_t* 设定后返回*错误*的数值
  * 对于所有零 LENGTH 的 TLV8 记录，此函数均返回零 

### 使用上述方法的详细示例

以下代码：

```C++
TLV8 myTLV;   // instantiates an empty TLV8 object

myTLV.add(1,8700);                       // add a TLV8 record with TAG=1 and VALUE=8700
auto it_A = myTLV.add(2,180);            // add a TLV8 record with TAG=2 and VALUE=180, and save the iterator that is returned

uint8_t v[32];                           // create a 32-byte array, v, and fill it with some data
for(int i=0;i<32;i++)
  v[i]=i;
  
myTLV.add(200,32,v);                     // add a TLV8 record with TAG=200 and copy all 32 bytes of array v into its VALUE

myTLV.add(50,60000);                     // add a TLV8 record with TAG=50 and VALUE=60000
myTLV.add(255);                          // add a zero-length TLV8 record with TAG=255 to act as separator
myTLV.add(50,120000);                    // add a TLV8 record with TAG=50 and VALUE=120000
myTLV.add(255);                          // add a zero-length TLV8 record with TAG=255 to act as separator
myTLV.add(50,180000);                    // add a TLV8 record with TAG=50 and VALUE=180000
myTLV.add(255);                          // add a zero-length TLV8 record with TAG=255 to act as separator
auto it_B = myTLV.add(50,240000);        // add a TLV8 record with TAG=50 and VALUE=240000, and save the iterator that is returned

auto it_C = myTLV.find(50);                   // find an iterator to the first TLV8 record with TAG=50;
auto it_D = myTLV.find(50,std::next(it_C));   // find an iterator to the first TLV8 record with TAG=50 that occurs AFTER it_C;

auto it_E = myTLV.find(200);             // find an iterator to first TLV8 record with TAG=200;

Serial.printf("results of myTLV.print():\n\n");

myTLV.print();                           // print the contents of myTLV to the Serial Monitor

Serial.printf("\n");

// print content of it_A:

Serial.printf("it_A: TAG=%d, LENGTH=%d, Value=%d\n", it_A->getTag(), it_A->getLen(), it_A->getVal());

// print content of it_B using alternative syntax:

Serial.printf("it_B: TAG=%d, LENGTH=%d, Value=%d\n", (*it_B).getTag(), (*it_B).getLen(), (*it_B).getVal());

// print contents of it_C and it_D, based on previous find() above:

Serial.printf("it_C TAG=%d, LENGTH=%d, Value=%d\n", (*it_C).getTag(), (*it_C).getLen(), (*it_C).getVal());
Serial.printf("it_D TAG=%d, LENGTH=%d, Value=%d\n", (*it_D).getTag(), (*it_D).getLen(), (*it_D).getVal());

// you can also use the results of find() directly without saving as a separate iterator, though this is computationally inefficient:

if(myTLV.find(1)!=myTLV.end())      // check for match
  Serial.printf("Found: TAG=%d, LENGTH=%d, Value=%d\n", myTLV.find(1)->getTag(), myTLV.find(1)->getLen(), myTLV.find(1)->getVal());

// sum up all the bytes in it_E:

int sum=0;
for(int i=0; i < it_E->getLen(); i++)
  sum+= (*it_E)[i];

Serial.printf("it_E TAG=%d, LENGTH=%d, Sum of all bytes = %d\n", (*it_E).getTag(), (*it_E).getLen(), sum);

// create a "blank" TLV8 record with TAG=90 and space for 16 bytes:

auto it_F = myTLV.add(90,16,NULL);

// copy the first 16 bytes of it_E into it_F and print the record:

memcpy(*it_F,*it_E,16);
myTLV.print(it_F);
```

生成以下输出：

```C++
results of myTLV.print():

1(2) FC21 [8700]
2(1) B4 [180]
200(32) 000102030405060708090A0B0C0D0E0F101112131415161718191A1B1C1D1E1F
50(2) 60EA [60000]
255(0)  [null]
50(4) C0D40100 [120000]
255(0)  [null]
50(4) 20BF0200 [180000]
255(0)  [null]
50(4) 80A90300 [240000]

it_A: TAG=2, LENGTH=1, Value=180
it_B: TAG=50, LENGTH=4, Value=240000
it_C TAG=50, LENGTH=2, Value=60000
it_D TAG=50, LENGTH=4, Value=120000
Found: TAG=1, LENGTH=2, Value=8700
it_E TAG=200, LENGTH=32, Sum of all bytes = 496
90(16) 000102030405060708090A0B0C0D0E0F
```

## 读取和写入 TLV8 特征

如 [API 参考](Reference.md) 完整记录的那样，以下 *SpanCharacteristic* 方法用于将 TLV8 对象读写至 TLV8 特征：

* `getTLV(TLV8 &tlv)`
* `getNewTLV(TLV8 &tlv)`
* `setTLV(TLV8 &tlv)`

这些方法类似于数值型特征使用的 `getVal()`、`getNewVal()` 和 `setVal()` 方法。 

注意，使用上述方法*不*需要创建将记录拆分为每组 255 字节的独立字节数组，也不需要将任何内容进行 base-64 编码或解码。  相反，可以从特征直接读取数据到 TLV8 对象，以及将 TLV8 对象直接写入特征。[^getString]

有关实际使用 TLV8 特征的详细示例，请参阅[教程示例 19 - TLV8_Characteristics](../examples/19-TLV8_Characteristics)，其中演示了如何使用 **DisplayOrder** TLV8 特征来设置电视服务的输入源在“家庭”App 中的显示顺序。 

[^getString]:由于 TLV8 特征以 base-64 编码字符串的形式存储，如有需要，始终可以用 `getString()` 读取 base-64 文本，或使用 `getData()` 将字符串解码为代表整个 TLV8 对象的完整字节数组。  另外，如果确实不想用 HomeSpan 的 TLV8 库生成 TLV8 对象，而倾向于自行创建符合 TLV8 格式的字节数组，也可以这样做，然后使用 `setData()` 将生成的字节数组保存至 TLV8 特征，该方法会自动完成 base-64 编码。  或者，如果还想自行进行 base-64 编码（为什么呢？），也可以这么做，然后直接使用 `setString()` 将得到的编码文本保存至 TLV8 特征。

### 写入响应请求

对于大多数特征，当“家庭”App 向 HomeSpan 发送更新值的请求时，它是在指示 HomeSpan 执行某种操作，例如“将灯泡亮度调至 30%”或“将门的目标状态设为打开”。  对此类请求，“家庭”App 期望收到的反馈基本上仅为“OK”或“NOT OKAY”消息，这就是每个服务的 `update()` 方法返回布尔值的目的。

不过，有时“家庭”App 向 HomeSpan 发送的是信息请求，而不是执行任务的直接指令。  在这种情况下，“家庭”App 并不期望配件设备仅返回 OK/NOT-OKAY 消息，而是期望其更新特征值，并且*不是*使用“家庭”App 所发送的新值，而是使用它所请求的信息。  然后，期望在更新结束后将此信息传回“家庭”App。  

此过程称为“写入响应请求”（Write-Response Request），也是设置 TLV8 特征的主要目的，因为 TLV8 对象非常适合存储结构化信息。 

虽然该过程复杂，但 HomeSpan 会处理所有协议细节。  你只需要关注读取 TLV8 特征，并按照以下方式使用所需的 TLV8 响应更新该特征：

* 首先，在适用服务的 `update()` 循环中，检查“家庭”App 是否请求更新 TLV8&nbsp;特征；
* 如果是，则创建新的 TLV8 对象，并使用 `getNewTLV()` 将已更新特征的内容加载到该 TLV8 对象；
* 随后，使用上述 TLV8 库的方法，读取 TLV8 对象中的 TAG 和 VALUE，确定“家庭”App 所传递的数据及其期望返回的信息（依据特征的规范）；
* 接着，创建*第二个* TLV8 对象，并使用上述 TLV8 库方法创建适当的 TAG 和 VALUE，以响应信息请求（同样依据特征的规范）；
* 最后，使用 `setVal()` 将第二个 TLV8 对象更新至 TLV8 特征

HomeSpan 会在 `update()` 循环结束后的响应中，自动将你放入 TLV8 特征的新 TLV8 数据发回“家庭”App。 

---

[↩️](../README.md#resources) 返回欢迎页面
