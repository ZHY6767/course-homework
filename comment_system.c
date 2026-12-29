/*
 * 评论系统（树结构应用 · 多叉树）
 * 数据结构：每个评论节点保存作者、内容、点赞数、直接子评论链表；
 * 多条顶层评论挂在一个评论森林链表中。支持发表评论、回复评论、
 * 树形显示、删除评论（连同其所有子评论）、按编号查看。
 * 编译：gcc comment_system.c -o comment_system.exe -fexec-charset=GBK
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_AUTHOR_LEN  32    /* 作者名称最大长度 */
#define MAX_CONTENT_LEN 200  /* 评论内容最大长度 */

/* 评论节点（多叉树节点） */
typedef struct CommentNode {
    int  id;                              /* 评论编号 */
    char author[MAX_AUTHOR_LEN];          /* 作者 */
    char content[MAX_CONTENT_LEN];        /* 评论内容 */
    int  likes;                           /* 点赞数 */
    struct CommentNode* firstChild;       /* 第一条子评论 */
    struct CommentNode* nextSibling;      /* 下一条同级评论 */
} CommentNode;

/* ----------------------------- 内部辅助函数 ----------------------------- */

/* 创建一个评论节点 */
static CommentNode* createComment(int id, const char* author, const char* content) {
    CommentNode* node = (CommentNode*)malloc(sizeof(CommentNode));
    if (node == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }
    node->id = id;
    strncpy(node->author, author, MAX_AUTHOR_LEN - 1);
    node->author[MAX_AUTHOR_LEN - 1] = '\0';
    strncpy(node->content, content, MAX_CONTENT_LEN - 1);
    node->content[MAX_CONTENT_LEN - 1] = '\0';
    node->likes = 0;
    node->firstChild = NULL;
    node->nextSibling = NULL;
    return node;
}

/* 在森林（顶层链表）中按编号查找节点，返回节点指针；parent 用于记录其父节点 */
static CommentNode* findNode(CommentNode* root, int id, CommentNode** parent) {
    CommentNode* current = root;
    while (current != NULL) {
        if (current->id == id) {
            if (parent != NULL) *parent = NULL;
            return current;
        }
        /* 先在子树里找 */
        CommentNode* childParent = NULL;
        CommentNode* childHit = findNode(current->firstChild, id, &childParent);
        if (childHit != NULL) {
            if (parent != NULL) {
                *parent = (childParent != NULL) ? childParent : current;
            }
            return childHit;
        }
        current = current->nextSibling;
    }
    return NULL;
}

/* 递归释放一棵评论子树 */
static void freeSubtree(CommentNode* node) {
    if (node == NULL) return;
    freeSubtree(node->firstChild);
    freeSubtree(node->nextSibling);
    free(node);
}

/* 递归树形打印，depth 为当前层级 */
static void printTree(CommentNode* node, int depth) {
    while (node != NULL) {
        for (int i = 0; i < depth; i++) {
            printf("    ");
        }
        printf("├─ [#%d] %s：%s（赞 %d）\n",
               node->id, node->author, node->content, node->likes);
        printTree(node->firstChild, depth + 1);
        node = node->nextSibling;
    }
}

/* ----------------------------- 对外功能函数 ----------------------------- */

/* 添加一条顶层评论，返回新评论编号；失败返回 -1 */
int addRootComment(CommentNode** root, int nextId, const char* author, const char* content) {
    CommentNode* node = createComment(nextId, author, content);
    if (node == NULL) return -1;

    if (*root == NULL) {
        *root = node;
    } else {
        CommentNode* current = *root;
        while (current->nextSibling != NULL) {
            current = current->nextSibling;
        }
        current->nextSibling = node;
    }
    printf("评论发表成功！编号：#%d\n", nextId);
    return nextId;
}

/* 回复 parentId 这条评论，新增一条子评论。返回新编号，失败返回 -1 */
int replyComment(CommentNode* root, int parentId, int nextId,
                 const char* author, const char* content) {
    CommentNode* parent = findNode(root, parentId, NULL);
    if (parent == NULL) {
        printf("未找到编号 #%d 的评论，无法回复！\n", parentId);
        return -1;
    }

    CommentNode* node = createComment(nextId, author, content);
    if (node == NULL) return -1;

    /* 新回复插到父评论的子评论链表头部 */
    node->nextSibling = parent->firstChild;
    parent->firstChild = node;

    printf("回复成功！编号：#%d（回复 #%d）\n", nextId, parentId);
    return nextId;
}

