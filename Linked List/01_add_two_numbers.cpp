#include <iostream>
using namespace std;

struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
  ListNode *addTwoNumbers(ListNode *l1, ListNode *l2) {
    ListNode dummy;
    ListNode *temp = &dummy;
    int carry = 0;

    while (l1 != nullptr || l2 != nullptr) {
      int sum = carry;

      if (l1 != nullptr) {
        sum += l1->val;
        l1 = l1->next;
      }

      if (l2 != nullptr) {
        sum += l2->val;
        l2 = l2->next;
      }

      carry = sum / 10;
      temp->next = new ListNode(sum % 10);
      temp = temp->next; // Advance to the new tail.
    }

    if (carry > 0) {
      temp->next = new ListNode(carry);
    }

    return dummy.next;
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

  ListNode *l1 = createList({2, 4, 3});
  ListNode *l2 = createList({5, 6, 4});

  ListNode *ans = sol.addTwoNumbers(l1, l2);

  while (ans != nullptr) {
    cout << ans->val << " ";
    ans = ans->next;
  }

  cout << endl;

  return 0;
}