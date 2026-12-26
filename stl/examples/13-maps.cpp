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
