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
