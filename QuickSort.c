#include <stdio.h>

void quickSort(int arr[], int low, int high);

void quickSort(int arr[], int low, int high){
    if (low < high){
        int pivot = arr[low]; 
        int i = low + 1;
        int j = high;       
        int temp;

        while (i <= j) {
        
            while (i <= high && arr[i] <= pivot){
                i++;
            }
          
            while (j > low && arr[j] > pivot){
                j--;         
            }
            
            if (i < j){
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        
        
        temp = arr[low];
        arr[low] = arr[j];
        arr[j] = temp;

       
        quickSort(arr, low, j - 1);
        quickSort(arr, j + 1, high);
    }
}

int main(){
    int arr[100], n, i;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter elements:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    
    quickSort(arr, 0, n - 1);
    
    printf("Sorted array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}
