#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#endif
typedef struct LNode {
    int data;//数据域
    struct LNode *next;//指针域
}LNode;
//初始化单链表
void LNodeInit(LNode **p) {
    *p = (LNode *)malloc(sizeof(LNode));
    if (*p == NULL) {
        printf("内存分配失败");
        exit(1);
    }
    (*p)->next = NULL;//头结点的next置空
    (*p)->data = 0;//头结点的data进行初始化
}
//尾插元素
void LNodeInsert(LNode *head, int data) {
    LNode *newNode = (LNode *)malloc(sizeof(LNode));
    if (newNode == NULL) {
        printf("内存分配失败");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    LNode *cur = head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = newNode;
}
//删除元素（删除第一个匹配的元素）
void LNodeDelete(LNode *head, int data) {
    LNode *prev = head;
    LNode *cur = head->next;
    while (cur != NULL) {
        if (cur->data == data) {
            prev->next = cur->next;
            free(cur);
            printf("已删除%d\n",data);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    printf("未找到%d\n",data);
}
//修改元素
void LNodeModify(LNode *head, int oldVal, int newVal) {
    LNode *cur = head->next;
    int count = 0;
    while (cur != NULL) {
        if (cur->data == oldVal) {
            cur->data = newVal;
            count++;
        }
        cur = cur->next;
    }
    if (count > 0) {
        printf("已将%d个%d修改为%d\n",count,oldVal,newVal);
    }else {
        printf("未找到%d,修改失败\n",oldVal);
    }
}
//查找元素
void LNodeSearch(LNode *head, int data) {
    LNode *cur = head->next;
    int pos = 1;
    int found = 0;
    while (cur != NULL) {
        if (cur->data == data) {
            printf("找到%d,位置:第%d个结点\n",data,pos);
            found = 1;
        }
        cur = cur->next;
        pos++;
    }
    if (!found) printf("未找到%d\n",data);
}
//输出单链表
void LNodePrint(LNode *head) {
    LNode *cur = head->next;
    while (cur != NULL) {
        printf("%d ", cur->data);
        cur = cur->next;
    }
    printf("\n");
}
//释放链表
void LNodeFree(LNode *head) {
    LNode *cur = head;
    while (cur != NULL) {
        LNode *temp = cur;
        cur = cur->next;
        free(temp);
    }
}
//菜单
void menu(void) {
    printf("\n========== 单链表操作菜单 ==========\n");
    printf("  1. 尾插元素\n");
    printf("  2. 按值删除\n");
    printf("  3. 按值修改\n");
    printf("  4. 按值查找\n");
    printf("  5. 显示链表\n");
    printf("  0. 退出\n");
    printf("====================================\n");
    printf("请输入选项：");
}
int main(void) {
#ifdef _WIN32
SetConsoleCP(CP_UTF8);
SetConsoleOutputCP(CP_UTF8);
#endif
    LNode *list=NULL;
    LNodeInit(&list);
    int choice,value,oldValue,newValue;
    while (1) {
        menu();
        if (scanf("%d",&choice) != 1) {
            printf("输入非法,请重新输入\n");
            while (getchar() != '\n');//清空输入缓冲
            continue;
        }
        switch (choice) {
            case 1:
                printf("请输入要插入的值：");
                scanf("%d",&value);
                LNodeInsert(list,value);
                break;
            case 2:
                printf("请输入要删除的值：");
                scanf("%d", &value);
                LNodeDelete(list, value);
                break;
            case 3:
                printf("请输入要修改的原值：");
                scanf("%d", &oldValue);
                printf("请输入修改后的新值：");
                scanf("%d", &newValue);
                LNodeModify(list, oldValue, newValue);
                break;
            case 4:
                printf("请输入要查找的值：");
                scanf("%d", &value);
                LNodeSearch(list, value);
                break;
            case 5:
                LNodePrint(list);
                break;
            case 0:
                LNodeFree(list);
                printf("已退出，链表已释放\n");
                return 0;
            default:
                printf("无效选项，请重新选择\n");
                break;
        }
    }
    return 0;
}