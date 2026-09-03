#include <stdlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int len=30;
int main()
{
    int len;
    srand(time(NULL));
    scanf("%d",&len);
    int mas[len];
    for (int i=0;i<len;i++)mas[i]=rand();
    int key=2;
    int i=0;
    int j=len-1;
    while (mas[i]%2==0 && i<len )i++;
    for (int h=j; h>=0; h--) if (mas[h]>mas[j])j=h;
    long long sum1=0, sum2=0;
    for (int k=i;k<j;k++)
    {
        if (mas[k]>0)sum1+=mas[k];
    }
    for (int k=j;k<len;k++)
    {
        if (mas[k]%2==0)sum2+=mas[k];
    }
    int nwe[len];
    i=0;
    for (int k=0;k<len;k++)
    {
        if (mas[k]%key!=0)
        {
            nwe[i]=mas[k];
            i++;
        }
    }
    return 0;





}



//
// Created by afa on 03.09.2026.
//
