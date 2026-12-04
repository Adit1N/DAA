#include <stdio.h>
void selectActivities(int start[], int finish[], int n) {
    int i, j;

    printf("Selected activities are: \n");

    i = 0;
    printf("Activity %d (Start: %d, Finish: %d)\n", i, start[i], finish[i]);

    for (j = 1; j < n; j++) {
      
        if (start[j] >= finish[i]) {
            printf("Activity %d (Start: %d, Finish: %d)\n", j, start[j], finish[j]);
            
            i = j; 
        }
    }
}

int main() {
    int start[]  = {1, 3, 0, 5, 8, 5};
    int finish[] = {2, 4, 8, 7, 12, 9};

    int n = sizeof(start) / sizeof(start[0])
    
    selectActivities(start, finish, n);

    return 0;
}
