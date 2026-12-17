# design 说明：对象数组与指针关系

（对应任务书 08 提交内容中 design.pdf 的 1 页说明，可直接转成 PDF 提交）

## 一、关系图：records[0]、records[1]、records[2] 与 p

    records 数组（连续内存，起始地址 0x1000）
    +--------------+--------------+--------------+
    | records[0]   | records[1]   | records[2]   |
    | 101 张同学   | 202 李同学   | 303 Chen Ming|
    | 4元 已结束   | 12元 已结束  | 0元 使用中   |
    +--------------+--------------+--------------+
      0x1000         0x1020         0x1040
         ^
         |
    p (StudySession*) = findById(records, 3, 101)
    p 本身只占一个指针变量，里面存的是 0x1000

    backup（独立对象，地址 0x2000）
    +---------------------------+
    | backup：从 records[0]     |
    | 复制内容而来的副本        |
    | 101 张同学 2元 已结束     |
    +---------------------------+

标注说明：
- 独立对象（各自占一块内存）：records[0]、records[1]、records[2]、backup。
- 只保存了地址（不是对象本身）：p。p 里存放的是 records[0] 的地址 0x1000，
  对 p 做 p->finish(...) 实际修改的就是 records[0] 本体。
- backup 是用 StudySession backup = records[0]; 复制出来的新对象，
  与 records[0] 内容相同但内存独立，修改 backup 不影响 records[0]。

## 二、四个问题回答

### 1. findById 返回的地址属于哪个对象？

返回的是数组中编号匹配的那个元素本体的地址（&a[i]），即 records[0]、
records[1] 或 records[2] 的地址，不是副本。例如 findById(records, 3, 101)
返回 records[0] 的地址；未找到匹配编号时返回 nullptr（空指针）。

### 2. p->finish 为什么会改变数组元素？

因为 p 保存的是数组元素的地址，p->finish(...) 等价于 (*p).finish(...)，
直接调用的是数组里那个对象自己的成员函数，所以会修改原数组元素的状态
（finished、结束时间、费用）。这正是"通过指针结算"的实现原理。

### 3. backup 与指针 p 分别复制了什么？

- backup（值复制）：StudySession backup = records[0]; 复制的是整个对象
  的全部成员内容（编号、座位、时间、姓名、状态、费用），得到一个独立副本。
  后续 records[0].finish 得 4 元、backup.finish 得 2 元，互不影响。
- p（地址复制）：StudySession* p = findById(...); 只复制了一个内存地址，
  p 与原对象指向同一块内存。通过 p->finish 结算会改变原数组元素本身，
  不存在第二个对象。

### 4. 姓名中的空格怎样保存？

成员用 std::string name 保存。std::string 能完整存储含空格的字符串，
"Chen Ming" 中间的空格作为普通字符一起保存，不会截断。
输入时要用 getline(cin, name) 读取整行（cin >> name 遇到空格会停止），
输出时用 getName() 原样返回即可（测试11 已验证 [Chen Ming] 空格完整）。
