#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RIDERS 4 

// Node for Priority Queue (Active Orders) & Linked List (Completed History)
typedef struct Order {
    int orderId;
    char customerName[50];
    char foodItem[50];
    int priority;          // 1: VIP/Express, 2: Normal, 3: Scheduled
    char assignedRider[50];
    struct Order* next;
} Order;

// Structure for a Delivery Rider
typedef struct {
    int riderId;
    char name[50];
    int deliveriesCompleted;
} Rider;

// Circular Queue for Rider Rotation
typedef struct {
    Rider riders[MAX_RIDERS];
    int front;
    int rear;
    int count;
} RiderCircularQueue;

// ==========================================
// 2. GLOBAL POINTERS & INITIALIZATION
// ==========================================
Order* pqHead = NULL;         // Priority Queue Head (Pending Orders)
Order* historyHead = NULL;    // Singly Linked List Head (Delivered Orders)
RiderCircularQueue riderQ;    // Circular Queue for Riders
int nextOrderId = 101;

void initRiders() {
    riderQ.front = 0;
    riderQ.rear = -1;
    riderQ.count = 0;

    char* names[MAX_RIDERS] = {"Aarav", "Vikram", "Rohan", "Kabir"};
    for (int i = 0; i < MAX_RIDERS; i++) {
        riderQ.rear = (riderQ.rear + 1) % MAX_RIDERS;
        riderQ.riders[riderQ.rear].riderId = i + 1;
        strcpy(riderQ.riders[riderQ.rear].name, names[i]);
        riderQ.riders[riderQ.rear].deliveriesCompleted = 0;
        riderQ.count++;
    }
}

const char* getPriorityLabel(int p) {
    if (p == 1) return "VIP / Express";
    if (p == 2) return "Normal";
    return "Scheduled";
}

// ==========================================
// 3. PRIORITY QUEUE OPERATIONS (PENDING ORDERS)
// ==========================================

// Insert order in sorted order of priority (1 is highest)
void placeOrder() {
    Order* newOrder = (Order*)malloc(sizeof(Order));
    if (!newOrder) {
        printf("\n[Error] Memory allocation failed!\n");
        return;
    }

    newOrder->orderId = nextOrderId++;
    strcpy(newOrder->assignedRider, "Unassigned");
    newOrder->next = NULL;

    printf("\n--- Place New Food Order ---\n");
    printf("Customer Name: ");
    scanf(" %[^\n]", newOrder->customerName);

    printf("Food Item(s) : ");
    scanf(" %[^\n]", newOrder->foodItem);

    do {
        printf("Priority (1 = VIP/Express, 2 = Normal, 3 = Scheduled): ");
        scanf("%d", &newOrder->priority);
        if (newOrder->priority < 1 || newOrder->priority > 3) {
            printf("Invalid priority! Enter 1, 2, or 3.\n");
        }
    } while (newOrder->priority < 1 || newOrder->priority > 3);

    // Priority Queue Insertion: lower number = higher priority
    if (pqHead == NULL || newOrder->priority < pqHead->priority) {
        newOrder->next = pqHead;
        pqHead = newOrder;
    } else {
        Order* temp = pqHead;
        // Maintain FIFO for orders with the same priority
        while (temp->next != NULL && temp->next->priority <= newOrder->priority) {
            temp = temp->next;
        }
        newOrder->next = temp->next;
        temp->next = newOrder;
    }

    printf("\n[Success] Order #%d placed under [%s] priority!\n",
           newOrder->orderId, getPriorityLabel(newOrder->priority));
}

void viewPendingOrders() {
    printf("\n==================== PENDING ORDERS (PRIORITY QUEUE) ====================\n");
    if (pqHead == NULL) {
        printf("No pending orders in the queue.\n");
        return;
    }

    printf("%-10s %-18s %-20s %-15s\n", "Order ID", "Customer", "Food Item", "Priority");
    printf("-------------------------------------------------------------------------\n");
    Order* temp = pqHead;
    while (temp != NULL) {
        printf("#%-9d %-18s %-20s %-15s\n",
               temp->orderId, temp->customerName, temp->foodItem, getPriorityLabel(temp->priority));
        temp = temp->next;
    }
}

// ==========================================
// 4. CIRCULAR QUEUE + LINKED LIST DISPATCH
// ==========================================

// Dequeue highest-priority order, assign next rider in Circular Queue,
// rotate rider to rear, and append order to Linked List history.
void dispatchNextOrder() {
    if (pqHead == NULL) {
        printf("\n[Info] No pending orders to dispatch.\n");
        return;
    }

    // 1. Pop highest-priority order from Priority Queue
    Order* dispatchedOrder = pqHead;
    pqHead = pqHead->next;
    dispatchedOrder->next = NULL;

    // 2. Fetch rider at front of Circular Queue & rotate to rear
    Rider currentRider = riderQ.riders[riderQ.front];
    currentRider.deliveriesCompleted++;
    strcpy(dispatchedOrder->assignedRider, currentRider.name);

    // Rotate front to rear in Circular Queue
    riderQ.front = (riderQ.front + 1) % MAX_RIDERS;
    riderQ.rear = (riderQ.rear + 1) % MAX_RIDERS;
    riderQ.riders[riderQ.rear] = currentRider;

    // 3. Append completed order to Singly Linked List (Delivery History)
    if (historyHead == NULL) {
        historyHead = dispatchedOrder;
    } else {
        Order* temp = historyHead;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = dispatchedOrder;
    }

    printf("\n==================== ORDER DISPATCHED ====================\n");
    printf("Order ID       : #%d\n", dispatchedOrder->orderId);
    printf("Customer       : %s\n", dispatchedOrder->customerName);
    printf("Food Item      : %s\n", dispatchedOrder->foodItem);
    printf("Priority       : %s\n", getPriorityLabel(dispatchedOrder->priority));
    printf("Assigned Rider : %s (Rider #%d)\n", currentRider.name, currentRider.riderId);
    printf("Status         : Delivered & Logged to History\n");
}

