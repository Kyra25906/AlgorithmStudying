# 第17章 节点提取、合并与 pmr

学号 1 录错了，要改成 3，还要保留成绩 10。map 的键决定记录在容器中的顺序，因此 it->first 不能直接赋值。C++17 允许先取出节点，改好键再交回去。

## 一条记录现在归谁管

|操作|a 中的键|节点句柄|
|---|---|---|
|初始|1|尚未创建|
|auto node = a.extract(1)|空|持有 (1,10)|
|node.key() = 3|空|持有 (3,10)|
|a.insert(std::move(node)) 成功|3|空|

extract 按键查找需要 O(log n)。没有找到时得到空句柄，先用 if (node) 检查，再读 key() 和 mapped()。句柄离开作用域时会释放仍持有的节点。插入唯一键容器后查看 result.inserted，失败时 result.position 指向冲突项，未插入的节点在 result.node 中，可改键重试。

## 合并时为什么又插入 1

改键之后，a 只剩 3。若立刻合并键为 1、2 的 b，两条都会转入。示例先往 a 中补回 1，再调用 a.merge(b)，此时 2 能转入，1 在目标中已有，仍留在 b。最后 a 有三项，b 有一项。转移前后两边总数相同。两个 map 的分配器必须相等。源有 m 条、目标有 n 条，逐个定位的成本为 O(m log(n+m))。

## 谁提供节点所需的内存

分配器负责取得和归还存储空间。<memory_resource> 中的 pmr 让容器在运行时选择内存资源。示例先创建 monotonic_buffer_resource，再把它的地址传给 pmr::vector。这样离开作用域时容器先销毁，资源后销毁。这种资源适合整批使用、最后统一释放，单个元素删除通常不会让资源立即回收那块空间。

若想对比速度，给普通 vector 和 pmr::vector 相同的输入、相同的 reserve 策略与优化选项。先核对结果，再把打印移出计时区间，重复运行取中位数。是否包含资源创建和释放也要统一。本例只演示用法。

## 跟着代码运行

在仓库根目录运行下列命令。程序用 assert 检查预期结果。正常结束时没有输出，试着把一个预期值改错，观察哪一步失败。

```powershell
g++ -std=c++17 stl/examples/17-nodes-pmr.cpp -o lesson.exe
./lesson.exe
```

[完整源文件](../examples/17-nodes-pmr.cpp)

```cpp
#include <cassert>
#include <map>
#include <memory_resource>
#include <utility>
#include <vector>
int main()
{
    std::map<int, int> a{{1, 10}}, b{{1, 20}, {2, 30}};
    auto node = a.extract(1);
    assert(node);
    node.key() = 3;
    auto result = a.insert(std::move(node));
    assert(result.inserted);
    a.insert({1, 10});
    a.merge(b);
    assert(a.size() == 3 && b.size() == 1 && b.count(1) == 1);
    std::pmr::monotonic_buffer_resource pool;
    std::pmr::vector<int> values(&pool);
    values.push_back(10);
    assert(values.front() == 10);
}
```

## 自测

如果 3 已经存在，插入失败后如何保住原成绩？

[看解答](../solutions/17-nodes-pmr.md)
