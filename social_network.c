/*
 * 社交网络系统实现（图的应用 · 邻接表 · 无向图）
 *
 * 功能：
 *   1. 添加用户
 *   2. 添加好友关系
 *   3. 删除好友关系
 *   4. 显示所有用户
 *   5. 查看好友列表
 *   6. 查找最短路径（BFS，几度好友）
 *   7. 查找共同好友
 *   8. 推荐好友（好友的好友）
 *   9. 查找朋友圈（DFS 连通分量）
 *  10. 统计信息
 *   0. 退出程序并释放内存
 *
 * 编译：gcc social_network.c -o social_network
 * 运行：./social_network
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* ----------------------------- 常量定义 ----------------------------- */
#define MAX_USERS    1000   /* 最大用户数量 */
#define MAX_NAME_LEN 64     /* 用户名称最大长度 */

/* ----------------------------- 数据结构定义 ----------------------------- */

/* 用户节点 */
typedef struct User {
    int  id;                  /* 用户ID（唯一标识，从1开始） */
    char name[MAX_NAME_LEN];  /* 用户名称 */
    bool exists;              /* 该位置是否存在有效用户 */
} User;

/* 邻接表节点（链表节点，代表一个好友） */
typedef struct AdjListNode {
    int  userId;              /* 好友的用户ID */
    struct AdjListNode* next; /* 指向下一个好友节点 */
} AdjListNode;

/* 邻接表（每个用户的好友列表） */
typedef struct AdjList {
    AdjListNode* head;        /* 链表头指针，空链表为 NULL */
} AdjList;

/* 图结构 */
typedef struct Graph {
    User     users[MAX_USERS];    /* 用户数组，数组索引即用户ID */
    AdjList  adjLists[MAX_USERS];  /* 邻接表数组 */
    int      userCount;           /* 当前用户数量 */
    int      nextId;              /* 下一个可用的用户ID */
} Graph;

/* ----------------------------- 图的基本操作 ----------------------------- */

/* 初始化图，返回图指针；内存不足时返回 NULL */
Graph* initGraph(void) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (graph == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }

    graph->userCount = 0;
    graph->nextId    = 1;

    for (int i = 0; i < MAX_USERS; i++) {
        graph->users[i].exists   = false;
        graph->adjLists[i].head  = NULL;
    }
    return graph;
}

/* 创建一个邻接表节点；内存不足时返回 NULL */
AdjListNode* createAdjListNode(int userId) {
    AdjListNode* node = (AdjListNode*)malloc(sizeof(AdjListNode));
    if (node == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }
    node->userId = userId;
    node->next   = NULL;
    return node;
}

/* 校验给定ID在合法范围内且对应用户存在；合法返回 true */
static bool isValidUser(const Graph* graph, int userId) {
    return userId >= 0 && userId < MAX_USERS && graph->users[userId].exists;
}

/* 添加用户，返回新用户ID；失败返回 -1 */
int addUser(Graph* graph, const char* name) {
    if (graph->userCount >= MAX_USERS) {
        printf("用户数量已达上限！\n");
        return -1;
    }

    int id = graph->nextId++;
    graph->users[id].id = id;
    strncpy(graph->users[id].name, name, MAX_NAME_LEN - 1);
    graph->users[id].name[MAX_NAME_LEN - 1] = '\0';
    graph->users[id].exists = true;
    graph->userCount++;

    printf("用户 \"%s\" 添加成功！用户ID: %d\n", name, id);
    return id;
}

/* 在指定用户的邻接表中判断是否已包含 userId（遍历链表） */
static bool hasFriend(const Graph* graph, int ownerId, int friendId) {
    AdjListNode* current = graph->adjLists[ownerId].head;
    while (current != NULL) {
        if (current->userId == friendId) {
            return true;
        }
        current = current->next;
    }
    return false;
}

/*
 * 添加好友关系（无向图，双向添加）。
 * 成功返回 1，失败返回 0。
 */
