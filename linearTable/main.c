#include <stdio.h>
#include <stdbool.h>
#ifdef _WIN32
#include <windows.h>
#endif
#define MAX_SIZE 6
typedef int ElemType;

typedef struct {
    ElemType data[MAX_SIZE]; // 存放线性表中的数据
    int Length;              // 存放线性表长度
} sqList;

// 初始化
void sqListInit(sqList* L) {
    for (int i = 0; i < MAX_SIZE; i++) {
        L->data[i] = 0;
    }
    L->Length = 0; // 初始化长度必须为0
}

// 数据初始化
bool sqListInitData(sqList *L) {
    printf("请输入静态表数据的个数(最多%d个): ", MAX_SIZE);
    scanf("%d", &L->Length);
    if (L->Length > MAX_SIZE || L->Length < 0) {
        printf("元素个数超出了范围\n");
        L->Length = 0; // 错误重置
        return false;
    }
    printf("请输入顺序表的元素(空格隔开): ");
    for (int i = 0; i < L->Length; i++) {
        scanf("%d", &L->data[i]);
    }
    return true;
}

// 向表尾巴中插入数据
bool sqListInsert(sqList *L, ElemType e) {
    if (L->Length >= MAX_SIZE) {
        printf("顺序表中的元素已满，无法插入\n");
        return false;
    }
    L->data[L->Length] = e;
    L->Length++;
    return true;
}

// 向位置pos插入数据 (位置从1开始)
bool sqListInsertPos(sqList *L, ElemType e, int pos) {
    // 判断位置合法性：不能小于1，不能大于当前长度+1
    if (pos < 1 || pos > L->Length + 1) {
        printf("位置值输入不合法\n");
        return false;
    }
    if (L->Length >= MAX_SIZE) {
        printf("顺序表已满，无法插入\n");
        return false;
    }

    // 将第pos个位置及之后的元素后移一位 (从后往前移)
    for (int i = L->Length - 1; i >= pos - 1; i--) {
        L->data[i + 1] = L->data[i];
    }

    L->data[pos - 1] = e;
    L->Length++;
    return true;
}

// 删除顺序表pos位置中的数据 (位置从1开始)
bool sqListDelete(sqList *L, ElemType* e, int pos) {
    // 判断位置合法性：不能小于1，不能大于当前长度
    if (pos < 1 || pos > L->Length) {
        printf("位置值输入不合法\n");
        return false;
    }

    *e = L->data[pos - 1];
    // 将第pos个位置之后的元素前移一位 (从前往后移)
    for (int i = pos; i < L->Length; i++) {
        L->data[i - 1] = L->data[i];
    }
    L->Length--;
    return true;
}

// 查找值为e的元素的位序
int sqListFind(sqList *L, ElemType e) {
    for (int i = 0; i < L->Length; i++) {
        if (L->data[i] == e) {
            return i + 1; // 返回位序（1-based）
        }
    }
    return -1;
}

// 查看位置为pos的元素
bool sqListGetValue(sqList *L, int pos, ElemType* e) {
    if (pos < 1 || pos > L->Length) {
        printf("位置值输入不合法\n");
        return false;
    }
    *e = L->data[pos - 1];
    return true;
}

// 顺序表输出
void sqListPrint(sqList *L) {
    if (L->Length == 0) {
        printf("当前顺序表为空。\n");
        return;
    }
    printf("当前顺序表元素为: ");
    for (int i = 0; i < L->Length; i++) {
        printf("%d ", L->data[i]);
    }
    printf("\n");
}

// 显示菜单
void showMenu() {
    printf("\n=== 顺序表操作菜单 ===\n");
    printf("1. 初始化/重新输入顺序表数据\n");
    printf("2. 在表尾插入数据\n");
    printf("3. 在指定位置插入数据\n");
    printf("4. 删除指定位置的数据\n");
    printf("5. 查找元素位置\n");
    printf("6. 获取指定位置的元素\n");
    printf("7. 打印顺序表\n");
    printf("0. 退出程序\n");
    printf("======================\n");
    printf("请输入你的选择: ");
}

int main() {
#ifdef _WIN32
SetConsoleOutputCP(CP_UTF8);
SetConsoleCP(CP_UTF8);
#endif
    sqList L;
    sqListInit(&L);

    int choice;
    ElemType e, val;
    int pos, index;

    // 第一次运行，先让用户输入初始数据
    printf("--- 初始化顺序表 ---\n");
    sqListInitData(&L);

    while (1) {
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                sqListInit(&L); // 重新初始化清空
                sqListInitData(&L);
                break;
            case 2:
                printf("请输入要插入到表尾的元素: ");
                scanf("%d", &e);
                if (sqListInsert(&L, e)) {
                    printf("插入成功！\n");
                }
                break;
            case 3:
                printf("请输入要插入的位置(1-%d): ", L.Length + 1);
                scanf("%d", &pos);
                printf("请输入要插入的元素: ");
                scanf("%d", &e);
                if (sqListInsertPos(&L, e, pos)) {
                    printf("插入成功！\n");
                }
                break;
            case 4:
                printf("请输入要删除的位置(1-%d): ", L.Length);
                scanf("%d", &pos);
                if (sqListDelete(&L, &val, pos)) {
                    printf("删除成功！被删除的元素是: %d\n", val);
                }
                break;
            case 5:
                printf("请输入要查找的元素: ");
                scanf("%d", &e);
                index = sqListFind(&L, e);
                if (index != -1) {
                    printf("元素 %d 在顺序表中的位序是: %d\n", e, index);
                } else {
                    printf("未找到元素 %d\n", e);
                }
                break;
            case 6:
                printf("请输入要获取的位置(1-%d): ", L.Length);
                scanf("%d", &pos);
                if (sqListGetValue(&L, pos, &val)) {
                    printf("第 %d 个位置的元素是: %d\n", pos, val);
                }
                break;
            case 7:
                sqListPrint(&L);
                break;
            case 0:
                printf("退出程序。再见！\n");
                return 0;
            default:
                printf("无效的选择，请重新输入！\n");
                break;
        }
    }
    return 0;
}