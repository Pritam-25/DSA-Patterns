#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
private:
  ListNode *mergeLinkedList(ListNode *l1, ListNode *l2) {
    ListNode dummy;
    ListNode *temp = &dummy;

    while (l1 != nullptr) {
      temp->next = new ListNode(l1->val);
      temp = temp->next;
      l1 = l1->next;
    }

    while (l2 != nullptr) {
      temp->next = new ListNode(l2->val);
      temp = temp->next;
      l2 = l2->next;
    }

    return dummy.next;
  }

public:
  ListNode *oddEvenList(ListNode *head) {
    ListNode dummy1, dummy2;

    ListNode *temp1 = &dummy1;
    ListNode *temp2 = &dummy2;

    int position = 1;

    while (head != nullptr) {
      // odd positions
      if (position % 2 != 0) {
        temp1->next = new ListNode(head->val);
        temp1 = temp1->next;
      } else { // even positions
        temp2->next = new ListNode(head->val);
        temp2 = temp2->next;
      }

      head = head->next;
      position++;
    }

    return mergeLinkedList(dummy1.next, dummy2.next);
  }
};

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
  Solution sol;

  ListNode *l1 = createList({2, 1, 3, 5, 6, 4, 7});

  ListNode *ans = sol.oddEvenList(l1);

  while (ans != nullptr) {
    cout << ans->val << " ";
    ans = ans->next;
  }

  cout << endl;

  return 0;
}