int addFriend(Graph* graph, int userId1, int userId2) {
    if (!isValidUser(graph, userId1) || !isValidUser(graph, userId2)) {
        printf("一个或两个用户不存在！\n");
        return 0;
    }
    if (userId1 == userId2) {
        printf("不能添加自己为好友！\n");
        return 0;
    }
    if (hasFriend(graph, userId1, userId2)) {
        printf("用户 %d 和用户 %d 已经是好友！\n", userId1, userId2);
        return 0;
    }

    /* userId1 的邻接表中加入 userId2（头插法） */
    AdjListNode* node1 = createAdjListNode(userId2);
    if (node1 == NULL) {
        return 0;
    }
    node1->next = graph->adjLists[userId1].head;
    graph->adjLists[userId1].head = node1;

    /* userId2 的邻接表中加入 userId1（无向图，双向） */
    AdjListNode* node2 = createAdjListNode(userId1);
    if (node2 == NULL) {
        /* 第二个节点创建失败，回滚第一个节点，避免内存泄漏 */
        graph->adjLists[userId1].head = node1->next;
        free(node1);
        return 0;
    }
    node2->next = graph->adjLists[userId2].head;
    graph->adjLists[userId2].head = node2;

    printf("用户 %d 和用户 %d 现在已是好友！\n", userId1, userId2);
    return 1;
}

/*
 * 从 ownerId 的邻接表中删除 friendId 对应的节点。
 * 成功删除返回 1，未找到返回 0。
 */
static int removeAdjNode(Graph* graph, int ownerId, int friendId) {
    AdjListNode* prev    = NULL;
    AdjListNode* current = graph->adjLists[ownerId].head;

    while (current != NULL && current->userId != friendId) {
        prev    = current;
        current = current->next;
    }
    if (current == NULL) {
        return 0;
    }

    if (prev == NULL) {
        /* 删除头节点 */
        graph->adjLists[ownerId].head = current->next;
    } else {
        /* 删除中间或尾节点 */
        prev->next = current->next;
    }
    free(current);
    return 1;
}

/* 删除好友关系（无向图，双向删除）。成功返回 1，失败返回 0 */
int removeFriend(Graph* graph, int userId1, int userId2) {
    if (!isValidUser(graph, userId1) || !isValidUser(graph, userId2)) {
        printf("用户不存在！\n");
        return 0;
    }
    if (userId1 == userId2) {
        printf("不能对自己执行该操作！\n");
        return 0;
    }

    int ok1 = removeAdjNode(graph, userId1, userId2);
    int ok2 = removeAdjNode(graph, userId2, userId1);

    if (ok1 || ok2) {
        printf("好友关系删除成功！\n");
        return 1;
    }
    printf("用户 %d 和用户 %d 不是好友！\n", userId1, userId2);
    return 0;
}

/* 取出指定用户的所有好友ID，存入 friends 数组，count 为好友数量 */
void getFriends(const Graph* graph, int userId, int* friends, int* count) {
    *count = 0;
    AdjListNode* current = graph->adjLists[userId].head;
    while (current != NULL) {
        friends[(*count)++] = current->userId;
        current = current->next;
    }
}

/* ----------------------------- 图算法 ----------------------------- */

/*
 * BFS 查找从 fromUserId 到 toUserId 的最短路径。
 * path 为输出路径数组，pathLength 为路径长度；
 * 返回最短距离（边数），不可达返回 -1，用户不存在返回 -2。
 */
int findShortestPath(const Graph* graph, int fromUserId, int toUserId,
                     int* path, int* pathLength) {
    if (!isValidUser(graph, fromUserId) || !isValidUser(graph, toUserId)) {
        return -2;
    }
    if (fromUserId == toUserId) {
        path[0] = fromUserId;
        *pathLength = 1;
        return 0;
    }

    int  queue[MAX_USERS];
    int  front = 0, rear = 0;
    bool visited[MAX_USERS] = {false};
    int  parent[MAX_USERS];
    int  distance[MAX_USERS];

    for (int i = 0; i < MAX_USERS; i++) {
        parent[i]   = -1;
        distance[i] = -1;
    }

    queue[rear++]        = fromUserId;
    visited[fromUserId]  = true;
    distance[fromUserId] = 0;

    while (front < rear) {
        int current = queue[front++];

        if (current == toUserId) {
            /* 从目标节点沿 parent 回溯路径 */
            *pathLength = 0;
            int node = toUserId;
            while (node != -1) {
                path[(*pathLength)++] = node;
                node = parent[node];
            }
            /* 回溯得到的路径是倒序，反转回起点 -> 终点 */
            for (int i = 0; i < *pathLength / 2; i++) {
                int temp = path[i];
                path[i]  = path[*pathLength - 1 - i];
                path[*pathLength - 1 - i] = temp;
            }
            return distance[toUserId];
        }

        AdjListNode* adjNode = graph->adjLists[current].head;
        while (adjNode != NULL) {
            int neighbor = adjNode->userId;
            if (!visited[neighbor]) {
                visited[neighbor]  = true;
                parent[neighbor]   = current;
                distance[neighbor] = distance[current] + 1;
                queue[rear++]      = neighbor;
            }
            adjNode = adjNode->next;
        }
    }

    return -1;  /* 不可达 */
}

