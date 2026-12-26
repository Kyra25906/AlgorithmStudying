# 第16章 移动、emplace 与生命周期

第四章的函数可以把局部变量 passed 和 total 放进 pair 返回。那把局部字符串放进 string_view 再返回，为什么有危险？先看函数结束以后，结果还需要访问哪块存储。

## 返回值到底保存了什么

|返回类型|函数结束后结果持有的内容|
|---|---|
|pair<int,long long>|两个独立数值|
|string|结果对象管理自己的字符|
|string_view|指向字符的起点和长度，字符由其他对象管理|

std::string owner = "hello" 创建一份字符数据。std::string_view view = owner 让 view 观察这段数据。view.substr(0,2) 只调整观察范围，得到 he。若在原位置修改 owner[0]，这个范围也会看到变化。若 owner 销毁或重新分配存储，旧视图就可能悬空。

函数中创建局部 string s 后 return s，返回类型写 string 可以安全传递结果。写 string_view 会让调用者依赖已经销毁的 s。即使用 auto 接收也不会把视图转成字符串。要单独保留数据，趁视图有效时构造 std::string copy(view)。

## 移动发生在哪一步

std::move(owner) 来自 <utility>，它让表达式可以匹配移动构造。真正初始化 std::string moved 时，构造函数才有机会接管资源。此后可以给 owner 重新赋值，不能假设它一定为空。示例在移动后停止使用旧视图。

## 为什么 emplace_back 仍可能触发移动

vector<string> 的 emplace_back(3,'a') 把两个参数交给 string 的构造函数，在末尾形成 aaa。若容量不足，vector 还需申请新空间，把旧元素搬过去，原引用和迭代器全部失效。末尾插入摊还 O(1)，单次扩容可能搬动 O(n) 个元素，另计字符串构造成本。

移动旧元素时若中途抛出异常，已移动的元素可能难以恢复。对可复制且移动可能抛出的类型，实现常选择复制来保留原值。若类型只能移动且移动会抛出，扩容失败时就不能一概保证原内容不变。

## 跟着代码运行

在仓库根目录运行下列命令。程序用 assert 检查预期结果。正常结束时没有输出，试着把一个预期值改错，观察哪一步失败。

```powershell
g++ -std=c++17 stl/examples/16-lifetime.cpp -o lesson.exe
./lesson.exe
```

[完整源文件](../examples/16-lifetime.cpp)

```cpp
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
```

## 自测

函数返回 std::tie(passed,total) 用 auto 推导类型，安全吗？

[看解答](../solutions/16-lifetime.md)
