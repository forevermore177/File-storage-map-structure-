本题是 bookstore 大作业的**文件存储部分**的检查。

需要基于文件存储实现一个 key-value database（键值数据库），即在文件上实现类似 `std::map` 的功能。

实现方式不限，可以是块状链表 or whatever you want。**但禁止将非当前指令所需数据存储于内存中。**

本题输入指令有以下三种情况：

1. `insert [index] [value]`
  - 以 `[index]` 为索引，插入值为 `[value]` 的条目
2. `delete [index] [value]`
  - 删除以 `[index]` 为索引、值为 `[value]` 的条目。**请注意，删除的条目可能不存在**
3. `find [index]`
  - 找出所有索引为 `[index]` 的条目，并以 `[value]` **升序**顺序输出，每个 `[value]` 间用一个空格隔开。若索引值为 `[index]` 的条目不存在，则输出 `[null]`。在整个指令输出结束后输出 `\n`

其中，`[index]` 为长度不超过 64 个字节的字符串（无空白字符），`[value]` 为 `int` 范围内的非负整数。

数据中，`[index]` 和 `[value]` 均可能重复，但同一个 `[index]` 对应的 `[value]` 不可重复。