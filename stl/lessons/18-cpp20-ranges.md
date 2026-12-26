# 第18章 C++20 contains、erase_if 与 ranges

给定分数 [1,2,3,4]，想临时查看奇数，再决定是否永久删掉偶数。用同一组数据分别观察这两种操作，就能理解 C++20 的视图。

## 先看结果，再看原数组

auto odd = v | std::views::filter(isOdd) 创建一个筛选视图。竖线把左边的范围交给右边的操作。遍历时，迭代器从 1 出发，跳过 2，接着到 3，再跳过 4。读出 1、3 后，v.size() 仍为 4。构造视图无需先复制出一个新 vector，完整扫描仍要 O(n)。

本例的视图借用 v，使用期间 v 必须存活。filter_view 可能缓存起始位置，因此示例在一个小作用域中遍历完视图，再修改 v。修改后如需继续筛选，重新创建视图。

std::erase_if(v,isEven) 会实际删除谓词为真的项。这里返回 2，v 变成 [1,3]。对 vector 需要 O(n) 扫描和搬移，删除位置及其后的迭代器不能继续使用。注意 filter 为真表示保留，erase_if 为真表示删除。

## 为什么 sort 中间有一对大括号

std::ranges::sort(a, {}, &Item::score) 的三个参数依次表示待排序的整个范围、默认升序比较器、投影。投影指明拿记录的哪个部分去比较。比较两条记录时先各取 score，交换位置时移动整条记录。输入 3、1、2 排成 1、2、3。比较次数 O(n log n)，同分者原顺序没有保证。

## 成员查询也可以更直接

m.contains(1) 返回布尔值，不会添加键。对 map 是 O(log n)。若接下来马上要读成绩，直接用 find 保存迭代器可以省掉第二次查找。编译本章请使用 -std=c++20，ranges 算法在 <algorithm>，视图在 <ranges>。

## 跟着代码运行

在仓库根目录运行下列命令。程序用 assert 检查预期结果。正常结束时没有输出，试着把一个预期值改错，观察哪一步失败。

```powershell
g++ -std=c++20 stl/examples/18-cpp20-ranges.cpp -o lesson.exe
./lesson.exe
```

[完整源文件](../examples/18-cpp20-ranges.cpp)

```cpp
#include <algorithm>
#include <cassert>
#include <map>
#include <ranges>
#include <vector>
struct Item
{
    int score;
};
int main()
{
    std::map<int, int> m{{1, 2}};
    assert(m.contains(1));
    std::vector<int> v{1, 2, 3, 4};
    {
        auto odd = v | std::views::filter([](int x) { return x % 2 != 0; });
        std::vector<int> seen;
        for (int x : odd)
            seen.push_back(x);
        assert((seen == std::vector<int>{1, 3}) && v.size() == 4);
    }
    auto removed = std::erase_if(v, [](int x) { return x % 2 == 0; });
    assert(removed == 2 && (v == std::vector<int>{1, 3}));
    std::vector<Item> a{{3}, {1}, {2}};
    std::ranges::sort(a, {}, &Item::score);
    assert(a[0].score == 1);
}
```

## 自测

若把 filter 和 erase_if 都传入 isOdd，两个操作分别留下什么？

[看解答](../solutions/18-cpp20-ranges.md)
