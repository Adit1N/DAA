#include <stdio.h>

struct Item {
    int weight;
    int profit;
    float ratio;
};

int main() {
    int n, capacity;
    struct Item item[100], temp;
    int totalWeight = 0, totalProfit = 0;

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter knapsack capacity: ");
    scanf("%d", &capacity);

    for(int i = 0; i < n; i++) {
        printf("Enter weight and profit of item %d: ", i+1);
        scanf("%d %d", &item[i].weight,
                       &item[i].profit);

        item[i].ratio =
            (float)item[i].profit / item[i].weight;
    }

    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if(item[i].ratio < item[j].ratio) {
                temp = item[i];
                item[i] = item[j];
                item[j] = temp;
            }
        }
    }

    for(int i = 0; i < n; i++) {
        if(totalWeight + item[i].weight <= capacity) {
            totalWeight += item[i].weight;
            totalProfit += item[i].profit;
        }
    }
    
    printf("\nGreedy Results:\n");
    printf("Total Weight: %d\n", totalWeight);
    printf("Maximum Profit: %d\n", totalProfit);

    return 0;
}
