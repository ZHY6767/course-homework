# 数据结构课程作业

本仓库包含课程的三次 C 语言作业，分别对应线性表、树、图三种数据结构，外加 Git 基础操作。

## 文件清单（根目录）

| 文件 | 对应作业 | 主要数据结构 | 说明 |
| --- | --- | --- | --- |
| `music_player.c` | 作业2 线性表 · 音乐播放器 | 链表、队列、栈 | 链表（歌曲列表）+ 队列（播放队列）+ 栈（播放历史） |
| `comment_system.c` | 作业3 树结构 · 评论系统 | 多叉树 | 发表 / 回复 / 点赞 / 删除 / 树形显示评论 |
| `social_network.c` | 作业4 图结构 · 社交网络 | 邻接表（无向图） | 用户与好友关系、BFS 最短路径、共同好友、推荐、DFS 朋友圈 |
| `.gitignore` | — | — | 忽略编译产物与临时文件 |
| `README.md` | — | — | 仓库说明 |

## 编译与运行

每个 C 源文件均可独立编译，使用 GCC：

```bash
gcc music_player.c   -o music_player.exe   -fexec-charset=GBK
gcc comment_system.c -o comment_system.exe -fexec-charset=GBK
gcc social_network.c -o social_network.exe -fexec-charset=GBK
```

在 Dev-C++ / Code::Blocks 中直接打开对应 `.c` 文件编译运行亦可。

## 作业与数据结构对照

| 作业 | 主题 | 主要数据结构 | 核心算法 |
| --- | --- | --- | --- |
| 作业1 | Git 基础操作 | — | 仓库初始化、提交、克隆、推送 |
| 作业2 | 音乐播放器 | 链表、队列、栈 | 增删查改、入队出队、入栈出栈、洗牌 |
| 作业3 | 评论系统 | 多叉树 | 子树遍历、递归删除 |
| 作业4 | 社交网络 | 邻接表（无向图） | BFS 最短路径、DFS 连通分量、共同好友/推荐 |
