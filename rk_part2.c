//
// Created by afa on 21.10.2026.
//




#include <stdio.h>


double mean(int a[], int n) {
    double sum=0;
    for (int i=0; i<n; i++) {
        sum+=a[i];
    }
    return sum/n;
}

unsigned rightrot(unsigned x, int n) {
    int word_bits = sizeof(unsigned) * 8;
    n = (n % word_bits + word_bits) % word_bits;
    if (n == 0) return x;
    return (x >> n) | (x << (word_bits - n));
}




#define ABS(x) (x>0)?(x):-(x)

int main() {
    int n;
    int a[4]={1,2,3,4};
    printf("%lf \n",mean(a,4));
    printf("задача 2\n");
    printf("0x%X \n",rightrot(1,1));

    printf("задача 4\n");
    printf("%d \n",(ABS(-5)));
    printf("%d \n",(ABS(-8 +3)));
    printf("%d \n",(ABS(5)));



}
// фирстов 29 7 17 25