void viewRiderQueue() {
    printf("\n================ RIDER SHIFT ROTATION (CIRCULAR QUEUE) ================\n");
    printf("%-12s %-18s %-22s %-15s\n", "Queue Pos", "Rider Name", "Deliveries Done", "Status");
    printf("-----------------------------------------------------------------------\n");

    for (int i = 0; i < riderQ.count; i++) {
        int idx = (riderQ.front + i) % MAX_RIDERS;
        printf("%-12d %-18s %-22d %-15s\n",
               i + 1,
               riderQ.riders[idx].name,
               riderQ.riders[idx].deliveriesCompleted,
               (i == 0) ? "NEXT UP" : "Waiting");
    }
}

// ==========================================
// 5. LINKED LIST OPERATIONS (ORDER HISTORY)
// ==========================================

void viewDeliveryHistory() {
    printf("\n=================== COMPLETED DELIVERIES (LINKED LIST) ==================\n");
    if (historyHead == NULL) {
        printf("No orders have been delivered yet.\n");
        return;
    }

    printf("%-10s %-16s %-18s %-14s %-15s\n",
           "Order ID", "Customer", "Food Item", "Priority", "Delivered By");
    printf("-------------------------------------------------------------------------\n");

    Order* temp = historyHead;
    int total = 0;
    while (temp != NULL) {
        printf("#%-9d %-16s %-18s %-14s %-15s\n",
               temp->orderId,
               temp->customerName,
               temp->foodItem,
               getPriorityLabel(temp->priority),
               temp->assignedRider);
        total++;
        temp = temp->next;
    }
    printf("-------------------------------------------------------------------------\n");
    printf("Total Completed Orders: %d\n", total);
}

void searchOrder() {
    int id;
    printf("\nEnter Order ID to search: ");
    scanf("%d", &id);

    // Search in Priority Queue (Pending)
    Order* temp = pqHead;
    while (temp != NULL) {
        if (temp->orderId == id) {
            printf("\n[Found in Pending Queue] Order #%d | Customer: %s | Item: %s | Priority: %s\n",
                   temp->orderId, temp->customerName, temp->foodItem, getPriorityLabel(temp->priority));
            return;
        }
        temp = temp->next;
    }

    // Search in Linked List (Delivered History)
    temp = historyHead;
    while (temp != NULL) {
        if (temp->orderId == id) {
            printf("\n[Found in History] Order #%d | Customer: %s | Item: %s | Rider: %s\n",
                   temp->orderId, temp->customerName, temp->foodItem, temp->assignedRider);
            return;
        }
        temp = temp->next;
    }

    printf("\n[Not Found] No order exists with ID #%d.\n", id);
}

void cancelPendingOrder() {
    if (pqHead == NULL) {
        printf("\n[Info] No pending orders to cancel.\n");
        return;
    }

    int id;
    printf("\nEnter Pending Order ID to cancel: ");
    scanf("%d", &id);

    Order* temp = pqHead;
    Order* prev = NULL;

    while (temp != NULL && temp->orderId != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\n[Not Found] Order #%d is not in the pending queue.\n", id);
        return;
    }

    if (prev == NULL) {
        pqHead = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);
    printf("\n[Cancelled] Order #%d has been removed from the queue.\n", id);
}

void freeAllMemory() {
    Order* temp;
    while (pqHead != NULL) {
        temp = pqHead;
        pqHead = pqHead->next;
        free(temp);
    }
    while (historyHead != NULL) {
        temp = historyHead;
        historyHead = historyHead->next;
        free(temp);
    }
}

// ==========================================
// 6. MAIN TERMINAL MENU
// ==========================================
int main() {
    int choice;
    initRiders();

    while (1) {
        printf("\n============================================================\n");
        printf("         FOOD DELIVERY ORDER SCHEDULING SYSTEM (C)          \n");
        printf("============================================================\n");
        printf("1. Place New Order (Insert into Priority Queue)\n");
        printf("2. Dispatch Highest-Priority Order (Assign Circular Rider)\n");
        printf("3. View Pending Orders (Priority Queue)\n");
        printf("4. View Rider Shift Rotation (Circular Queue)\n");
        printf("5. View Completed Order History (Linked List)\n");
        printf("6. Search Order by ID\n");
        printf("7. Cancel Pending Order\n");
        printf("0. Exit\n");
        printf("------------------------------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // Clear invalid input buffer
            printf("\n[Invalid Input] Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1: placeOrder(); break;
            case 2: dispatchNextOrder(); break;
            case 3: viewPendingOrders(); break;
            case 4: viewRiderQueue(); break;
            case 5: viewDeliveryHistory(); break;
            case 6: searchOrder(); break;
            case 7: cancelPendingOrder(); break;
            case 0:
                freeAllMemory();
                printf("\nExiting system. Memory cleaned up. Goodbye!\n");
                return 0;
            default:
                printf("\n[Error] Invalid option. Try again.\n");
        }
    }
}