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
