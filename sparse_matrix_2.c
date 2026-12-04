#include <stdio.h>

int main(void)
{
    int i, j, a[3][3], z = 0, nz = 0, k = 0;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
        {
            printf("Enter number: ");
            if (scanf("%d", &a[i][j]) != 1)
                return 1;
        }

    printf("The matrix is:\n");
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
            printf("%d ", a[i][j]);

        printf("\n");
    }

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
        {
            if (a[i][j] == 0)
                z++;
            else
                nz++;
        }
    int s[3][nz];
    if (nz > z)
        printf("Its a dense matrix");
    else
    {
        for (i = 0; i < 3; i++)
            for (j = 0; j < 3; j++)
            {
                if (a[i][j] != 0)
                {
                    s[0][k] = i;
                    s[1][k] = j;
                    s[2][k] = a[i][j];
                    k++;
                }
            }

        printf("Sparse matrix (row column value):\n");
        for (i = 0; i < 3; i++)
        {
            for (j = 0; j < nz; j++)
                printf("%d ", s[i][j]);
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}
