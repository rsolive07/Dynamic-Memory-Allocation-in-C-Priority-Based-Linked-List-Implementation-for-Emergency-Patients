# 🚑 Emergency Patient Management System
**Dynamic Memory Allocation & Priority-Based Linked List in C**

![Language](https://img.shields.io/badge/Language-C-blue)
![Course](https://img.shields.io/badge/Course-Advanced_Data_Structures_(25CS21001)-green)
![Year](https://img.shields.io/badge/Year-II_Year_I_Sem-orange)

A C-based Emergency Patient Management System using dynamic memory allocation (`malloc()`/`free()`) and a priority-sorted singly linked list to eliminate array limits and memory waste. It keeps patients ordered by urgency (`CRITICAL`, `MODERATE`, `LOW`) while preserving arrival order for ties.

---

## 👥 Team & Guidance
* **P. NITYA REDDY** (`25R11A6247`)
* **R. OLIVE RAMOLA** (`25R11A6251`)
* **Under the Guidance of:** Ms. D Subhashini, Sr. Assistant Professor, Cyber Security
* **Institution:** Geethanjali College of Engineering and Technology (Autonomous), Hyderabad

---

## 🚨 Priority Levels & Node Structure
Each patient is stored as a dynamically allocated `struct Patient` node on the heap containing `id`, `name`, `priority`, and a `next` pointer.

| Priority Level | Value | Meaning | Memory Action |
| :--- | :---: | :--- | :--- |
| **CRITICAL** | `1` | Life-threatening, immediate treatment | Inserted at the front via `malloc()` |
| **MODERATE** | `2` | Serious but stable, treatment soon | Sorted behind Critical nodes |
| **LOW** | `3` | Minor condition, can wait | Sorted at the end; freed on discharge |

---

## ⚙️ Operations & Time Complexity

| Menu Option | Operation | Description | Time Complexity | Space Complexity |
| :---: | :--- | :--- | :---: | :---: |
| `1` | **Register Patient** | `malloc()` new node & insert in sorted order | `O(n)` | `O(1)` |
| `2` | **Search Patient** | Traverse list by unique ID | `O(n)` | `O(1)` |
| `3` | **Display All** | Print table of all active patients | `O(n)` | `O(1)` |
| `4` | **Priority List** | Display patients from most to least urgent | `O(n)` | `O(1)` |
| `5` | **Update Details** | Unlink node, edit data & re-insert sorted | `O(n)` | `O(1)` |
| `6` | **Discharge Patient** | Unlink node & release memory with `free()` | `O(n)` | `O(1)` |
| `7` | **Exit** | Free all remaining nodes (zero leaks) | `O(n)` | `O(1)` |

---

## 💻 Compile and Run Locally

```bash
gcc -Wall -Wextra main.c -o patient_system
./patient_system
