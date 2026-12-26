# 第14章 unordered 容器与自定义哈希

在网格上走三步，依次到达 (1,2)、(2,1)、(1,2)。想知道每个格子被访问几次。坐标可能很大，也可能为负，直接开二维数组很浪费。只记录走过的点就够了。

## 读懂类型声明

std::unordered_map<P,int,H> 中 P 是坐标，int 是次数，H 是计算哈希值的函数对象。H{}(p) 会调用结构体的 operator()。默认相等判断用 p == q，所以示例给 P 定义了 operator==，要求横纵坐标同时相等。

查找时容器先用哈希值定位一个桶，再在桶内检查键是否相等。不同键可能落入同一桶，这叫冲突。即使两个点的哈希值相同，相等判断也能分清它们。反过来，相等的键必须产生相同哈希值，否则查询可能去错桶。

## 手算一次插入

第一次 ++visits[p] 为 (1,2) 建立计数 1。第二个点 (2,1) 的 x 不同，单独建记录。第三次即使新建了一个 P 对象，坐标仍和第一项相等，因此原计数变为 2。最后 size() 为 2。不要依赖两条记录的遍历先后。

## 什么时候重新分桶

负载因子 load_factor() 等于元素数除以桶数。例如 6 个元素分在 8 个桶中，平均每桶 0.75 个，不保证每桶都很短。先设置 max_load_factor(0.7f)，再 reserve(100)，表示预计放 100 个元素。rehash(100) 请求至少 100 个桶，实际桶数由实现和负载限制共同决定。

重新分桶后重新 find 获取迭代器。已有元素的指针和引用仍有效，直到对应元素被删除。一次查询平均 O(1)，严重冲突时最坏 O(n)。若还要查第一个不小于某个键的记录，用第十三章的 map。

只关心是否访问过可以用 <unordered_set> 中的 unordered_set<P,H>。需要同一个键保存多条独立记录时有 unordered_multimap 和 unordered_multiset。它们允许重复键，不能像唯一键映射一样靠下标选中一条。

## 跟着代码运行

在仓库根目录运行下列命令。程序用 assert 检查预期结果。正常结束时没有输出，试着把一个预期值改错，观察哪一步失败。

```powershell
g++ -std=c++17 stl/examples/14-hash.cpp -o lesson.exe
./lesson.exe
```

[完整源文件](../examples/14-hash.cpp)

```cpp
#include <cassert>
#include <functional>
#include <unordered_map>
struct P
{
    int x, y;
    bool operator==(const P &b) const
    {
        return x == b.x && y == b.y;
    }
};
struct H
{
    std::size_t operator()(const P &p) const
    {
        return std::hash<int>{}(p.x) ^ (std::hash<int>{}(p.y) << 1);
    }
};
int main()
{
    std::unordered_map<P, int, H> m;
    m.max_load_factor(0.7f);
    m.reserve(100);
    ++m[{1, 2}];
    ++m[{2, 1}];
    ++m[{1, 2}];
    assert(m.size() == 2 && m.at({1, 2}) == 2 && m.at({2, 1}) == 1);
}
```

## 自测

哈希函数始终返回 0 会不会把所有坐标合并？

[看解答](../solutions/14-hash.md)