/* 查找两个用户的共同好友，commonFriends 为结果数组，count 为共同好友数量 */
void findCommonFriends(const Graph* graph, int userId1, int userId2,
                       int* commonFriends, int* count) {
    *count = 0;
    int friends1[MAX_USERS], count1;
    int friends2[MAX_USERS], count2;

    getFriends(graph, userId1, friends1, &count1);
    getFriends(graph, userId2, friends2, &count2);

    for (int i = 0; i < count1; i++) {
        for (int j = 0; j < count2; j++) {
            if (friends1[i] == friends2[j]) {
                commonFriends[(*count)++] = friends1[i];
                break;
            }
        }
    }
}

/* 推荐好友（好友的好友），排除自己和现有好友；recommendations 为结果数组 */
void recommendFriends(const Graph* graph, int userId,
                      int* recommendations, int* count) {
    *count = 0;
    bool isFriend[MAX_USERS]  = {false};
    bool visited[MAX_USERS]   = {false};

    int friends[MAX_USERS], friendCount;
    getFriends(graph, userId, friends, &friendCount);

    for (int i = 0; i < friendCount; i++) {
        isFriend[friends[i]] = true;
    }
    isFriend[userId] = true;  /* 排除自己 */

    for (int i = 0; i < friendCount; i++) {
        int friendId = friends[i];
        AdjListNode* adjNode = graph->adjLists[friendId].head;
        while (adjNode != NULL) {
            int friendOfFriend = adjNode->userId;
            if (!isFriend[friendOfFriend] && !visited[friendOfFriend]) {
                recommendations[(*count)++] = friendOfFriend;
                visited[friendOfFriend] = true;  /* 避免重复推荐 */
            }
            adjNode = adjNode->next;
        }
    }
}

/* DFS 查找 userId 所在的连通分量（朋友圈），component 为结果数组，count 为成员数 */
void findConnectedComponent(const Graph* graph, int userId,
                           bool* visited, int* component, int* count) {
    visited[userId] = true;
    component[(*count)++] = userId;

    AdjListNode* current = graph->adjLists[userId].head;
    while (current != NULL) {
        if (!visited[current->userId]) {
            findConnectedComponent(graph, current->userId, visited, component, count);
        }
        current = current->next;
    }
}

/* ----------------------------- 显示功能 ----------------------------- */

/* 显示所有用户 */
void displayAllUsers(const Graph* graph) {
    if (graph->userCount == 0) {
        printf("暂无用户！\n");
        return;
    }

    printf("\n========== 用户列表 ==========\n");
    printf("%-6s %-30s %-10s\n", "ID", "用户名", "好友数");
    printf("------------------------------------------------------------\n");

    for (int i = 1; i < MAX_USERS; i++) {
        if (graph->users[i].exists) {
            int friends[MAX_USERS], count;
            getFriends(graph, i, friends, &count);
            printf("%-6d %-30s %-10d\n", i, graph->users[i].name, count);
        }
    }
    printf("================================\n\n");
}

/* 显示指定用户的好友列表 */
void displayFriends(const Graph* graph, int userId) {
    if (!isValidUser(graph, userId)) {
        printf("用户不存在！\n");
        return;
    }

    int friends[MAX_USERS], count;
    getFriends(graph, userId, friends, &count);

    printf("\n用户 %d (%s) 的好友列表：\n", userId, graph->users[userId].name);
    if (count == 0) {
        printf("  暂无好友\n");
    } else {
        for (int i = 0; i < count; i++) {
            printf("  - 用户 %d: %s\n", friends[i], graph->users[friends[i]].name);
        }
    }
    printf("\n");
}

