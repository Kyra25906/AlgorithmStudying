# 第16章 移动、emplace 与生命周期 自测解答

函数返回 std::tie(passed,total) 用 auto 推导类型，安全吗？

两个变量均为普通局部变量时不安全。tie 生成引用元组，离开函数就悬空。用 make_tuple(passed,total) 或值成员的 pair 即可。

[回到讲义](../lessons/16-lifetime.md)
