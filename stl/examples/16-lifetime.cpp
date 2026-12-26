#include <cassert>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
int main()
{
    std::vector<std::string> v;
    v.emplace_back(3, 'a');
    assert(v[0] == "aaa");
    std::string owner = "hello";
    std::string_view view = owner;
    assert(view.substr(0, 2) == "he");
    owner[0] = 'H';
    assert(view == "Hello");
    std::string moved = std::move(owner);
    assert(moved == "Hello");
}
