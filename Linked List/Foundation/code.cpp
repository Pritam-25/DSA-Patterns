#include <iostream>

struct ListNode {
    int value;
    ListNode* next;

    // A new node has no next node until it is linked into the list.
    explicit ListNode(int nodeValue, ListNode* nextNode = nullptr)
        : value(nodeValue), next(nextNode) {}
};

class LinkedList {
private:
    ListNode* head;

public:
    // An empty list has no first node.
    LinkedList() : head(nullptr) {}

    // Copying is disabled because this class owns and deletes its nodes.
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // Free all nodes when the list is destroyed.
    ~LinkedList() {
        while (head != nullptr) {
            ListNode* nextNode = head->next;
            delete head;
            head = nextNode;
        }
    }

    // Add a node before the current first node.
    void insertAtHead(int value) {
        head = new ListNode(value, head);
    }

    // Add a node at the end of the list.
    void insertAtTail(int value) {
        ListNode* newNode = new ListNode(value);

        if (head == nullptr) {
            head = newNode;
            return;
        }

        ListNode* currentNode = head;
        while (currentNode->next != nullptr) {
            currentNode = currentNode->next;
        }

        currentNode->next = newNode;
    }

    // Insert at a 1-based position. Position nodeCount + 1 appends.
    void insertAtPosition(int position, int value) {
        const int nodeCount = countNodes();

        if (position < 1 || position > nodeCount + 1) {
            return; // Ignore invalid positions.
        }

        if (position == 1) {
            insertAtHead(value);
            return;
        }

        // Stop at the node immediately before the insertion point.
        ListNode* previousNode = head;
        for (int currentPosition = 1;
             currentPosition < position - 1;
             ++currentPosition) {
            previousNode = previousNode->next;
        }

        ListNode* newNode = new ListNode(value, previousNode->next);
        previousNode->next = newNode;
    }

    // Insert before the first node containing targetValue.
    // Do nothing if the value is not in the list.
    void insertBeforeValue(int targetValue, int newValue) {
        if (head == nullptr) {
            return;
        }

        if (head->value == targetValue) {
            insertAtHead(newValue);
            return;
        }

        ListNode* previousNode = head;
        while (previousNode->next != nullptr &&
               previousNode->next->value != targetValue) {
            previousNode = previousNode->next;
        }

        if (previousNode->next == nullptr) {
            return; // The target value was not found.
        }

        ListNode* newNode = new ListNode(newValue, previousNode->next);
        previousNode->next = newNode;
    }

    // Remove the first node, if one exists.
    void deleteHead() {
        if (head == nullptr) {
            return;
        }

        ListNode* oldHead = head;
        head = head->next;
        delete oldHead;
    }

    // Remove the last node, if one exists.
    void deleteTail() {
        if (head == nullptr) {
            return;
        }

        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            return;
        }

        // Stop at the node immediately before the tail.
        ListNode* previousNode = head;
        while (previousNode->next->next != nullptr) {
            previousNode = previousNode->next;
        }

        delete previousNode->next;
        previousNode->next = nullptr;
    }

    // Remove the node at a 1-based position.
    // Invalid positions leave the list unchanged.
    void deleteAtPosition(int position) {
        if (position < 1 || head == nullptr) {
            return;
        }

        if (position == 1) {
            deleteHead();
            return;
        }

        ListNode* previousNode = head;
        for (int currentPosition = 1;
             currentPosition < position - 1 && previousNode != nullptr;
             ++currentPosition) {
            previousNode = previousNode->next;
        }

        if (previousNode == nullptr || previousNode->next == nullptr) {
            return; // The requested position is past the end.
        }

        ListNode* nodeToDelete = previousNode->next;
        previousNode->next = nodeToDelete->next;
        delete nodeToDelete;
    }

    // Remove the first node containing targetValue.
    void deleteByValue(int targetValue) {
        if (head == nullptr) {
            return;
        }

        if (head->value == targetValue) {
            deleteHead();
            return;
        }

        ListNode* previousNode = head;
        while (previousNode->next != nullptr &&
               previousNode->next->value != targetValue) {
            previousNode = previousNode->next;
        }

        if (previousNode->next == nullptr) {
            return; // The value was not found.
        }

        ListNode* nodeToDelete = previousNode->next;
        previousNode->next = nodeToDelete->next;
        delete nodeToDelete;
    }

    // Return the number of nodes in the list.
    int countNodes() const {
        int nodeCount = 0;
        const ListNode* currentNode = head;

        while (currentNode != nullptr) {
            ++nodeCount;
            currentNode = currentNode->next;
        }

        return nodeCount;
    }

    // Print node values from head to tail.
    void print() const {
        const ListNode* currentNode = head;

        while (currentNode != nullptr) {
            std::cout << currentNode->value << " ";
            currentNode = currentNode->next;
        }

        std::cout << '\n';
    }
};

int main() {
    LinkedList numbers;

    numbers.insertAtTail(10);
    numbers.insertAtTail(20);
    numbers.insertAtTail(30);

    numbers.insertAtHead(5);
    numbers.insertAtPosition(3, 15);
    numbers.insertBeforeValue(30, 25);

    numbers.deleteHead();
    numbers.deleteTail();
    numbers.deleteAtPosition(2);
    numbers.deleteByValue(25);

    numbers.print();

    return 0;
}