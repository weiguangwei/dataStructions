# 顺序表
## 重要考点
<img src="线性表重要考点.png"></img>
## 一、什么是顺序表
在数据结构中顺序表是线性表的顺序存储结构，用一组地址连续的存储单元依次存储线性表中的各个元素，使得逻辑上相邻的元素在物理存储位置上也相邻。

$简单公式为：顺序表 = 连续内存 + 有序存储$
## 二、使用顺序表的好处有什么
使用顺序表的时候，当我们知道第一个元素的地址的时候可以根据数据长度推算出后续元素的实际地址（地址是动态的，每一次分配的地址均不一样）

## 三、插入元素
当使用顺序表执行插入任务的时候，需要判断插入元素的位置在表尾还是在其他位置，在表尾的时候，只需要将齐插入至该顺序表的最后一个位置即可。若不在表尾，则需要将其位置后面的每一项都向后挪动一个位置。
```C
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

```
## 四、删除元素
删除元素也需要判断元素的位置，若删除元素在表尾，只需要删除它即可；但若其不在表尾，则需要将其后面的每一个元素都向前挪动一个位置即可

```C
bool sqListDelete(sqList *L, ElemType* e, int pos) {

    *e = L->data[pos - 1];
    // 将第pos个位置之后的元素前移一位 (从前往后移)
    for (int i = pos; i < L->Length; i++) {
        L->data[i - 1] = L->data[i];
    }
    L->Length--;
    return true;
}
```
## 五、查找元素
### 1、根据元素值查找元素位置
方法：直接全遍历
### 2、根据下标元素值查找元素值
方法：顺序表的本质也是数组，所以可以通过使用顺序表的下表直接返回值
```C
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
```
## 六、注意事项
进行增删改查的时候其pos值不能超过当前顺序表定义的最大值（MAX_SIZE），即检查输入的pos值合不合法
```C 
if (pos < 1 || pos > L->Length) {
    printf("位置值输入不合法\n");
    return false;
}
```
