# 🪵 Heap / Priority Queue — Complete Roadmap

A heap is one of the **highest ROI interview data structures** because the same few patterns repeat again and again:

* **Top K**
* **Smallest/Largest**
* **Streaming**
* **Scheduling**
* **Merge K Sorted**
* **Median**
* **Greedy + Heap**

As many interview prep discussions point out, once you recognize the “top-k / dynamic min-max” pattern, many problems become straightforward. ([Tech Interview][1])

---

# 📚 Heap Learning Resources

* [Heap Data Structure - GeeksforGeeks](https://www.geeksforgeeks.org/dsa/heap-data-structure/?utm_source=chatgpt.com)
* [Top Heap Interview Problems - GeeksforGeeks](https://www.geeksforgeeks.org/top-50-problems-on-heap-data-structure-asked-in-interviews/?utm_source=chatgpt.com)
* [Heap Interview Patterns (Top K, Merge K, Median)](https://www.techinterview.org/post/3233474196/coding-interview-heap-priority-queue-patterns-top-k-elements-merge-k-sorted-median-stream-scheduling-two-heaps/?utm_source=chatgpt.com)
* [Heap Theory Questions](https://www.geeksforgeeks.org/commonly-asked-data-structure-interview-questions-on-heap-data-structure/?utm_source=chatgpt.com)

---

# 🧠 What is a Heap?

A Heap is a **Complete Binary Tree** that follows:

## 🔺 Max Heap

Parent ≥ Children

```text
        50
      /    \
    30      40
   /  \    /  \
 10  20  35  37
```

---

## 🔻 Min Heap

Parent ≤ Children

```text
        5
      /   \
     8     10
    / \    / \
   20 15  30 40
```

---

# ⚡ Core Properties

| Property   | Value      |
| ---------- | ---------- |
| Insert     | O(log n)   |
| Delete Top | O(log n)   |
| Peek Top   | O(1)       |
| Build Heap | O(n)       |
| Heap Sort  | O(n log n) |

([GeeksforGeeks][2])

---

# 🧩 Heap Recognition Pattern

## 🚨 Use Heap When You See

### ✅ Kth Largest / Smallest

```text
kth largest
top k
smallest k
largest k
```

---

### ✅ Dynamic Min/Max

```text
continuously changing data
stream
running integers
priority
highest frequency
```

---

### ✅ Merge Multiple Sorted Structures

```text
merge k sorted lists
merge k arrays
smallest range
matrix
```

---

### ✅ Scheduling

```text
task scheduler
cpu scheduling
meeting rooms
minimum cost
```

---

# 🔥 STL Quick Revision (C++)

## Max Heap

```cpp
priority_queue<int> maxHeap;
```

---

## Min Heap

```cpp
priority_queue<int, vector<int>, greater<int>> minHeap;
```

---

## Push

```cpp
minHeap.push(x);
```

---

## Top

```cpp
minHeap.top();
```

---

## Pop

```cpp
minHeap.pop();
```

---

# 🌳 Heap Internal Array Mapping

```text
index = i

left child  = 2*i + 1
right child = 2*i + 2
parent      = (i - 1)/2
```

---

# 🪄 Master Heap Patterns

---

# 1️⃣ Top K Pattern

## 🔑 Core Idea

Maintain heap of size `k`

---

## 🧠 Trick

| Problem        | Heap     |
| -------------- | -------- |
| Kth Largest    | Min Heap |
| Kth Smallest   | Max Heap |
| Top K Frequent | Min Heap |
| K Closest      | Max Heap |

---

## 📌 Famous Questions

* Kth Largest Element in Array
* Kth Smallest Element
* Top K Frequent Elements
* K Closest Points to Origin
* Sum Between k1 and k2

---

## 🧠 Mental Model

```text
Need top K largest?

Keep smallest among K on top
=> Min Heap
```

---

# 2️⃣ Streaming Pattern

## 🔑 Core Idea

Continuously incoming data.

Heap helps maintain answers dynamically.

---

## 📌 Famous Questions

* Kth Largest in Stream
* Median From Data Stream
* Design Twitter
* Task Scheduler

---

# 3️⃣ Merge K Sorted Pattern

## 🔑 Core Idea

Put first element of every list into min heap.

Always take smallest.

---

## 📌 Famous Questions

* Merge K Sorted Lists
* Merge K Arrays
* Smallest Range Covering K Lists
* Kth Smallest in Matrix

---

# 4️⃣ Two Heaps Pattern

## 🔑 Core Idea

Maintain:

* left half → max heap
* right half → min heap

Used for median.

---

## 📌 Famous Questions

* Find Median From Data Stream

This “two heap pattern” is one of the most repeated interview heap techniques. ([Tech Interview][3])

---

# 5️⃣ Greedy + Heap Pattern

## 🔑 Core Idea

Always choose best available option.

Heap helps fetch it quickly.

---

## 📌 Famous Questions

* Minimum Cost of Ropes
* Connect Sticks
* Magician and Chocolates
* Take Gifts From Richest Pile
* Last Stone Weight
* Profit Maximization

---

# 🗂️ COMPLETE HEAP ROADMAP

# 🌱 1. Heap Fundamentals

<details open>
<summary><strong>Basics</strong></summary>

<br>

* [ ] Heap Introduction
* [ ] Min Heap vs Max Heap
* [ ] Array Representation
* [ ] Heapify
* [ ] Build Heap
* [ ] Insert in Heap
* [ ] Delete from Heap
* [ ] Priority Queue STL
* [ ] Heap Sort
* [ ] Height of Heap

</details>

---

# 🟢 2. Easy Heap Problems

<details open>
<summary><strong>Foundation Problems</strong></summary>

<br>

* [ ] 1. Implement Min Heap
* [ ] 2. Check if Array Represents Min Heap
* [ ] 3. Convert Min Heap to Max Heap
* [ ] 4. Heap Sort
* [ ] 5. Height of Heap
* [ ] 6. Last Stone Weight
* [ ] 7. Take Gifts From Richest Pile
* [ ] 8. Minimum Cost of Ropes
* [ ] 9. Magician and Chocolates

</details>

---

# 🟡 3. Top K Pattern

<details open>
<summary><strong>Kth Largest / Smallest</strong></summary>

<br>

* [ ] 10. Kth Largest Element in Array
* [ ] 11. Kth Smallest Element
* [ ] 12. K Largest Elements
* [ ] 13. Top K Frequent Elements
* [ ] 14. Replace Elements By Rank
* [ ] 15. Sum Between k1th and k2th Smallest
* [ ] 16. K Closest Elements
* [ ] 17. K Closest Points to Origin

</details>

---

# 🟠 4. Streaming Heap Problems

<details open>
<summary><strong>Dynamic Data Problems</strong></summary>

<br>

* [ ] 18. Kth Largest Element in Stream
* [ ] 19. Find Median From Data Stream
* [ ] 20. Design Twitter
* [ ] 21. Task Scheduler

</details>

---

# 🔵 5. Merge K Sorted Pattern

<details open>
<summary><strong>Merge Based Problems</strong></summary>

<br>

* [ ] 22. Merge K Sorted Lists
* [ ] 23. Merge K Sorted Arrays
* [ ] 24. Sort K Sorted Array
* [ ] 25. Kth Element in Matrix
* [ ] 26. Smallest Range Covering Elements from K Lists

</details>

---

# 🟣 6. Heap + Greedy

<details open>
<summary><strong>Greedy + Heap Combination</strong></summary>

<br>

* [ ] 27. Minimum Cost to Connect Sticks
* [ ] 28. Profit Maximization
* [ ] 29. Hand of Straights
* [ ] 30. Construct Target Array With Multiple Sums

</details>

---

# 🔴 7. Heap + Tree Problems

<details open>
<summary><strong>Tree + Heap Mixed</strong></summary>

<br>

* [ ] 31. Merge Two Binary Max Heaps
* [ ] 32. Is Binary Tree Heap
* [ ] 33. BST to Max Heap

</details>

---

# ⚫ 8. Advanced Heap Problems

<details open>
<summary><strong>Hard Interview Questions</strong></summary>

<br>

* [ ] 34. Maximum Sum Combination
* [ ] 35. Sliding Window Median
* [ ] 36. IPO
* [ ] 37. Reorganize String
* [ ] 38. Furthest Building You Can Reach
* [ ] 39. Meeting Rooms II
* [ ] 40. Minimum Refueling Stops
* [ ] 41. Swim in Rising Water

</details>

---

# 🧠 Most Important Heap Concepts

# 🔥 Min Heap vs Max Heap

| Problem Type        | Heap      |
| ------------------- | --------- |
| Largest K Elements  | Min Heap  |
| Smallest K Elements | Max Heap  |
| Median              | Two Heaps |
| Merge Sorted Lists  | Min Heap  |
| Scheduling          | Min Heap  |
| Frequency Problems  | Min Heap  |

---

# 🔥 Build Heap is O(n)

Most students wrongly think:

```text
n insertions
=> O(n log n)
```

But actual heapify build is:

```text
O(n)
```

([Tech Interview][1])

---

# 🔥 Heap != Sorted Array

A common misconception.

Heap only guarantees:

```text
parent <= children
```

NOT full sorting.

Example:

```text
[1, 3, 2]
```

is valid min heap.

([Reddit][4])

---

# 🧪 Interview Cheat Sheet

# 📌 Top K Largest

```cpp
priority_queue<int, vector<int>, greater<int>> minHeap;
```

Keep size = k

---

# 📌 Top K Smallest

```cpp
priority_queue<int> maxHeap;
```

Keep size = k

---

# 📌 Median

```text
left  -> max heap
right -> min heap
```

Balance sizes.

---

# 📌 Merge K Sorted

```text
Store:
(value, row/list index, column/node)
```

---

# 📌 Scheduling Problems

Usually:

```text
min heap by ending time
```

---

# 🎯 Most Important Heap Questions

## ⭐ Must Do

| Problem                     | Pattern        |
| --------------------------- | -------------- |
| Kth Largest Element         | Top K          |
| Top K Frequent              | Frequency Heap |
| Merge K Sorted Lists        | Merge Pattern  |
| Find Median From Stream     | Two Heaps      |
| Task Scheduler              | Greedy + Heap  |
| Minimum Cost of Ropes       | Greedy + Heap  |
| Kth Largest in Stream       | Streaming      |
| Smallest Range from K Lists | Advanced Merge |

---

# 🧠 Final Revision Flow

```text
Heap Basics
   ↓
Priority Queue STL
   ↓
Top K Pattern
   ↓
Merge K Sorted
   ↓
Two Heaps
   ↓
Greedy + Heap
   ↓
Advanced Heap Problems
```

---

# 🎥 Great Visual Topics to Draw

Since you like recursion-tree and execution-order visualizations, these heap visuals are extremely useful:

## 📦 Draw These

* Heapify Up
* Heapify Down
* Insert Operation
* Delete Operation
* Build Heap
* Heap Sort
* Kth Largest Min Heap Evolution
* Median Two Heaps Balancing
* Merge K Lists Heap State

---

# 💡 Golden Interview Insight

Most heap interview questions reduce to:

```text
Can I maintain the minimum/maximum efficiently
while data changes dynamically?
```

If YES → heap is probably the answer.

That exact “dynamic min/max + top-k” recognition pattern is repeatedly emphasized in interview prep discussions. ([Tech Interview][1])

[1]: https://www.techinterview.org/post/3233466504/heap-patterns/?utm_source=chatgpt.com "Heap and Priority Queue Interview Patterns: K-th Largest, Merge Streams, and Scheduling (2025) – techinterview"
[2]: https://www.geeksforgeeks.org/commonly-asked-data-structure-interview-questions-on-heap-data-structure/?utm_source=chatgpt.com "Commonly Asked Data Structure Interview Questions on Heap Data Structure - GeeksforGeeks"
[3]: https://www.techinterview.org/post/3233474196/coding-interview-heap-priority-queue-patterns-top-k-elements-merge-k-sorted-median-stream-scheduling-two-heaps/?utm_source=chatgpt.com "Coding Interview: Heap/Priority Queue Patterns — Top-K, Merge K Sorted, Median from Stream, Scheduling, Two Heaps – techinterview"
[4]: https://www.reddit.com/r/AskProgramming/comments/lz2oww?utm_source=chatgpt.com "Why isn't min heap used in heap sort which gives the sorted array directly?"
