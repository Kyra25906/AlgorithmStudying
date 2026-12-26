# 第十二章 set 与 multiset：动态有序集合

## 从静态排序走向动态查询

上一阶段可以先 sort，再二分查找。但若不断加入和删除数据，vector 中间修改需要移动后缀。有序关联容器把排序关系作为持续维护的约束：set 保存不重复的键，multiset 允许等价键重复。头文件均为 `<set>`。

标准保证相关查找、插入具有对数复杂度，常见实现是平衡搜索树；学习接口不需要依赖某一种树实现。容器没有下标访问，也没有第 K 小的直接接口。迭代器是双向迭代器，遍历按比较器顺序进行。

## 重复的定义来自比较器

默认 less<int> 下，set 插入 3、1、3 后遍历为 1、3，size 为 2。不是简单地额外调用 == 判断重复，而是 `!cmp(a,b) && !cmp(b,a)` 定义等价。

若记录比较器只比较成绩，则同成绩、不同姓名的记录在 set 中视为等价，只保留先插入的记录。想保留每个人，可以将姓名或唯一 id 纳入比较器，或者根据需求选择 multiset。比较器必须满足严格弱序，不能写 <=，也不能随着外部状态改变已有键的顺序。

## 插入、查询与返回值

| 操作 | set 返回值 | 复杂度与条件 |
|---|---|---|
| insert(x) | pair<iterator,bool> | O(log n)，bool 表示是否新插入 |
| find(x) | 指向等价键或 end | O(log n) |
| lower_bound(x) | 第一个不在 x 前面的键 | O(log n) |
| upper_bound(x) | 第一个严格在 x 后面的键 | O(log n) |
| equal_range(x) | 两个边界组成的 pair | O(log n) |
| erase(it) | 后继迭代器 | 摊还 O(1)，it 必须可解引用 |
| erase(x) | 删除数量 | O(log n + 删除数量) |

multiset.insert 返回迭代器，没有表示去重成功与否的 bool；count(x) 复杂度 O(log n + 匹配数量)，set 的 count 只有 0 或 1。

用成员 `s.lower_bound(x)`，不要用通用 `std::lower_bound(s.begin(),s.end(),x)` 代替：后者虽然比较次数是对数级，但沿双向迭代器步进可能需要 O(n)。对 multiset 的边界做 distance 统计数量也需线性走过匹配区间。

## 删除一个与删除全部

multiset 内容为 [2,2,2,5]，`erase(2)` 会删除全部三个 2，返回 3。只想删除一个，应先 find，确认不等于 end，再 `erase(it)`。不能直接 erase(end)。

遍历删除时采用 `it = s.erase(it)`，保留分支才 ++it。插入不使已有迭代器和引用失效；删除仅使被删元素的迭代器和引用失效。clear 则销毁全部元素。

set 的键不能通过迭代器修改，否则会破坏排序结构。C++17 的节点提取可支持先移出再改键，本课程在后续章节专门介绍。

## 边界问题：前驱与后继

默认升序下，lower_bound(x) 是第一个 >=x 的元素。若需要严格小于 x 的前驱，先取该边界；只有它不等于 begin 时才能 --。容器为空时 begin==end，仍会被这个条件挡住。找严格大于 x 的后继使用 upper_bound，并检查 end。

对 [1,3,3,7] 查询 3：lower 指向第一个 3，upper 指向 7，严格前驱是 1。查询 0 时没有前驱；查询 9 时没有后继。若使用降序比较器，“前后”依比较器定义，不能沿用数值大小的解释。

## 综合任务与验收

维护动态整数集合，支持加入、删除一个、询问某个值出现次数。没有重复时选 set；需要记录每次加入的数量时选 multiset。本课代码用 vector 作为独立参照，对一系列重复插入、单次删除、边界和计数进行核验。

## 现场操作　取走不超过预算的最贵票

票价为 3、5、5、9，预算为 5。找第一个严格大于预算的价格，得到 9，向前一步就是最后一张能买的票。若使用 lower_bound 再后退，会跳过所有等于预算的票。

```cpp
std::multiset<int> tickets{3,5,5,9};
int budget = 5;
auto it = tickets.upper_bound(budget);
if (it != tickets.begin()) {
    --it;
    int paid = *it;
    tickets.erase(it);
    std::cout << paid;
}
```

卖出后还有 3、5、9。先复制价格再删除，避免读取失效的迭代器。预算为 2 时边界等于 begin()，没有可买的票。预算为 10 时边界是 end()，非空集合可以从这里后退到 9。空集合的 begin() 与 end() 相同，也会安全跳过。一次售票由 O(log n) 的定位和摊还常数时间的按位置删除组成。

### 动手推演 · 三位顾客连续买票

沿用前面的票价。每位顾客最多买一张，预算依次为 5、5、4。观察同价的两张票何时用完。

```cpp
#include <iostream>
#include <set>

int main() {
    std::multiset<int> tickets{3, 5, 5, 9};
    for (int money : {5, 5, 4}) {
        auto it = tickets.upper_bound(money);
        if (it == tickets.begin()) {
            std::cout << "none\n";
            continue;
        }
        --it;
        std::cout << *it << ' ';
        tickets.erase(it);
        std::cout << tickets.size() << '\n';
    }
}
```

先用纸笔预测，再对照程序输出。

```text
5 3
5 2
3 1
```

每行先打印成交价，再打印剩余张数。第一次只删除一张 5 元票，第二个人还能买到同价票。第三次只剩 3 和 9，预算 4 的上界指向 9，退一步得到 3。若把 erase(it) 换成 erase(*it)，第一轮两张 5 元票都会被删掉，第二个人只能买到 3 元票，第三个人将看到 none。

## 分层练习

1. multiset{1,1,2} 执行 erase(1) 返回多少，剩下什么？
2. 为什么 set 中不能写 *begin()=100？
3. 写出严格前驱查询，覆盖空容器和查询值小于最小值。
4. 比较器只比较年龄时，同龄不同姓名的人插入 set 会发生什么？
5. 独立实现“删除所有小于 L 的元素”，说明迭代器如何更新。

[完整代码](../examples/12-ordered-sets.cpp) · [练习解答](../solutions/12-ordered-sets.md)
