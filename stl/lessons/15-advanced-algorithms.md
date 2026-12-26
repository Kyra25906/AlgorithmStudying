# 第15章 归并、集合、排列与堆

两个小组的签到编号已排序，A 为 [1,2,2]，B 为 [2,3]。如果题目要求保留全部签到和只保留共同签到，你对编号 2 的处理会不同。

## 同一对输入，四种结果

|算法|结果|某个数在 A、B 分别出现 a、b 次时保留几次|
|---|---|---|
|merge|1 2 2 2 3|a+b|
|set_union|1 2 2 3|max(a,b)|
|set_intersection|2|min(a,b)|
|set_difference(A,B)|1 2|max(a-b,0)|

以交集为例，开头 1 小于 2，B 后续只会更大，因此可以跳过 1。两侧都读到 2 时输出一次，同时前进。剩余的 2 小于 3，跳过后 A 用完，扫描结束。每个位置最多前进一次，时间 O(n+m)。

四个算法都在 <algorithm>。前四个参数给出两段按同一规则排序的半开区间。第五个参数给出写入位置。空 vector 的 begin() 没有可写元素，用 <iterator> 里的 back_inserter(out) 让每次写入调用 push_back。另建输出容器，避免覆盖正在读取的输入。

## 如何枚举所有不同排列

从 [1,1,2] 开始，next_permutation 依次变成 [1,2,1]、[2,1,1]，再调用会恢复最小排列并返回 false。先排序，再用 do 处理当前排列、while 请求下一项，起始排列也能被处理。单次最坏 O(n)，不同元素很多时排列数会迅速增长。

## 已经有 vector，怎样取走最大值

make_heap 用 O(n) 把原区间建成堆，默认最大元素在 front()。追加 9 后，只有旧前缀是堆，用 push_heap 把最后一项纳入堆。对非空堆调用 pop_heap 后，最大值到了 back()，前 n−1 项仍是堆。先读 back() 再 pop_back() 才会缩短长度。两次调整各 O(log n)。只需反复入堆出堆时，第十一章的 priority_queue 会代办这些操作。

## 跟着代码运行

在仓库根目录运行下列命令。程序用 assert 检查预期结果。正常结束时没有输出，试着把一个预期值改错，观察哪一步失败。

```powershell
g++ -std=c++17 stl/examples/15-advanced-algorithms.cpp -o lesson.exe
./lesson.exe
```

[完整源文件](../examples/15-advanced-algorithms.cpp)

```cpp
#include <algorithm>
#include <cassert>
#include <iterator>
#include <vector>
int main()
{
    std::vector<int> a{1, 2, 2}, b{2, 3}, o;
    std::set_union(a.begin(), a.end(), b.begin(), b.end(), std::back_inserter(o));
    assert((o == std::vector<int>{1, 2, 2, 3}));
    std::vector<int> v{1, 2, 3};
    assert(std::next_permutation(v.begin(), v.end()));
    assert((v == std::vector<int>{1, 3, 2}));
    std::make_heap(v.begin(), v.end());
    assert(v.front() == 3);
    v.push_back(9);
    std::push_heap(v.begin(), v.end());
    std::pop_heap(v.begin(), v.end());
    assert(v.back() == 9);
    v.pop_back();
    assert(v.front() == 3);
}
```

## 自测

把差集的两个输入交换，结果是什么？

[看解答](../solutions/15-advanced-algorithms.md)
