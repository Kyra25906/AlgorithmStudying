# 第13章 map 与 multimap

把学号 3 的成绩登记为 80，随后改为 95。如果直接拿学号当数组下标，遇到八位学号就可能浪费大量空间。用 <map> 中的 map<int,int>，第一个 int 是用来定位的键，第二个 int 保存成绩。只有登记过的学号需要占一条记录。

## 先看一次查询怎样改变数据

|语句|执行后的表|原因|
|---|---|---|
|std::map<int,int> m;|空|还没有学生|
|m.find(3)|空|查不到，返回 end()|
|m[3]|3 → 0|补入键，int 值初始化为 0|
|m.try_emplace(3,80)|3 → 0|键已存在，保留原值|
|m.insert_or_assign(3,95)|3 → 95|已有记录就覆盖|

所以用 if (m[id] == 0) 判断缺考会把未登记者写进表，还会混淆真实零分。先保存 auto it = m.find(id)，确认 it != m.end() 后，it->first 是学号，it->second 是成绩。已确定键存在也可以用 at，缺键会抛出 std::out_of_range。

## 为什么计数时反倒喜欢下标

读入 cat、dog、cat，执行 ++freq[word]。第一次访问 cat，先补 0 再加到 1。第三次直接把已有的 1 加到 2。遍历 for (const auto& [word,n] : freq) 会按键顺序得到 cat 2、dog 1。引用避免复制字符串。键受排序约束，修改成绩可以通过非 const 迭代器写 second。

## 一个键需要多个值怎么办

若要按分数找所有同分者，用 multimap<int,int> 存分数和学号。插入 (80,3)、(80,7)、(95,2) 后，equal_range(80) 返回两个迭代器。左端指向学号 3，右端指向分数 95 的记录，循环在右端之前停下。没有匹配时两端相同。一个分数可对应多人，因此 multimap 没有下标操作。

有 n 条记录时，按键定位 O(log n)，再读 k 条匹配项共 O(log n + k)。插入保持已有迭代器有效，删除只使被删项失效。

## 跟着代码运行

在仓库根目录运行下列命令。程序用 assert 检查预期结果。正常结束时没有输出，试着把一个预期值改错，观察哪一步失败。

```powershell
g++ -std=c++17 stl/examples/13-maps.cpp -o lesson.exe
./lesson.exe
```

[完整源文件](../examples/13-maps.cpp)

```cpp
#include <cassert>
#include <map>
int main()
{
    std::map<int, int> m;
    assert(m.find(3) == m.end());
    int initial = m[3];
    assert(initial == 0);
    m.try_emplace(3, 80);
    assert(m.at(3) == 0);
    m.insert_or_assign(3, 95);
    assert(m.at(3) == 95);
    std::multimap<int, int> mm{{80, 3}, {80, 7}, {95, 2}};
    auto [lo, hi] = mm.equal_range(80);
    int sum = 0;
    for (auto it = lo; it != hi; ++it)
        sum += it->second;
    assert(sum == 10);
}
```

## 自测

第一次登记 0 分后执行 try_emplace(id,90)，学生的分数是多少？

[看解答](../solutions/13-maps.md)
