
#include <stdio.h>

int main()
{
    int n, M[10][10];
    int i, j, celebrity = 0, flag = 1;

    printf("Enter number of people: ");
    scanf("%d", &n);

    printf("Enter matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &M[i][j]);
        }
    }

    // Find celebrity candidate
    for(i = 0; i < n; i++)
    {
        if(M[celebrity][i] == 1)
            celebrity = i;
    }

    // Verify celebrity
    for(i = 0; i < n; i++)
    {
        if(i != celebrity)
        {
            if(M[celebrity][i] == 1 || M[i][celebrity] == 0)
            {
                flag = 0;
                break;
            }
        }
    }

    if(flag == 1)
        printf("Celebrity is person %d", celebrity);
    else
        printf("No celebrity found");

    return 0;
}
