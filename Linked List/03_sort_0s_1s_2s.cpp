#include <iostream>
using namespace std;

struct ListNode {
  int val;
  ListNode *next;

  explicit ListNode(int value = 0, ListNode *nextNode = nullptr)
      : val(value), next(nextNode) {}
};

ListNode *sortZeroOneTwoInPlace(ListNode *head) {
  // Each dummy node is a temporary starting point for a chain.
  ListNode zeroDummy;
  ListNode oneDummy;
  ListNode twoDummy;

  ListNode *zeroTail = &zeroDummy;
  ListNode *oneTail = &oneDummy;
  ListNode *twoTail = &twoDummy;

  ListNode *currentNode = head;

  while (currentNode != nullptr) {
    // Save the next node before changing currentNode's link.
    ListNode *nextNode = currentNode->next;

    // Detach this node from the original list.
    currentNode->next = nullptr;

    // Append the node to the chain matching its value.
    if (currentNode->val == 0) {
      zeroTail->next = currentNode;
      zeroTail = currentNode;
    } else if (currentNode->val == 1) {
      oneTail->next = currentNode;
      oneTail = currentNode;
    } else { // The problem guarantees the value is 2.
      twoTail->next = currentNode;
      twoTail = currentNode;
    }

    currentNode = nextNode;
  }

  // Join the 0 chain to the 1 chain, or to the 2 chain if no 1s exist.
  zeroTail->next = (oneDummy.next != nullptr) ? oneDummy.next : twoDummy.next;

  // Join the 1 chain to the 2 chain.
  oneTail->next = twoDummy.next;

  // Return the first real node, skipping the temporary dummy.
  return zeroDummy.next;
}

ListNode *sortZeroOneTwo(ListNode *head) {
  int count[3] = {0, 0, 0};

  // Count how many 0s, 1s, and 2s are in the list.
  for (ListNode *currentNode = head; currentNode != nullptr;
       currentNode = currentNode->next) {
    count[currentNode->val]++;
  }

  // Overwrite the node values in sorted order.
  ListNode *currentNode = head;

  for (int value = 0; value <= 2; ++value) {
    while (count[value] > 0) {
      currentNode->val = value;
      currentNode = currentNode->next;
      count[value]--;
    }
  }

  return head;
}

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

void deleteList(ListNode *head) {
  while (head != nullptr) {
    ListNode *nextNode = head->next;
    delete head;
    head = nextNode;
  }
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
  ListNode *head = createList({2, 1, 0, 2, 1, 0});

  sortZeroOneTwo(head);
  // sortZeroOneTwoInPlace(head);
  printList(head); // 0 -> 0 -> 1 -> 1 -> 2 -> 2

  deleteList(head);
  return 0;
}