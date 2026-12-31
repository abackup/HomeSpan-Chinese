# 将配对数据从一台设备克隆到另一台设备

### HomeSpan 配对数据

即使两台不同的 ESP32 设备运行着完全相同的程序，它们仍然是不同的设备。这是因为每个 HomeSpan 配件都有唯一的 17 字符设备 ID、唯一的 32 字节长期公钥（LTPK）和唯一的 64 字节长期私钥（LTSK）。HomeSpan 首次在新设备上运行时，将在设备的非易失性存储（NVS）中查找这些数据。如果找到，则加载数据以供使用。如果未找到，HomeSpan 则生成一套新的随机密钥，并将此数据保存在 NVS 中。这些数据会被永久保存，不过也可以在 CLI 中输入 'H' 来擦除，使得 HomeSpan 在下次重启时生成一套新的随机密钥。

HomeSpan 首次与 HomeKit 配对时，一个或多个 HomeKit 控制器的 36 字符设备 ID 和 32 字节 LTPK 将安全地传输给 HomeSpan 配件。随后，这些密钥被保存在设备的 NVS 中以永久保留（不过可通过 'H' 命令擦除）。

配件的设备 ID、LTPK 和 LTSK，以及每个已配对控制器的设备 ID 和 LTPK，统称为设备的*配对数据*。你可以通过在 CLI 中输入 's' 来查看任何 HomeSpan 配件的配对数据（LTSK 除外）。以下是一个示例：

```
*** HomeSpan Status ***

IP Addresses:      IPv4 = 192.168.1.205  IPv6 = ::  (Band: 2.4 GHz  RSSI=-59  BSSID=34:98:B5:DB:3E:C0)

Accessory ID:      77:D2:F6:99:CE:65                               LTPK: 346A544A876B124E50F9E3CC276A29D23E8B5DD0590138AA59C833A0D2096E37
Paired Controller: A487DE69-81C3-B5ED-8762-C3B9A987F967   (admin)  LTPK: EE12A678DD56C4E9C0D935A341B8E6C6C098A6B3E6D4C5F5F914A54C9E85BA76
Paired Controller: 449AD09E-109D-3EB5-25B4-8A04E5C57D65   (admin)  LTPK: 34A6B57DE881A75B647D2C9C68E76745A3B466577D19E4C78A67A68C4ED959B8

Client #2: 192.168.1.29 ID=A487DE69-81C3-B5ED-8762-C3B9A987F967   (admin)

*** End Status ***
```

### 克隆 HomeSpan 设备

由于每台设备都具有一套唯一的配对数据，所以无法直接将已与 HomeKit 配对的设备替换为另一台尚未配对的设备 - 它们的设备 ID 不同，第二台设备需要单独配对。

如果需要替换设备（例如发生故障或受到损坏），并且已经在“家庭”App 中为该设备创建了许多自定义自动化及场景，则可能会产生问题。用于替换旧设备的新设备会被 HomeKit 视为全新的配件，并且不会与旧设备所关联的任何自动化或场景建立关联。事实上，如果取消旧设备的配对，与该设备相关的自动化及场景将丢失。

要解决此问题，需要能够使用新设备替换发生故障的设备，但*无需*取消旧设备的配对或重新配对新设备。这要求新设备初始化时不使用新的随机生成的设备 ID、LTPK 和 LTSK，而是使用与旧设备*相同*的配对数据。

幸运的是，HomeSpan 提供了将配对数据从一台设备“克隆”到另一台设备的方法。这意味着可以在 HomeKit 无法察觉差别的情况下用新设备替换故障设备（当然前提是新设备运行相同的程序）。事实上，甚至可以将 ESP32 换成 ESP32-S2 或 ESP32-C3。只要程序相同，一旦克隆了配对数据，这些设备实际上就可以进行热替换。  

克隆 HomeSpan 的配对数据包含两个步骤。首先，将一台设备的配对数据输出到串口监视器，然后将这些数据复制并粘贴到第二台设备的串口监视器中。当然，如果第一台设备已经完全损坏，就无法输出其配对数据。如果你在 HomeKit 中创建了许多自动化，不妨输出每台设备的配对数据，并将其保存在纯文本文件中，以便将来需要替换任何设备时使用。

#### 步骤 1：在第一台设备的串口监视器 CLI 中输入 'P'，输出其配对数据

与 's' 命令不同，'P' 命令会将所有配对数据压缩为 *base-64* 数据块，以便复制和粘贴，如下所示：

```
*** Pairing Data used for Cloning another Device

Accessory data:  ZzbH11I8uNx47Y3Bapq3axQfY5uPOrDfC8D2Q6ke2NwWqat/IGa/6ll8xyY8AShMYO2q6h8gZr/qWXzHJjwBKExg7arqFnNsfXUjy43HgNzc6RDI6RjY6OTk6Q0U6NjUb7mHwbmWzrEWca+5frayfmp=
Controller data: YaNJH5JYDAQE4NjI0NTAwNy02Mi1FRUY4ODNENTA2NjdDvTRGLTRBRDEtQjkwRXFM1On32PKvumS+0YgVMaEo53X/TYNzg==
Controller data: MEUwLTREMEUtODk3Ni0yMjBDREQ2RDUxMjjmah3s+Je0GkmAQE0NDQ1NUE2Ni1ExIUkujzeyWfCCRWol/xecsVkjAIYDRQ==

*** End Pairing Data
```