/* 显示最短路径 */
void displayPath(const Graph* graph, const int* path, int pathLength, int degree) {
    if (degree == -2) {
        printf("用户不存在！\n");
        return;
    }
    if (degree == -1) {
        printf("用户之间不可达！\n");
        return;
    }

    printf("\n最短路径（%d 度好友）：\n", degree);
    for (int i = 0; i < pathLength; i++) {
        printf("  用户 %d: %s", path[i], graph->users[path[i]].name);
        if (i < pathLength - 1) {
            printf(" → ");
        }
    }
    printf("\n\n");
}

/* 统计信息 */
void displayStatistics(const Graph* graph) {
    int totalFriends      = 0;
    int maxFriends        = 0;
    int minFriends        = MAX_USERS;
    int userWithMaxFriend = -1;
    int userWithMinFriend = -1;

    for (int i = 1; i < MAX_USERS; i++) {
        if (graph->users[i].exists) {
            int friends[MAX_USERS], count;
            getFriends(graph, i, friends, &count);
            totalFriends += count;

            if (count > maxFriends) {
                maxFriends        = count;
                userWithMaxFriend = i;
            }
            if (count < minFriends) {
                minFriends        = count;
                userWithMinFriend = i;
            }
        }
    }

    printf("\n========== 统计信息 ==========\n");
    printf("用户总数：%d\n", graph->userCount);
    printf("好友关系总数：%d\n", totalFriends / 2);  /* 无向图，每条边被统计两次 */

    if (graph->userCount > 0) {
        printf("平均好友数：%.2f\n", (float)totalFriends / graph->userCount);
        printf("最多好友数：%d（用户 %d: %s）\n",
               maxFriends, userWithMaxFriend, graph->users[userWithMaxFriend].name);
        printf("最少好友数：%d（用户 %d: %s）\n",
               minFriends, userWithMinFriend, graph->users[userWithMinFriend].name);
    }
    printf("==============================\n\n");
}

/* ----------------------------- 菜单与辅助功能 ----------------------------- */

/* 显示主菜单 */
void showMainMenu(void) {
    printf("\n========== 社交网络系统 ==========\n");
    printf("1. 添加用户\n");
    printf("2. 添加好友关系\n");
    printf("3. 删除好友关系\n");
    printf("4. 显示所有用户\n");
    printf("5. 查看好友列表\n");
    printf("6. 查找最短路径（几度好友）\n");
    printf("7. 查找共同好友\n");
    printf("8. 推荐好友\n");
    printf("9. 查找朋友圈\n");
    printf("10. 统计信息\n");
    printf("0. 退出程序\n");
    printf("==================================\n");
    printf("请选择操作：");
}

/* 读取用户名称（fgets 安全读取，去除换行符） */
void inputUserInfo(char* name) {
    printf("请输入用户名称：");
    fgets(name, MAX_NAME_LEN, stdin);
    name[strcspn(name, "\n")] = '\0';
}

