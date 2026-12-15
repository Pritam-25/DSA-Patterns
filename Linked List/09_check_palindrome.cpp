#include <iostream>
using namespace std;

struct ListNode {
  int val;
  ListNode *next;

  explicit ListNode(int value = 0, ListNode *nextNode = nullptr)
      : val(value), next(nextNode) {}
};

class Solution {
private:
  ListNode *reverse(ListNode *head) {
    ListNode *previous = nullptr;
    ListNode *current = head;

    while (current) {
      ListNode *next = current->next;
      current->next = previous;
      previous = current;
      current = next;
    }

    return previous;
  }

public:
  bool isPalindrome(ListNode *head) {
    ListNode *slow = head;
    ListNode *fast = head;

    while (fast && fast->next) {
      fast = fast->next->next;
      slow = slow->next;
    }

    // reverse second half
    ListNode *secondPart = reverse(slow->next);

    ListNode *fastPointer = head;
    ListNode *secondPointer = secondPart;
    bool palindrome = true;

    // check palindrome or not
    while (secondPointer) {
      if (fastPointer->val != secondPointer->val) {
        palindrome = false;
        break;
      }
      secondPointer = secondPointer->next;
      fastPointer = fastPointer->next;
    }

    // reverse second part back to maintain the linked list
    slow->next = reverse(secondPart);

    return palindrome;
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
  ListNode *head = createList({2, 1, 0, 0, 1, 2});

  Solution sol;

  if (sol.isPalindrome(head)) {
    cout << "palindrome" << endl;
  } else
    cout << "not palindrome" << endl;

  return 0;
}