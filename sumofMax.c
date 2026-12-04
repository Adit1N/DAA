#include <stdio.h>

int sumOfMax(int arr[], int n) {
    int res = 0;

    for (int i = 0; i < n; ++i) {
        int currMax = arr[i];

        for (int j = i; j < n; ++j) {

            if (arr[j] > currMax) {
                currMax = arr[j];
            }
            
            res += currMax;
        }
    }
    
    return res;
}

int main() {
    int arr[] = {7, 4, 3};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("%d\n", sumOfMax(arr, n));
    
    return 0;
}