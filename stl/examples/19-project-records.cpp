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
