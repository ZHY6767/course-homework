/*
 * 音乐播放器（线性表应用）
 * 数据结构：链表（歌曲列表）+ 队列（播放队列）+ 栈（播放历史）
 * 编译：gcc music_player.c -o music_player.exe -fexec-charset=GBK
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN   100   /* 歌曲名称最大长度 */
#define MAX_ARTIST_LEN 100   /* 歌手名称最大长度 */
#define MAX_ALBUM_LEN  100   /* 专辑名称最大长度 */

/* ----------------------------- 数据结构定义 ----------------------------- */

/* 歌曲信息结构体 */
typedef struct {
    char name[MAX_NAME_LEN];    /* 歌曲名称 */
    char artist[MAX_ARTIST_LEN];/* 歌手 */
    char album[MAX_ALBUM_LEN];  /* 专辑 */
} Song;

/* 链表节点（歌曲列表） */
typedef struct ListNode {
    Song song;
    struct ListNode* next;
} ListNode;

/* 队列节点（播放队列） */
typedef struct QueueNode {
    Song song;
    struct QueueNode* next;
} QueueNode;

/* 队列结构 */
typedef struct Queue {
    QueueNode* front;   /* 队头指针 */
    QueueNode* rear;    /* 队尾指针 */
    int size;           /* 队列大小 */
} Queue;

/* 栈节点（播放历史） */
typedef struct StackNode {
    Song song;
    struct StackNode* next;
} StackNode;

/* 栈结构 */
typedef struct Stack {
    StackNode* top;     /* 栈顶指针 */
    int size;           /* 栈大小 */
} Stack;

/* ----------------------------- 链表操作（歌曲列表） ----------------------------- */

/* 创建链表节点 */
ListNode* createListNode(Song song) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    if (node == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    node->song = song;
    node->next = NULL;
    return node;
}

