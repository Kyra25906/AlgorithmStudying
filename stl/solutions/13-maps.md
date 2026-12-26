# 第13章 map 与 multimap 自测解答

第一次登记 0 分后执行 try_emplace(id,90)，学生的分数是多少？

0。返回的 pair 中 second 为 false，first 指向原记录。想更正成绩应使用 insert_or_assign。

[回到讲义](../lessons/13-maps.md)
