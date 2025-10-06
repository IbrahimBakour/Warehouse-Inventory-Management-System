#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Employee structure
typedef struct {
    int employeeID;
    char employeeName[50];
    float salary;
} Employee;

// Customer structure
typedef struct {
    int customerID;
    char customerName[50];
    char address[100];
} Customer;

// Order structure with nested Employee and Customer structures
typedef struct {
    int orderID;
    Employee employeeInfo;
    Customer customerInfo;
    char product[50];
    int quantity;
} Order;

// Linked list node
typedef struct Node {
    Order data;
    struct Node* next;
} Node;

Node* inventory = NULL; // Global linked list for inventory

// Stack structure
typedef struct {
    Node* top;
} Stack;

// Queue structure
typedef struct {
    Node* front;
    Node* rear;
} Queue;

// Function prototypes
void addItem(Order order);
void removeItem(int orderID);
void displayInventory();
Node* searchItem(char name[]);
void updateItem(int orderID, Order newOrder);
void sortInventory();
Stack* createStack();
void push(Stack* stack, Order order);
void pop(Stack* stack);
Queue* createQueue();
void enqueue(Queue* queue, Order order);
void dequeue(Queue* queue);

// Function prototypes for displaying information
void displayEmployee(Employee emp);
void displayCustomer(Customer cust);
void displayOrder(Order ord);
Employee createEmployee(int empID, const char empName[], float salary);
Customer createCustomer(int custID, const char custName[], const char addr[]);
Employee createEmployeeWithInput();
Customer createCustomerWithInput();