/* 在链表末尾添加歌曲（二级指针用于可能更新头节点） */
void addSongToList(ListNode** head, Song song) {
    ListNode* newNode = createListNode(song);
    if (newNode == NULL) return;

    if (*head == NULL) {
        *head = newNode;
    } else {
        ListNode* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

/* 根据名称查找歌曲，找到返回节点指针，否则返回 NULL */
ListNode* findSongInList(ListNode* head, const char* name) {
    ListNode* current = head;
    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/* 根据名称删除歌曲。返回 1 成功，0 失败 */
int deleteSongFromList(ListNode** head, const char* name) {
    if (*head == NULL) {
        printf("Song List is Empty！\n");
        return 0;
    }

    ListNode* current = *head;
    ListNode* prev = NULL;

    /* 删除头节点的情况 */
    if (strcmp(current->song.name, name) == 0) {
        *head = current->next;
        free(current);
        printf("Song \"%s\" Delete Sucess！\n", name);
        return 1;
    }

    while (current != NULL && strcmp(current->song.name, name) != 0) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    prev->next = current->next;
    free(current);
    printf("歌曲 \"%s\" 删除成功！\n", name);
    return 1;
}

/* 显示所有歌曲 */
void displayAllSongs(ListNode* head) {
    if (head == NULL) {
        printf("歌曲列表为空！\n");
        return;
    }

    printf("\n========== 歌曲列表 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    int index = 1;
    ListNode* current = head;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++, current->song.name, current->song.artist, current->song.album);
        current = current->next;
    }
    printf("================================\n\n");
}

/* 修改歌曲信息（直接回车保持原值）。返回 1 成功，0 失败 */
int modifySongInList(ListNode* head, const char* name) {
    ListNode* node = findSongInList(head, name);
    if (node == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    printf("当前歌曲信息：\n");
    printf("  名称：%s\n", node->song.name);
    printf("  歌手：%s\n", node->song.artist);
    printf("  专辑：%s\n", node->song.album);
    printf("\n请输入新的信息（直接回车保持原值）：\n");

    char input[MAX_NAME_LEN];

    printf("新名称：");
    fgets(input, MAX_NAME_LEN, stdin);
    input[strcspn(input, "\n")] = '\0';
    if (strlen(input) > 0) {
        strncpy(node->song.name, input, MAX_NAME_LEN - 1);
        node->song.name[MAX_NAME_LEN - 1] = '\0';
    }

    printf("新歌手：");
    fgets(input, MAX_ARTIST_LEN, stdin);
    input[strcspn(input, "\n")] = '\0';
    if (strlen(input) > 0) {
        strncpy(node->song.artist, input, MAX_ARTIST_LEN - 1);
        node->song.artist[MAX_ARTIST_LEN - 1] = '\0';
    }

    printf("新专辑：");
    fgets(input, MAX_ALBUM_LEN, stdin);
    input[strcspn(input, "\n")] = '\0';
    if (strlen(input) > 0) {
        strncpy(node->song.album, input, MAX_ALBUM_LEN - 1);
        node->song.album[MAX_ALBUM_LEN - 1] = '\0';
    }

    printf("修改成功！\n");
    return 1;
}

/* 按名称冒泡排序（只交换数据，不交换节点） */
void sortSongsByName(ListNode** head) {
    if (*head == NULL || (*head)->next == NULL) {
        return;
    }

    int swapped;
    ListNode* ptr1;
    ListNode* lptr = NULL;

    do {
        swapped = 0;
        ptr1 = *head;
        while (ptr1->next != lptr) {
            if (strcmp(ptr1->song.name, ptr1->next->song.name) > 0) {
                Song temp = ptr1->song;
                ptr1->song = ptr1->next->song;
                ptr1->next->song = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("歌曲列表已按名称排序！\n");
}

/* 获取链表长度 */
int getListLength(ListNode* head) {
    int count = 0;
    ListNode* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

/* ----------------------------- 队列操作（播放队列） ----------------------------- */

/* 初始化队列 */
void initQueue(Queue* queue) {
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

/* 入队（添加歌曲到播放队列） */
void enqueue(Queue* queue, Song song) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        queue->front = queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    queue->size++;
    printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
}

/* 出队（播放下一首）。返回 1 成功，0 队列为空 */
int dequeue(Queue* queue, Song* song) {
    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return 0;
    }

    QueueNode* temp = queue->front;
    *song = temp->song;
    queue->front = queue->front->next;

    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp);
    queue->size--;
    return 1;
}

/* 显示播放队列 */
void displayQueue(const Queue* queue) {
    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return;
    }

    printf("\n========== 播放队列 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    int index = 1;
    QueueNode* current = queue->front;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++, current->song.name, current->song.artist, current->song.album);
        current = current->next;
    }
    printf("================================\n");
    printf("队列中共有 %d 首歌曲\n\n", queue->size);
}

/* 清空队列 */
void clearQueue(Queue* queue) {
    while (queue->front != NULL) {
        QueueNode* temp = queue->front;
        queue->front = queue->front->next;
        free(temp);
    }
    queue->rear = NULL;
    queue->size = 0;
}

/* Fisher-Yates 洗牌，随机打乱播放队列 */
void shuffleQueue(Queue* queue) {
    if (queue->front == NULL || queue->size <= 1) {
        printf("播放队列为空或只有一首歌曲，无需打乱！\n");
        return;
    }

    int size = queue->size;
    Song* songs = (Song*)malloc(size * sizeof(Song));
    if (songs == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    QueueNode* current = queue->front;
    for (int i = 0; i < size; i++) {
        songs[i] = current->song;
        current = current->next;
    }

    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Song temp = songs[i];
        songs[i] = songs[j];
        songs[j] = temp;
    }

    clearQueue(queue);

    for (int i = 0; i < size; i++) {
        QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
        if (newNode == NULL) {
            printf("内存分配失败！\n");
            free(songs);
            return;
        }
        newNode->song = songs[i];
        newNode->next = NULL;

        if (queue->rear == NULL) {
            queue->front = queue->rear = newNode;
        } else {
            queue->rear->next = newNode;
            queue->rear = newNode;
        }
        queue->size++;
    }

    free(songs);
    printf("播放队列已随机打乱！\n");
}

/* ----------------------------- 栈操作（播放历史） ----------------------------- */

/* 初始化栈 */
void initStack(Stack* stack) {
    stack->top = NULL;
    stack->size = 0;
}

/* 入栈（记录播放历史） */
void push(Stack* stack, Song song) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = stack->top;
    stack->top = newNode;
    stack->size++;
}

/* 出栈（查看最近播放）。返回 1 成功，0 栈为空 */
int pop(Stack* stack, Song* song) {
    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return 0;
    }

    StackNode* temp = stack->top;
    *song = temp->song;
    stack->top = stack->top->next;
    free(temp);
    stack->size--;
    return 1;
}

/* 显示播放历史（不删除元素） */
void displayStack(const Stack* stack) {
    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return;
    }

    printf("\n========== 播放历史 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    int index = 1;
    StackNode* current = stack->top;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++, current->song.name, current->song.artist, current->song.album);
        current = current->next;
    }
    printf("================================\n");
    printf("历史记录中共有 %d 首歌曲\n\n", stack->size);
}

