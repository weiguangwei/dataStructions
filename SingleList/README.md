# 链表
<img src="单链表重要考点.png"></img>
### 一、链表由两部分组成
$链表 =数据域+指针域$
### 二、时间复杂度
插入、删除所需的时间复杂度为 $O(1)$
<br>解释说明：因为插入、删除只需要改变指针的指向无需移动其他元素
<br>查询所需的时间复杂度为 $O(n)$
<br>因为需要遍历全链表，所以时间复杂度为 $O(n)$

### 三、插入元素
在单向链表中插入元素时，只需要将上一个节点的指针域指向要插入的节点，要插入的节点的指针域指向下一个节点即可。
#### 尾插法（还有头插法、中间插入）
```C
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
```

### 四、删除元素
删除元素这里只需要将上一个节点的指针域指向要删除的节点的下一个节点的指针域，然后将删除的节点释放掉即可。
```C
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
```
### 五、查找元素
核心思想：遍历每一个节点
```C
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
```
### 六、修改元素
只需要将找到的节点的数据域进行修改即可。
```C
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
```
## 七、与顺序表相比链表的好处
1、插入和删除执行效率高
<br>(1)顺序表：中间插入和删除元素时需要向后移动每一个元素，所用的时间复杂度为 $O(n)$
<br>(2)单链表：只需要修改指针，执行效率为 $O(1)$
<br>2、不需要连续的内存空间
<br>(1)顺序表：必须申请一块连续的内存空间，内存碎片多可能会申请失败。
<br>(2)单链表：节点可以分布在内存任意位置通过指针相连接，对内存连续性要求没那么高。内存利用率更灵活。
<br>3、容量动态伸缩，无需扩容
<br>(1)顺序表：容量固定，满了要扩容（重新申请更大数组并拷贝全部元素），扩容有开销，还可能浪费空间。
<br>(2)单链表：需要新元素时随时申请一个节点，删除时释放节点，按需分配，理论上没有“容量上限”（受可用内存限制），也不存在扩容拷贝问题。
<br>4、删除节点时不需要移动位置
<br>顺序表删除中间元素要移动后面所有元素；链表删除只需改前驱的指针并释放节点，不涉及数据搬移。
<br>5、使用场景
<br>单向链表天然适合实现栈（头插头删）、队列（尾插头删，配尾指针），以及需要频繁动态增删的场景，如邻接表、哈希桶链、LRU 链表等。
<br>6、内存按需分配，不预留空位
<br>顺序表往往要预留一定容量，可能长期空着一部分；链表每个节点都是实际使用的，没有“预留浪费”（但每个节点要额外存指针，有指针开销）。