int main() {
    int choice;
    Order order;
    char productName[50];

    do {
        printf("\nWarehouse Inventory Management System\n");
        printf("1. Add Item\n");
        printf("2. Remove Item\n");
        printf("3. Update Item\n");
        printf("4. Display Inventory\n");
        printf("5. Push Item to Stack\n");
        printf("6. Pop Item from Stack\n");
        printf("7. Enqueue Item to Queue\n");
        printf("8. Dequeue Item from Queue\n");
        printf("9. Search Item\n");
        printf("10. Sort Inventory\n");
        printf("11. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter item details:\n");
                printf("Order ID: ");
                scanf("%d", &order.orderID);
                printf("Employee details:\n");
                order.employeeInfo = createEmployeeWithInput();
                printf("Customer details:\n");
                order.customerInfo = createCustomerWithInput();
                printf("Product: ");
                scanf("%s", order.product);
                printf("Quantity: ");
                scanf("%d", &order.quantity);
                addItem(order);
                printf("Item added to the inventory.\n");
                break;

            case 2:
                printf("Enter Order ID of the item to remove: ");
                scanf("%d", &order.orderID);
                removeItem(order.orderID);
                break;

            case 3:
                printf("Enter details to update an item:\n");
                printf("Order ID: ");
                scanf("%d", &order.orderID);
                printf("Employee details:\n");
                order.employeeInfo = createEmployeeWithInput();
                printf("Customer details:\n");
                order.customerInfo = createCustomerWithInput();
                printf("Product: ");
                scanf("%s", order.product);
                printf("Quantity: ");
                scanf("%d", &order.quantity);
                updateItem(order.orderID, order);
                break;

            case 4:
                printf("\nCurrent Inventory:\n");
                displayInventory();
                break;

            case 5:
                printf("Enter item details to push onto the stack:\n");
                printf("Order ID: ");
                scanf("%d", &order.orderID);
                printf("Employee details:\n");
                order.employeeInfo = createEmployee(0, "", 0.0);
                printf("Customer details:\n");
                order.customerInfo = createCustomer(0, "", "");
                printf("Product: ");
                scanf("%s", order.product);
                printf("Quantity: ");
                scanf("%d", &order.quantity);
                push(createStack(), order);
                break;

            case 6:
                pop(createStack());
                break;

            case 7:
                printf("Enter item details to enqueue:\n");
                printf("Order ID: ");
                scanf("%d", &order.orderID);
                printf("Employee details:\n");
                order.employeeInfo = createEmployee(0, "", 0.0);
                printf("Customer details:\n");
                order.customerInfo = createCustomer(0, "", "");
                printf("Product: ");
                scanf("%s", order.product);
                printf("Quantity: ");
                scanf("%d", &order.quantity);
                enqueue(createQueue(), order);
                break;

            case 8:
                dequeue(createQueue());
                break;

            case 9:
                printf("Enter product name of the item to search: ");
                scanf("%s", productName);
                Node* foundItem = searchItem(productName);
                if (foundItem != NULL) {
                    printf("Item found:\n");
                    displayOrder(foundItem->data);
                } else {
                    printf("Item with product name %s not found in inventory.\n", productName);
                }
                break;

            case 10:
                sortInventory();
                printf("Inventory sorted by Order ID.\n");
                break;

            case 11:
                printf("Exiting Warehouse Inventory Management System.\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 11);

    // Free allocated memory before exiting
    Node* current = inventory;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }

    return 0;
}

// Function to display Employee information
void displayEmployee(Employee emp) {
    printf("Employee ID: %d\n", emp.employeeID);
    printf("Employee Name: %s\n", emp.employeeName);
    printf("Salary: %.2f\n\n", emp.salary);
}

// Function to display Customer information
void displayCustomer(Customer cust) {
    printf("Customer ID: %d\n", cust.customerID);
    printf("Customer Name: %s\n", cust.customerName);
    printf("Address: %s\n\n", cust.address);
}

// Function to display Order information
void displayOrder(Order ord) {
    printf("Order ID: %d\n\n", ord.orderID);
    displayEmployee(ord.employeeInfo);
    displayCustomer(ord.customerInfo);
    printf("Product: %s\n", ord.product);
    printf("Quantity: %d\n", ord.quantity);
}



// Function to create and return an Employee structure
Employee createEmployee(int empID, const char empName[], float salary) {
    Employee emp;
    emp.employeeID = empID;
    strncpy(emp.employeeName, empName, sizeof(emp.employeeName) - 1);
    emp.employeeName[sizeof(emp.employeeName) - 1] = '\0';
    emp.salary = salary;
    return emp;
}

// Function to create and return a Customer structure
Customer createCustomer(int custID, const char custName[], const char addr[]) {
    Customer cust;
    cust.customerID = custID;
    strncpy(cust.customerName, custName, sizeof(cust.customerName) - 1);
    cust.customerName[sizeof(cust.customerName) - 1] = '\0';
    strncpy(cust.address, addr, sizeof(cust.address) - 1);
    cust.address[sizeof(cust.address) - 1] = '\0';
    return cust;
}

Employee createEmployeeWithInput() {
    Employee emp;
    printf("Enter Employee ID: ");
    scanf("%d", &emp.employeeID);
    printf("Enter Employee Name: ");
    scanf("%s", emp.employeeName);
    printf("Enter Salary: ");
    scanf("%f", &emp.salary);
    return emp;
}

Customer createCustomerWithInput() {
    Customer cust;
    printf("Enter Customer ID: ");
    scanf("%d", &cust.customerID);
    printf("Enter Customer Name: ");
    scanf("%s", cust.customerName);
    printf("Enter Address: ");
    scanf("%s", cust.address);
    return cust;
}
// Function to add an item to the inventory (linked list)
void addItem(Order order) {
    Node* newItem = (Node*)malloc(sizeof(Node));
    if (newItem == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    newItem->data = order;
    newItem->next = inventory;
    inventory = newItem;
}

// Function to remove an item from the inventory (linked list)
void removeItem(int orderID) {
    Node* current = inventory;
    Node* prev = NULL;

    while (current != NULL && current->data.orderID != orderID) {
        prev = current;
        current = current->next;
    }

    if (current != NULL) {
        if (prev == NULL) {
            inventory = current->next;
        } else {
            prev->next = current->next;
        }
        free(current);
        printf("Item with Order ID %d removed from inventory.\n", orderID);
    } else {
        printf("Item with Order ID %d not found in inventory.\n", orderID);
    }
}

// Function to display the entire inventory (linked list)
void displayInventory() {
    if (inventory == NULL) {
        printf("Inventory is empty.\n");
        return;
    }Node* current = inventory;
    while (current != NULL) {
    printf("\n***************\nOrder ID: ");
        printf("%d\n", current->data.orderID);
        printf("\nEmployee Details:\n");
        displayEmployee(current->data.employeeInfo);
        printf("Customer Details:\n");
        displayCustomer(current->data.customerInfo);
        printf("Product: %s\n", current->data.product);
        printf("Quantity: %d\n***************\n", current->data.quantity);
        current = current->next;
    }
}

// Function to search for an item by product name (linked list)
Node* searchItem(char name[]) {
    Node* current = inventory;
    while (current != NULL) {
        if (strcmp(current->data.product, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Function to update an item in the inventory (linked list)
void updateItem(int orderID, Order newOrder) {
    Node* current = inventory;
    while (current != NULL) {
        if (current->data.orderID == orderID) {
            current->data = newOrder;
            printf("Item with Order ID %d updated in the inventory.\n", orderID);
            return;
        }
        current = current->next;
    }
    printf("Item with Order ID %d not found in inventory.\n", orderID);
}

// Function to sort the inventory by order ID (linked list)
void sortInventory() {
    if (inventory == NULL) {
        printf("Inventory is empty. Nothing to sort.\n");
        return;
    }

    int count = 0;
    Node* current = inventory;
    while (current != NULL) {
        count++;
        current = current->next;
    }

    Order* arr = (Order*)malloc(count * sizeof(Order));
    if (arr == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    current = inventory;
    for (int i = 0; i < count; i++) {
        arr[i] = current->data;
        current = current->next;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j].orderID > arr[j + 1].orderID) {
                Order temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    current = inventory;
    for (int i = 0; i < count; i++) {
        current->data = arr[i];
        current = current->next;
    }

    free(arr);
}

// Function to create and return a new stack
Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    if (stack == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for stack.\n");
        exit(EXIT_FAILURE);
    }
    stack->top = NULL;
    return stack;
}

// Function to push an item onto the stack
void push(Stack* stack, Order order) {
    addItem(order); // Reusing the addItem function for linked list
}

// Function to pop an item from the stack
void pop(Stack* stack) {
    if (inventory == NULL) {
        printf("Inventory is empty. Nothing to pop.\n");
        return;
    }
    int orderID = inventory->data.orderID;
    removeItem(orderID);
    printf("Item with Order ID %d popped from the inventory.\n", orderID);
}

// Function to create and return a new queue
Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    if (queue == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for queue.\n");
        exit(EXIT_FAILURE);
    }
    queue->front = queue->rear = NULL;
    return queue;
}

// Function to enqueue an item into the queue
void enqueue(Queue* queue, Order order) {
    Node* newItem = (Node*)malloc(sizeof(Node));
    if (newItem == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for queue item.\n");
        exit(EXIT_FAILURE);
    }

    newItem->data = order;
    newItem->next = NULL;

    if (queue->rear == NULL) {
        queue->front = queue->rear = newItem;
    } else {
        queue->rear->next = newItem;
        queue->rear = newItem;
    }
}// Function to dequeue an item from the queue
void dequeue(Queue* queue) {
    if (queue->front == NULL) {
        printf("Queue is empty. Nothing to dequeue.\n");
        return;
    }
    int orderID = queue->front->data.orderID;
    Node* temp = queue->front;
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    printf("Item with Order ID %d dequeued from the queue.\n", orderID);
}
