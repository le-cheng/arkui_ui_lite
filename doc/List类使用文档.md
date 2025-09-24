# List类使用文档

## 概述

`List` 是 OpenHarmony UI Lite 框架中提供的双向循环链表模板类，位于 `gfx_utils/list.h` 头文件中。该类实现了标准的双向链表数据结构，提供了添加、删除、插入、清空、弹出等基本操作功能。

## 类结构

### ListNode 节点类

```cpp
template<typename T>
class ListNode : public HeapBase {
public:
    ListNode<T>* prev_;  // 指向前一个节点
    ListNode<T>* next_;  // 指向后一个节点
    T data_;             // 存储的数据
};
```

### List 链表类

```cpp
template<typename T>
class List : public HeapBase {
protected:
    ListNode<T> head_;   // 哨兵节点（不存储数据）
    uint16_t size_;      // 链表大小
};
```

## 核心特性

1. **双向循环链表**：每个节点都有前向和后向指针
2. **哨兵节点设计**：使用 `head_` 作为哨兵节点，简化边界条件处理
3. **模板类**：支持任意数据类型
4. **内存管理**：自动管理节点的创建和销毁

## 主要方法

### 构造和析构

```cpp
// 构造函数 - 创建空链表
List();

// 析构函数
virtual ~List();
```

### 数据访问

```cpp
// 获取第一个元素的数据
const T Front() const;

// 获取最后一个元素的数据
const T Back() const;
```

### 添加元素

```cpp
// 在链表末尾添加元素
void PushBack(T data);

// 在链表开头添加元素
void PushFront(T data);

// 在指定节点前插入元素
void Insert(ListNode<T>* node, T data);
```

### 删除元素

```cpp
// 删除末尾元素
void PopBack();

// 删除开头元素
void PopFront();

// 删除指定节点，返回下一个节点
ListNode<T>* Remove(ListNode<T>* node);

// 清空所有元素
void Clear();
```

### 节点访问

```cpp
// 获取第一个数据节点
ListNode<T>* Begin() const;
ListNode<T>* Head() const;  // 同 Begin()

// 获取哨兵节点（结束标记）
const ListNode<T>* End() const;

// 获取最后一个数据节点
ListNode<T>* Tail() const;

// 获取指定节点的下一个节点
ListNode<T>* Next(const ListNode<T>* node) const;
```

### 状态查询

```cpp
// 检查链表是否为空
bool IsEmpty() const;

// 获取链表大小
uint16_t Size() const;
```

## 使用示例

### 基本使用

```cpp
#include "gfx_utils/list.h"
using namespace OHOS;

// 创建整数链表
List<int> intList;

// 添加元素
intList.PushBack(10);
intList.PushBack(20);
intList.PushFront(5);

// 访问元素
int first = intList.Front();  // 5
int last = intList.Back();    // 20
int size = intList.Size();    // 3
```

### 遍历链表

```cpp
// 正确的遍历方式
ListNode<int>* node = intList.Begin();
const ListNode<int>* endNode = intList.End();

while (node != endNode) {
    printf("数据: %d\n", node->data_);
    node = node->next_;
}
```

### 使用范围for循环（需要自定义迭代器）

```cpp
// 注意：List类本身不支持范围for循环
// 需要手动遍历或实现迭代器
```

### 删除特定元素

```cpp
// 查找并删除值为20的节点
ListNode<int>* node = intList.Begin();
const ListNode<int>* endNode = intList.End();

while (node != endNode) {
    if (node->data_ == 20) {
        node = intList.Remove(node);  // Remove返回下一个节点
        break;
    } else {
        node = node->next_;
    }
}
```

### 在指定位置插入

```cpp
// 在第二个位置插入元素15
ListNode<int>* secondNode = intList.Begin()->next_;
if (secondNode != intList.End()) {
    intList.Insert(secondNode, 15);
}
```

## 重要注意事项

### 1. 循环条件

**错误用法**：
```cpp
// ❌ 错误：在循环链表中节点永远不会为nullptr
while (node != nullptr) {
    // 这会导致死循环！
}
```

**正确用法**：
```cpp
// ✅ 正确：使用End()作为结束条件
while (node != list.End()) {
    // 正常遍历
}
```

### 2. 内存管理

- 链表会自动管理节点内存
- 调用 `Remove()` 或 `PopBack()/PopFront()` 时会自动释放节点
- 析构时会自动清理所有节点

### 3. 空链表处理

```cpp
if (list.IsEmpty()) {
    // 空链表处理
    return;
}

// 或者检查大小
if (list.Size() == 0) {
    // 空链表处理
}
```

### 4. 节点有效性

```cpp
// 在使用节点前检查有效性
if (node != nullptr && node != list.End()) {
    // 安全使用节点
    T data = node->data_;
}
```

## 性能特性

- **插入/删除**：O(1) - 在已知节点位置时
- **查找**：O(n) - 需要遍历链表
- **访问首尾**：O(1) - 直接访问
- **空间复杂度**：O(n) - 每个元素需要额外的指针空间

## 适用场景

1. **频繁插入/删除**：特别是在链表中间位置
2. **不需要随机访问**：不需要通过索引快速访问元素
3. **动态大小**：元素数量经常变化
4. **内存敏感**：相比vector，避免了大块内存重新分配

## 与其他容器的比较

| 特性 | List | Array/Vector |
|------|------|-------------|
| 随机访问 | O(n) | O(1) |
| 插入/删除 | O(1) | O(n) |
| 内存连续性 | 否 | 是 |
| 缓存友好性 | 差 | 好 |
| 内存开销 | 高 | 低 |

## 常见错误和解决方案

### 1. 死循环问题

**问题**：使用 `!= nullptr` 作为循环条件
**解决**：使用 `!= list.End()` 作为循环条件

### 2. 悬空指针

**问题**：删除节点后继续使用该节点指针
**解决**：使用 `Remove()` 的返回值获取下一个有效节点

### 3. 空链表访问

**问题**：在空链表上调用 `Front()` 或 `Back()`
**解决**：先检查 `IsEmpty()` 或 `Size()`

## 总结

`List` 类是一个功能完整、设计良好的双向循环链表实现。正确理解其哨兵节点设计和循环结构是安全使用的关键。在需要频繁插入删除操作的场景下，它是一个很好的选择。