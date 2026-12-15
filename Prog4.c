/* ============================================================
   EXPERIMENT 4: BAKERY ORDER COUNTER (CIRCULAR QUEUE)
   ============================================================ */
#include <stdio.h>
#define MAX 5

struct Order {
    int orderId;
    int itemCode;
};

struct Order queue[MAX];
int front4 = -1, rear4 = -1, count4 = 0;

void placeOrder() {
    if (count4 == MAX) {
        printf("Queue Full!\n");
        return;
    }

    struct Order o;
    printf("Enter order ID and item code: ");
    scanf("%d %d", &o.orderId, &o.itemCode);

    if (count4 == 0) front4 = 0;
    rear4 = (rear4 + 1) % MAX;
    queue[rear4] = o;
    count4++;

    printf("Order placed!\n");
}

void serveOrder() {
    if (count4 == 0) {
        printf("No orders to serve!\n");
        return;
    }

    printf("Serving Order ID: %d, Item Code: %d\n",
           queue[front4].orderId, queue[front4].itemCode);

    front4 = (front4 + 1) % MAX;
    count4--;

    if (count4 == 0) front4 = rear4 = -1;
}

void peekOrder() {
    if (count4 == 0) printf("Queue Empty!\n");
    else printf("Next Order: %d, Item: %d\n",
                queue[front4].orderId, queue[front4].itemCode);
}

void displayOrders() {
    if (count4 == 0) {
        printf("Queue Empty!\n");
        return;
    }

    printf("Pending Orders:\n");
    for (int i = 0; i < count4; i++) {
        int k = (front4 + i) % MAX;
        printf("ID: %d Item: %d\n",
               queue[k].orderId, queue[k].itemCode);
    }
    printf("Queue length: %d\n", count4);
}

int main() {
    int ch;
    while (1) {
        printf("\n1.Place Order 2.Serve Order 3.Peek 4.Display 5.Exit\n");
        scanf("%d", &ch);
        switch (ch) {
            case 1: placeOrder(); break;
            case 2: serveOrder(); break;
            case 3: peekOrder(); break;
            case 4: displayOrders(); break;
            case 5: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
