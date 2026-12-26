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