/* 清空栈 */
void clearStack(Stack* stack) {
    while (stack->top != NULL) {
        StackNode* temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
    stack->size = 0;
}

/* ----------------------------- 辅助功能 ----------------------------- */

/* 输入歌曲信息 */
Song inputSong(void) {
    Song song;
    printf("请输入歌曲名称：");
    fgets(song.name, MAX_NAME_LEN, stdin);
    song.name[strcspn(song.name, "\n")] = '\0';

    printf("请输入歌手：");
    fgets(song.artist, MAX_ARTIST_LEN, stdin);
    song.artist[strcspn(song.artist, "\n")] = '\0';

    printf("请输入专辑：");
    fgets(song.album, MAX_ALBUM_LEN, stdin);
    song.album[strcspn(song.album, "\n")] = '\0';

    return song;
}

/* ----------------------------- 菜单 ----------------------------- */

void showMainMenu(void) {
    printf("\n========== 音乐播放器 ==========\n");
    printf("1. 歌曲管理\n");
    printf("2. 播放队列管理\n");
    printf("3. 播放历史查看\n");
    printf("4. 播放歌曲（从队列中播放）\n");
    printf("5. 随机播放（从歌曲列表中随机选择）\n");
    printf("0. 退出程序\n");
    printf("================================\n");
    printf("请选择操作：");
}

void showSongMenu(void) {
    printf("\n========== 歌曲管理 ==========\n");
    printf("1. 添加歌曲\n");
    printf("2. 删除歌曲\n");
    printf("3. 修改歌曲\n");
    printf("4. 查询歌曲\n");
    printf("5. 显示所有歌曲\n");
    printf("6. 按名称排序\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
    printf("请选择操作：");
}

void showQueueMenu(void) {
    printf("\n========== 播放队列管理 ==========\n");
    printf("1. 添加歌曲到播放队列\n");
    printf("2. 显示播放队列\n");
    printf("3. 清空播放队列\n");
    printf("4. 随机打乱播放队列\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
    printf("请选择操作：");
}

/* ----------------------------- 主程序 ----------------------------- */
int main(void) {
    ListNode* songList = NULL;   /* 歌曲列表（链表） */
    Queue playQueue;             /* 播放队列 */
    Stack playHistory;           /* 播放历史 */

    initQueue(&playQueue);
    initStack(&playHistory);
    srand((unsigned int)time(NULL));

    int choice, subChoice;
    char name[MAX_NAME_LEN];
    Song song;

    printf("欢迎使用音乐播放器！\n");

    while (1) {
        showMainMenu();
        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("输入无效，请重新选择！\n");
            continue;
        }
        getchar();

        switch (choice) {
            case 1:  /* 歌曲管理 */
                while (1) {
                    showSongMenu();
                    scanf("%d", &subChoice);
                    getchar();

                    switch (subChoice) {
                        case 1:  /* 添加歌曲 */
                            song = inputSong();
                            addSongToList(&songList, song);
                            break;
                        case 2:  /* 删除歌曲 */
                            printf("请输入要删除的歌曲名称：");
                            fgets(name, MAX_NAME_LEN, stdin);
                            name[strcspn(name, "\n")] = '\0';
                            deleteSongFromList(&songList, name);
                            break;
                        case 3:  /* 修改歌曲 */
                            printf("请输入要修改的歌曲名称：");
                            fgets(name, MAX_NAME_LEN, stdin);
                            name[strcspn(name, "\n")] = '\0';
                            modifySongInList(songList, name);
                            break;
                        case 4:  /* 查询歌曲 */
                            printf("请输入要查询的歌曲名称：");
                            fgets(name, MAX_NAME_LEN, stdin);
                            name[strcspn(name, "\n")] = '\0';
                            {
                                ListNode* found = findSongInList(songList, name);
                                if (found != NULL) {
                                    printf("\n找到歌曲：\n");
                                    printf("  名称：%s\n", found->song.name);
                                    printf("  歌手：%s\n", found->song.artist);
                                    printf("  专辑：%s\n", found->song.album);
                                } else {
                                    printf("未找到歌曲 \"%s\"！\n", name);
                                }
                            }
                            break;
                        case 5:  /* 显示所有歌曲 */
                            displayAllSongs(songList);
                            break;
                        case 6:  /* 按名称排序 */
                            sortSongsByName(&songList);
                            break;
                        case 0:  /* 返回主菜单 */
                            goto main_menu;
                        default:
                            printf("无效的选择，请重新输入！\n");
                    }
                }
        main_menu:
                break;

            case 2:  /* 播放队列管理 */
                while (1) {
                    showQueueMenu();
                    scanf("%d", &subChoice);
                    getchar();

                    switch (subChoice) {
                        case 1:  /* 添加歌曲到播放队列 */
                            printf("请输入要添加到播放队列的歌曲名称：");
                            fgets(name, MAX_NAME_LEN, stdin);
                            name[strcspn(name, "\n")] = '\0';
                            {
                                ListNode* found = findSongInList(songList, name);
                                if (found != NULL) {
                                    enqueue(&playQueue, found->song);
                                } else {
                                    printf("未找到歌曲 \"%s\"！请先在歌曲管理中添加该歌曲。\n", name);
                                }
                            }
                            break;
                        case 2:  /* 显示播放队列 */
                            displayQueue(&playQueue);
                            break;
                        case 3:  /* 清空播放队列 */
                            clearQueue(&playQueue);
                            printf("播放队列已清空！\n");
                            break;
                        case 4:  /* 随机打乱播放队列 */
                            shuffleQueue(&playQueue);
                            break;
                        case 0:  /* 返回主菜单 */
                            goto main_menu2;
                        default:
                            printf("无效的选择，请重新输入！\n");
                    }
                }
        main_menu2:
                break;

            case 3:  /* 播放历史查看 */
                displayStack(&playHistory);
                break;

            case 4:  /* 播放歌曲（从队列中播放） */
                if (dequeue(&playQueue, &song)) {
                    printf("\n正在播放：\n");
                    printf("  名称：%s\n", song.name);
                    printf("  歌手：%s\n", song.artist);
                    printf("  专辑：%s\n", song.album);
                    printf("播放完成！\n");
                    push(&playHistory, song);
                }
                break;

            case 5:  /* 随机播放（从歌曲列表中随机选一首入队并播放） */
                {
                    int len = getListLength(songList);
                    if (len == 0) {
                        printf("歌曲列表为空，无法随机播放！\n");
                        break;
                    }
                    int target = rand() % len;
                    ListNode* current = songList;
                    for (int i = 0; i < target; i++) {
                        current = current->next;
                    }
                    printf("\n正在随机播放：\n");
                    printf("  名称：%s\n", current->song.name);
                    printf("  歌手：%s\n", current->song.artist);
                    printf("  专辑：%s\n", current->song.album);
                    printf("播放完成！\n");
                    push(&playHistory, current->song);
                }
                break;

            case 0:  /* 退出程序 */
                printf("感谢使用，再见！\n");
                while (songList != NULL) {
                    ListNode* temp = songList;
                    songList = songList->next;
                    free(temp);
                }
                clearQueue(&playQueue);
                clearStack(&playHistory);
                return 0;

            default:
                printf("无效的选择，请重新输入！\n");
        }
    }

    return 0;
}
