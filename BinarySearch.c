#include <stdio.h>

 //Recurrsive Approach 
int binarySearch(int arr[], int left, int right, int key)
{
    if (right >= left)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] == key)
        {
            return mid;
        }
        if (arr[mid] > key)
        {
            return binarySearch(arr, left, mid - 1, key);
        }
        if (arr[mid] < key)
        {
            return binarySearch(arr, mid + 1, right, key);
        }
    }

    return -1;
}

int main()
{
    int arr[] = {21, 39, 70, 34, 27, 16, 83, 45, 90, 62};

    int n = sizeof(arr) / sizeof(arr[0]);

    int x = 27;

    int result = binarySearch(arr, 0, n - 1, x);

    if (result == -1)
        printf("Element is not present in array");
    else
        printf("Element is present at index %d", result);

    return 0;
}