/* 释放图占用的全部动态内存 */
void freeGraph(Graph* graph) {
    if (graph == NULL) {
        return;
    }
    for (int i = 0; i < MAX_USERS; i++) {
        AdjListNode* current = graph->adjLists[i].head;
        while (current != NULL) {
            AdjListNode* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(graph);
}

/* ----------------------------- 主程序 ----------------------------- */
int main(void) {
    Graph* graph = initGraph();
    if (graph == NULL) {
        return 1;
    }

    int choice;
    int userId1, userId2, userId;
    char name[MAX_NAME_LEN];
    int path[MAX_USERS], pathLength;
    int commonFriends[MAX_USERS], commonCount;
    int recommendations[MAX_USERS], recCount;

    printf("欢迎使用社交网络好友关系系统！\n");

    /* 预置测试数据 */
    addUser(graph, "张三");
    addUser(graph, "李四");
    addUser(graph, "王五");
    addUser(graph, "赵六");
    addFriend(graph, 1, 2);
    addFriend(graph, 1, 3);
    addFriend(graph, 2, 4);
    addFriend(graph, 3, 4);

    while (1) {
        showMainMenu();
        if (scanf("%d", &choice) != 1) {
            /* 输入无法解析为整数，清空输入缓冲后重新输入 */
            printf("输入无效，请重新选择！\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* 丢弃非法字符 */
            }
            continue;
        }
        getchar();  /* 清除输入缓冲区中的换行符 */

        switch (choice) {
            case 1:  /* 添加用户 */
                inputUserInfo(name);
                addUser(graph, name);
                break;

            case 2:  /* 添加好友关系 */
                printf("请输入用户1 ID：");
                scanf("%d", &userId1);
                getchar();
                printf("请输入用户2 ID：");
                scanf("%d", &userId2);
                getchar();
                addFriend(graph, userId1, userId2);
                break;

            case 3:  /* 删除好友关系 */
                printf("请输入用户1 ID：");
                scanf("%d", &userId1);
                getchar();
                printf("请输入用户2 ID：");
                scanf("%d", &userId2);
                getchar();
                removeFriend(graph, userId1, userId2);
                break;

            case 4:  /* 显示所有用户 */
                displayAllUsers(graph);
                break;

            case 5:  /* 查看好友列表 */
                printf("请输入用户ID：");
                scanf("%d", &userId);
                getchar();
                displayFriends(graph, userId);
                break;

            case 6:  /* 查找最短路径 */
                printf("请输入起始用户ID：");
                scanf("%d", &userId1);
                getchar();
                printf("请输入目标用户ID：");
                scanf("%d", &userId2);
                getchar();
                int degree = findShortestPath(graph, userId1, userId2, path, &pathLength);
                displayPath(graph, path, pathLength, degree);
                break;

            case 7:  /* 查找共同好友 */
                printf("请输入用户1 ID：");
                scanf("%d", &userId1);
                getchar();
                printf("请输入用户2 ID：");
                scanf("%d", &userId2);
                getchar();
                if (!isValidUser(graph, userId1) || !isValidUser(graph, userId2)) {
                    printf("用户不存在！\n");
                    break;
                }
                findCommonFriends(graph, userId1, userId2, commonFriends, &commonCount);
                if (commonCount == 0) {
                    printf("\n用户 %d 和用户 %d 没有共同好友。\n\n", userId1, userId2);
                } else {
                    printf("\n用户 %d 和用户 %d 的共同好友：\n", userId1, userId2);
                    for (int i = 0; i < commonCount; i++) {
                        printf("  - 用户 %d: %s\n",
                               commonFriends[i], graph->users[commonFriends[i]].name);
                    }
                    printf("\n");
                }
                break;

            case 8:  /* 推荐好友 */
                printf("请输入用户ID：");
                scanf("%d", &userId);
                getchar();
                if (!isValidUser(graph, userId)) {
                    printf("用户不存在！\n");
                    break;
                }
                recommendFriends(graph, userId, recommendations, &recCount);
                if (recCount == 0) {
                    printf("\n暂无推荐好友。\n\n");
                } else {
                    printf("\n推荐好友（好友的好友）：\n");
                    for (int i = 0; i < recCount; i++) {
                        printf("  - 用户 %d: %s\n",
                               recommendations[i], graph->users[recommendations[i]].name);
                    }
                    printf("\n");
                }
                break;

            case 9:  /* 查找朋友圈 */
                printf("请输入用户ID：");
                scanf("%d", &userId);
                getchar();
                if (!isValidUser(graph, userId)) {
                    printf("用户不存在！\n");
                    break;
                }
                {
                    bool visited[MAX_USERS] = {false};
                    int  component[MAX_USERS], count = 0;
                    findConnectedComponent(graph, userId, visited, component, &count);

                    printf("\n用户 %d 的朋友圈（连通分量）：\n", userId);
                    for (int i = 0; i < count; i++) {
                        printf("  - 用户 %d: %s\n", component[i], graph->users[component[i]].name);
                    }
                    printf("朋友圈共有 %d 个用户\n\n", count);
                }
                break;

            case 10:  /* 统计信息 */
                displayStatistics(graph);
                break;

            case 0:  /* 退出程序 */
                printf("感谢使用，再见！\n");
                freeGraph(graph);
                return 0;

            default:
                printf("无效的选择，请重新输入！\n");
        }
    }
}