/* 为指定评论点赞 */
void likeComment(CommentNode* root, int id) {
    CommentNode* node = findNode(root, id, NULL);
    if (node == NULL) {
        printf("未找到编号 #%d 的评论！\n", id);
        return;
    }
    node->likes++;
    printf("已为 #%d 点赞，当前赞数：%d\n", id, node->likes);
}

/* 删除指定评论及其全部子评论。返回 1 成功，0 失败 */
int deleteComment(CommentNode** root, int id) {
    CommentNode* parent = NULL;
    CommentNode* node = findNode(*root, id, &parent);
    if (node == NULL) {
        printf("未找到编号 #%d 的评论！\n", id);
        return 0;
    }

    if (parent == NULL) {
        /* 删除的是顶层评论 */
        if (*root == node) {
            *root = node->nextSibling;
        } else {
            CommentNode* current = *root;
            while (current != NULL && current->nextSibling != node) {
                current = current->nextSibling;
            }
            if (current != NULL) {
                current->nextSibling = node->nextSibling;
            }
        }
    } else {
        /* 删除的是某条评论的子评论 */
        if (parent->firstChild == node) {
            parent->firstChild = node->nextSibling;
        } else {
            CommentNode* current = parent->firstChild;
            while (current != NULL && current->nextSibling != node) {
                current = current->nextSibling;
            }
            if (current != NULL) {
                current->nextSibling = node->nextSibling;
            }
        }
    }

    freeSubtree(node);
    printf("评论 #%d 及其全部回复已删除！\n", id);
    return 1;
}

/* 显示全部评论（树形） */
void showAllComments(const CommentNode* root) {
    if (root == NULL) {
        printf("暂无评论！\n");
        return;
    }
    printf("\n========== 评论区 ==========\n");
    printTree((CommentNode*)root, 0);
    printf("============================\n\n");
}

/* 释放整棵评论森林 */
void freeAllComments(CommentNode** root) {
    freeSubtree(*root);
    *root = NULL;
}

/* ----------------------------- 菜单 ----------------------------- */

static void showMenu(void) {
    printf("\n========== 评论系统 ==========\n");
    printf("1. 发表评论\n");
    printf("2. 回复评论\n");
    printf("3. 点赞评论\n");
    printf("4. 删除评论\n");
    printf("5. 查看全部评论\n");
    printf("0. 退出程序\n");
    printf("================================\n");
    printf("请选择操作：");
}

/* 读取一行字符串 */
static void readLine(char* buf, int maxLen, const char* tip) {
    printf("%s", tip);
    fgets(buf, maxLen, stdin);
    buf[strcspn(buf, "\n")] = '\0';
}

int main(void) {
    CommentNode* root = NULL;
    int nextId = 1;
    int choice, id;
    char author[MAX_AUTHOR_LEN];
    char content[MAX_CONTENT_LEN];

    printf("欢迎使用评论系统！\n");

    while (1) {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            printf("输入无效，请重新选择！\n");
            continue;
        }
        getchar();

        switch (choice) {
            case 1:  /* 发表评论 */
                readLine(author, MAX_AUTHOR_LEN, "请输入昵称：");
                readLine(content, MAX_CONTENT_LEN, "请输入评论内容：");
                if (addRootComment(&root, nextId, author, content) != -1) {
                    nextId++;
                }
                break;

            case 2:  /* 回复评论 */
                printf("请输入要回复的评论编号：");
                scanf("%d", &id);
                getchar();
                readLine(author, MAX_AUTHOR_LEN, "请输入昵称：");
                readLine(content, MAX_CONTENT_LEN, "请输入回复内容：");
                if (replyComment(root, id, nextId, author, content) != -1) {
                    nextId++;
                }
                break;

            case 3:  /* 点赞 */
                printf("请输入要点赞的评论编号：");
                scanf("%d", &id);
                getchar();
                likeComment(root, id);
                break;

            case 4:  /* 删除 */
                printf("请输入要删除的评论编号：");
                scanf("%d", &id);
                getchar();
                deleteComment(&root, id);
                break;

            case 5:  /* 查看全部 */
                showAllComments(root);
                break;

            case 0:  /* 退出 */
                printf("感谢使用，再见！\n");
                freeAllComments(&root);
                return 0;

            default:
                printf("无效的选择，请重新输入！\n");
        }
    }
}
