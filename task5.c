#include <stdio.h>
//
// Created by afa on 03.09.2026.
//
int main()
{
    int key;
    printf("Key for add");
    scanf("%d",&key);
    int n;
    scanf("%d",&n);
    for (int i=0;i<n;i++)
    {
        int x;
        scanf("%d",&x);
        int y=x, j=1;
        while (y!=0)
        {
            y/=10;
            j*=10;
        }
        printf("%d\n", x+j*key/10);
        

    }

}