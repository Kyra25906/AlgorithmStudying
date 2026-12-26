# 第20章 综合二：BFS 与任务调度

给定有向路线 0→1、0→2、1→3、2→3，另有孤立点 4。从 0 到每个点最少经过几条边？接下来，若每个已到达的站点都可以提交任务，又该按什么顺序处理？先把两个问题分别实现。

## 项目一　用队列做广度优先搜索

邻接表 g[u] 列出从 u 一步可以到达的点。所有边都算一步，编号在 0 到 V−1 之间。距离数组 d 初始全为 −1，表示尚未发现。起点距离为 0，先把它入队。

|刚处理的点|队列从头到尾|距离数组|
|---|---|---|
|尚未处理|0|0 −1 −1 −1 −1|
|0|1 2|0 1 1 −1 −1|
|1|2 3|0 1 1 2 −1|
|2|3|0 1 1 2 −1|
|3|空|0 1 1 2 −1|

处理 2 时又看见 3，但 d[3] 已经是 2，因此跳过。写距离和入队必须放在同一个判断分支中。如果拖到出队时才标记，两个前驱都可能把 3 加进队列。

为什么第一次就能定下最短距离？队尾新加入的点只比当前点多走一步。先进先出保证距离较小的一层先处理完。假如还有更短的路线，它的前驱应当更早出队，从而更早发现这个点。不同边的耗时不同时，最少边数就未必对应最少时间。

每个点最多入队一次，每条可达边检查一次，连同初始化共 O(V+E)。图占 O(V+E)，距离和队列另占 O(V)。空图没有合法起点，示例在访问前检查编号。

## 项目二　把就绪任务按优先级取出

假定任务全部就绪。每项写成 (优先级,编号)，优先级较大先处理，同级编号较小先处理。加入 (2,9)、(3,5)、(3,2)，队首依次应是编号 2、5、9。

比较器返回 true 表示左项应让右项先出队。比较 (3,5) 与 (3,2)，同级时 5 > 2 为真，因此 2 先出。比较 (2,9) 与 (3,5)，2 < 3 为真，因此 5 先出。每次先读 top 再 pop，队列为空立即停止。T 个任务总计 O(T log T)，空间 O(T)。

两段程序的顺序约束不同。搜索要求按距离逐层扩展，调度允许后加入的高优先级任务提前处理。若将两者组合，可以先用 BFS 排除不可达站点，再把可达站点的任务交给优先队列。

## 跟着代码运行

在仓库根目录运行下列命令。前五行是距离，后三行是任务编号。

```powershell
g++ -std=c++17 stl/examples/20-project-bfs-scheduler.cpp -o lesson.exe
./lesson.exe
```

[完整源文件](../examples/20-project-bfs-scheduler.cpp)

```cpp
#include <cassert>
#include <queue>
#include <vector>
struct Task
{
    int priority, id;
};
struct Cmp
{
    bool operator()(const Task &a, const Task &b) const
    {
        return a.priority != b.priority ? a.priority < b.priority : a.id > b.id;
    }
};
#include <iostream>
std::vector<int> bfs(const std::vector<std::vector<int>> &g, std::size_t start)
{
    if (start >= g.size())
        return {};
    std::vector<int> d(g.size(), -1);
    std::queue<int> q;
    d[start] = 0;
    q.push(static_cast<int>(start));
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int v : g[u])
            if (d[v] == -1)
            {
                d[v] = d[u] + 1;
                q.push(v);
            }
    }
    return d;
}
int main()
{
    auto d = bfs({{1, 2}, {3}, {3}, {}, {}}, 0);
    assert(bfs({}, 0).empty());
    for (int x : d)
        std::cout << x << std::endl;
    assert((d == std::vector<int>{0, 1, 1, 2, -1}));
    std::priority_queue<Task, std::vector<Task>, Cmp> tasks;
    tasks.push({2, 9});
    tasks.push({3, 5});
    tasks.push({3, 2});
    while (!tasks.empty())
    {
        std::cout << tasks.top().id << std::endl;
        tasks.pop();
    }
}
```

## 自测

添加一条 3→0 的边，是否会无限循环？任务中再加入 (3,8) 会怎样？

[看解答](../solutions/20-project-bfs-scheduler.md)
