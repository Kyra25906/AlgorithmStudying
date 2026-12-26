# 第19章 综合一：单词排行与动态成绩

本章把两个常见的需求放在一起。一个要求累计同一键的多次输入，另一个要求保留最后一次输入。先决定重复时怎么处理，再选操作。

## 项目一　单词排行榜

输入已经分好的单词，大小写敏感。按次数从高到低输出，次数相同按单词升序。用 cat dog cat ant 手算一次。

|读入|freq 按键排列|
|---|---|
|cat|cat 1|
|dog|cat 1，dog 1|
|cat|cat 2，dog 1|
|ant|ant 1，cat 2，dog 1|

map 已按单词排序，想让 cat 排在第一位就要按次数重新排列。把每条记录复制到 vector<pair<string,int>>，first 是词，second 是次数。比较器先检查次数是否相同，不同时较大者在前，相同时较小的词在前。因此最终输出 cat 2、ant 1、dog 1。

循环读完前 i 个词时，表中每个计数恰好等于它在前 i 项中的出现次数。下一步只给当前词加一，其他词不变。由此可以解释为什么重复输入不丢失。空输入得到空榜，打印循环自然跳过。

设有 n 个词、u 个不同词，忽略词长时，计数 O(n log(u+1))，排序 O(u log u)，额外存储 O(u)。长字符串比较和复制还要计入字符成本。

## 项目二　动态成绩表

约定 SET id score 写入当前分数，GET id 查询。没有记录时输出 NA，真实 0 分输出 0。示例用固定操作序列调用两个接口，便于单独观察结果。

|操作|学号 7 的状态|输出|
|---|---|---|
|GET 7|未登记|NA|
|SET 7 0|已登记|无|
|GET 7|已登记|0|
|SET 7 90|更新原记录|无|
|GET 7|已登记|90|

写入使用 insert_or_assign。查询函数接收 const 引用，find 找不到就输出 NA，找到才读 second。对 s 名学生一次操作 O(log(s+1))，空间 O(s)。把次数统计的 ++ 原样搬到这里，就会错误地累加历次成绩。

## 跟着代码运行

在仓库根目录运行下列命令。前三行是榜单，后三行是查询结果。

```powershell
g++ -std=c++17 stl/examples/19-project-records.cpp -o lesson.exe
./lesson.exe
```

[完整源文件](../examples/19-project-records.cpp)

```cpp
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <string>
#include <vector>
void query(const std::map<int, int> &scores, int id)
{
    auto it = scores.find(id);
    if (it == scores.end())
        std::cout << "NA" << std::endl;
    else
        std::cout << it->second << std::endl;
}
int main()
{
    std::map<std::string, int> freq;
    for (auto s : {"cat", "dog", "cat", "ant"})
        ++freq[s];
    std::vector<std::pair<std::string, int>> rank(freq.begin(), freq.end());
    std::sort(rank.begin(), rank.end(), [](const auto &a, const auto &b) {
        return a.second != b.second ? a.second > b.second : a.first < b.first;
    });
    assert(rank[0].first == "cat" && rank[0].second == 2);
    std::map<int, int> scores;
    for (const auto &[word, count] : rank)
        std::cout << word << " " << count << std::endl;
    query(scores, 7);
    scores.insert_or_assign(7, 0);
    query(scores, 7);
    scores.insert_or_assign(7, 90);
    query(scores, 7);
    assert(scores.at(7) == 90 && scores.size() == 1);
}
```

## 自测

再读入 dog 后，榜单怎样变化？

[看解答](../solutions/19-project-records.md)