第一行完整地编码了 HomeSpan 配件的配对数据。接下来的两行编码了 HomeKit 用于控制 HomeSpan 设备的两个控制器的配对数据。注意，你的系统可能只有一个控制器，也可能有两个以上。控制器的数量取决于 HomeKit 网络及其配置方式、你拥有哪些设备（Apple TV、HomePod 等）以及你运行的 iOS 版本。

从 CLI 原样复制这些数据，并保存在文本文件中。务必不要遗漏末尾的任何等号，因为它们是 base&#8209;64 数据的一部分！

接下来，关闭第一台设备的电源，或至少将它从 WiFi 网络中移除，以避免两台拥有相同配对数据的设备运行在同一网络上而产生潜在的重复冲突（如果发生这种情况，HomeKit 可能无法正常运行）。如果第二台设备尚未连接，请立即连接并打开其串口监视器。

#### 步骤 2：在第二台设备的串口监视器 CLI 中输入 'C'，以输入刚从第一台设备保存的配对数据

HomeSpan 首先会要求你提供配件配对数据。将此数据（即上文步骤 1 中输出的第一组 base-64 数据）直接复制并粘贴到串口监视器输入窗口，然后按回车键。如果正确复制了数据，HomeSpan 将接受该数据并显示其中编码的设备 ID（不会显示 LTPK 和 LTSK 数据）。该设备 ID 应与原始设备一致。

如果复制或粘贴数据时出现错误，HomeSpan 会告知存在问题，取消该过程，并在不进行任何更改的情况下重启。你也可以在输入 'P' 后*不*输入任何数据而直接按回车键，取消该过程（由于未发生任何数据更改，此操作不会导致重启）。

配件数据被接受后，HomeSpan 将要求输入控制器数据。将已保存文本文件中某一个控制器的 base-64 数据直接复制并粘贴到串口监视器输入窗口，然后按回车键。与之前一样，如果复制和粘贴正确，HomeSpan 将接受数据并显示控制器的设备 ID。如果复制和粘贴错误，HomeSpan 将告知存在错误，取消该过程，并在不进行任何更改的情况下重启。

假设第一个控制器的数据已被接受，HomeSpan 会要求对可能存在的其他控制器重复执行上述过程。继续重复复制并粘贴每个控制器的配对数据。输入所有控制器的配对数据后，当提示输入下一个控制器的数据时，只需不输入任何数据并直接按回车键。空响应表示告知 HomeSpan 已完成控制器数据的添加。

最后，HomeSpan 会要求确认保存新数据。输入 'y' 确认（是）或输入 'n' 取消（否）。如果输入 'n'，HomeSpan 将在不保存任何更改的情况下重启。

如果输入 'y'，HomeSpan 将把所有新的配对数据保存在设备的 NVS 中并重启。重启后，第二台设备将成为第一台设备的完美克隆，HomeKit 应该会像识别原始设备一样识别它。你无需重新配对设备，也不必对“家庭”App 进行任何其他更改。 

❗注意：请勿在同一 HomeKit 网络上运行两台具有相同配对数据的设备。如果想要尝试将一台正常工作的设备克隆到第二台设备，请务必在将数据克隆到第二台设备之前断开第一台设备的电源。完成实验后，在其中一台设备的 CLI 中输入 'H'，以便擦除已克隆的配对数据并重新生成一套唯一的配对数据，这样就能同时接通两台设备而不发生冲突。

### 通过程序检索设备的配对数据

除了使用 'P' CLI 命令在串口监视器中显示设备的配对数据外，也可以在程序中通过代码检索此信息：使用 `homeSpan.getPairingInfo()` 获取配件配对数据，并使用为控制器链表实现的 `pairingInfo()` 方法获取每个控制器的配对数据。例如，'P' CLI 命令本身就使用这些方法来检索并显示设备的配对数据，如下所示：

```C++
// Extract and print the same data Pairing Data that HomeSpan prints to the Serial Monitor when using the 'P' CLI command

Serial.printf("\n*** Pairing Data used for Cloning another Device\n\n");

char *buf;      // declare a character buffer into which the pairing data will be stored

Serial.printf("Accessory data:  %s\n", homeSpan.getPairingInfo(&buf) );    // pass the pointer to your buffer - the function will return this same buffer filled with the Device Pairing Data
free(buf);                                                                 // don't forget de-allocate the memory the getPairingInfo method allocated to store the Pairing Data

for(auto it=homeSpan.controllerListBegin(); it!=homeSpan.controllerListEnd(); ++it){    // create an iterator to loop over all Paired Controllers
  Serial.printf("Controller data: %s\n", it->getPairingInfo(&buf));                     // you can use the same buffer declared above
  free(buf);                                                                            // always de-allocate the space allocated before using the buffer again
}

Serial.printf("\n*** End Pairing Data\n\n");
```

---

[↩️](../README.md#resources) 返回欢迎页面
