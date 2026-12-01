# 🍔 Food Delivery Order Scheduling System

A terminal-based **Data Structures & Algorithms (DSA)** project written in **C** that simulates a real-time food delivery dispatch engine. The system prioritizes urgent customer orders, assigns delivery riders fairly in a round-robin cycle, and logs completed deliveries dynamically.

---

## 📌 Project Overview

| Attribute | Details |
| :--- | :--- |
| **Developer** | Hanuman Ram |
| **Language** | C (C99 / C11 Standard) |
| **Interface** | Command-Line Interface (CLI) |
| **Core Data Structures** | Priority Queue, Circular Queue, Singly Linked List |

---

## 🧠 Data Structures Architecture

This project demonstrates how three distinct linear data structures work together to solve a real-world logistics problem:

1. **Priority Queue (Linked-List Implementation) — *Order Management***
   * Stores all active/pending customer orders.
   * Orders are inserted in sorted order based on priority:
     * `1` — **VIP / Express** (Dispatched first)
     * `2` — **Normal** (Standard delivery)
     * `3` — **Scheduled** (Low urgency)
   * Preserves **FIFO (First-In, First-Out)** order among requests sharing the same priority level.

2. **Circular Queue (Array Implementation) — *Rider Rotation***
   * Manages a fixed fleet of delivery riders (`Aarav`, `Vikram`, `Rohan`, `Kabir`).
   * Uses modulo arithmetic (`(index + 1) % MAX_RIDERS`) to assign the rider at the `front` and rotate them to the `rear` in $O(1)$ time, ensuring fair workload distribution without shifting array elements.

3. **Singly Linked List — *Delivery History Log***
   * Dynamically records every dispatched and completed order along with the assigned rider's name.
   * Grows at runtime without fixed size limits and cleanly releases heap memory (`free()`) upon program termination.

---

## ✨ Features

* **Place New Order:** Accepts customer name, food item(s), and priority level, inserting the order into its exact position in the Priority Queue.
* **Smart Dispatch Engine:** Pops the highest-priority order, assigns the next available rider from the Circular Queue, rotates the rider to the back of the shift, and archives the order in the Linked List.
* **Live Queue Inspection:** View pending orders sorted by urgency and inspect the current rider shift rotation.
* **Order Tracking & Search:** Look up any order by its unique Order ID (`#101`, `#102`, etc.) across both active pending orders and completed delivery history.
* **Order Cancellation:** Remove a pending order by ID before dispatch while maintaining queue integrity.
* **Memory Safe:** Deallocates all dynamically allocated nodes on exit to prevent memory leaks.

---

## ⚙️ Time & Space Complexity

| Operation | Data Structure Used | Time Complexity |
| :--- | :--- | :--- |
| **Place Order** | Priority Queue | $O(n)$ |
| **Dispatch Order** | Priority Queue + Circular Queue + Linked List | $O(1)$ / $O(k)^*$ |
| **View Pending Orders** | Priority Queue | $O(n)$ |
| **View Rider Rotation** | Circular Queue | $O(r)$ |
| **Search / Cancel Order** | Priority Queue / Linked List | $O(n + k)$ |

> *$n$ = number of pending orders, $k$ = number of completed orders, $r$ = fixed rider fleet size (`MAX_RIDERS = 4`).*

---

## 🚀 Getting Started

### Prerequisites
* A C compiler such as **GCC** (MinGW-w64 on Windows, GCC on Linux, or Clang on macOS).

### Compilation & Execution

1. **Clone or download the repository:**
   ```bash
   git clone [https://github.com/your-username/food-delivery-scheduler-c.git](https://github.com/your-username/food-delivery-scheduler-c.git)
   cd food-delivery-scheduler-c