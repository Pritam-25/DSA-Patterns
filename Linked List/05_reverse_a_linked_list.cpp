#include <iostream>
using namespace std;

struct ListNode {
  int val;
  ListNode *next;

  explicit ListNode(int value = 0, ListNode *nextNode = nullptr)
      : val(value), next(nextNode) {}
};

class Solution {
public:
  ListNode *reverseRecursively(ListNode *head) {
    // Empty list or one-node list is already reversed.
    if (head == nullptr || head->next == nullptr) {
      return head;
    }

    // Reverse the list after head.
    ListNode *newHead = reverseRecursively(head->next);

    // Put the current node after its former next node.
    head->next->next = head;

    // The old head becomes the new tail.
    head->next = nullptr;

    return newHead;
  }

  ListNode *reverseWithPointers(ListNode *head) {
    ListNode *previous = nullptr;
    ListNode *current = head;

    while (current != nullptr) {
      // Save the next node before changing the current link.
      ListNode *front = current->next;

      // Reverse this node's link.
      current->next = previous;

      // Advance both pointers.
      previous = current;
      current = front;
    }

    // previous is the new head when current reaches nullptr.
    return previous;
  }

  ListNode *reverseWithStack(ListNode *head) {
    stack<int> values;
    ListNode *current = head;

    // Store the values in the stack.
    while (current != nullptr) {
      values.push(current->val);
      current = current->next;
    }

    // Write them back in reverse order.
    current = head;
    while (current != nullptr) {
      current->val = values.top();
      values.pop();
      current = current->next;
    }

    return head;
  }
};

void printList(const ListNode *head) {
  while (head != nullptr) {
    cout << head->val;

    if (head->next != nullptr) {
      cout << " -> ";
    }

    head = head->next;
  }

  cout << endl;
}

ListNode *createList(const vector<int> &values) {
  ListNode dummy;
  ListNode *tail = &dummy;

  for (auto &value : values) {
    tail->next = new ListNode(value);
    tail = tail->next;
  }

  return dummy.next;
}

int main() {
  ListNode *head = createList({1, 2, 3, 4, 5});

  Solution sol;
  sol.reverseWithStack(head);

  // sortZeroOneTwoInPlace(head);
  printList(head); // 0 -> 0 -> 1 -> 1 -> 2 -> 2

  return 0;
}