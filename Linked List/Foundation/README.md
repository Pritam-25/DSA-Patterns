# Singly Linked List Notes

## 1. What it is

A **singly linked list** is a sequence of nodes. Each node stores:

- **Data** — here, an integer named `val`
- **A pointer to the next node** — `next`

```cpp
struct ListNode {
    int val;
    ListNode* next;

    ListNode(int value) : val(value), next(nullptr) {}
};
```

`head` points to the first node. The last node’s `next` is `nullptr`. An empty list has `head == nullptr`.

```text
head
 ↓
[10 | •] → [20 | •] → [30 | nullptr]
```

## 2. How traversal works

Start at `head`, visit each node, and follow its `next` pointer until reaching `nullptr`.

```cpp
ListNode* current = head;
while (current != nullptr) {
    cout << current->val << " ";
    current = current->next;
}
```

A list only links forward, so reaching a previous node requires starting from `head` and traversing again.

## 3. Common operations

| Operation | Basic idea | Time |
|---|---|---:|
| Traverse / print | Follow `next` until `nullptr` | O(n) |
| Search by value | Check each node in order | O(n) |
| Count nodes | Traverse and increment a counter | O(n) |
| Insert at head | Link new node to old head, update `head` | O(1) |
| Insert at tail | Find last node, link new node | O(n)* |
| Delete head | Move `head` forward, free old head | O(1) |
| Delete tail | Find node before tail, detach and free tail | O(n) |
| Insert/delete at a position | Find the relevant node, then relink | O(n) |

\*Tail insertion is O(1) if the list also stores a tail pointer.

For a list with `n` nodes, traversing or searching may visit all `n` nodes. Inserting or deleting is quick **once you already have the node before the change point**; finding that node can take O(n).

## 4. Pointer changes

### Insert at the head

```cpp
ListNode* newNode = new ListNode(value);
newNode->next = head;
head = newNode;
```

The new node points to the old first node; then `head` moves to the new node.

### Insert after a node

```cpp
newNode->next = previous->next;
previous->next = newNode;
```

Set the new node’s link first so the rest of the list stays connected.

### Delete after a node

```cpp
ListNode* victim = previous->next;
previous->next = victim->next;
delete victim;
```

Reconnect the list around the removed node, then free its memory.

## 5. Positions and edge cases

The pasted code uses **1-based positions**:

- Position `1` is the head.
- Inserting at `count + 1` appends to the list.
- Deleting an invalid position leaves the list unchanged.

Always consider an empty list, a one-node list, changes at the head or tail, and a value that is not found.

## 6. Memory management in C++

Nodes created with `new` must eventually be released with `delete`. Your pasted `LinkedList` destructor walks the list and deletes each node, which prevents those nodes from leaking when the list is destroyed.

The pasted class also disables copying. That prevents two list objects from owning the same nodes and both trying to delete them. A fuller implementation could instead define safe copy behavior or use smart pointers.

## 7. Notes on your pasted code

Both pasted files contain the same implementation. It demonstrates head/tail insertion, insertion by position or value, deletion, counting, printing, and cleanup.

One small improvement: `countNode` does not modify the list, so it can be declared `const` and take a `const ListNode*`:

```cpp
int countNode(const ListNode* node) const {
    int count = 0;
    while (node != nullptr) {
        ++count;
        node = node->next;
    }
    return count;
}
```

**Key idea:** a singly linked list changes by updating `head` or a node’s `next` pointer. Careful pointer updates and handling empty and one-node lists are central to implementing it correctly.