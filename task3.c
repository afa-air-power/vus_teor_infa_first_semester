#include <stdlib.h>
//
// Created by afa on 03.09.2026.
//
void clac( double &sum,  int &len,  double &min, double epsilon, double x)
{
    min = x*x/(2*3*4);
    while (abs(min)>epsilon )
    {
        len++;
        sum+=min;
        min=-min*x*x/((2*len+3)*(2*len+4));

    }

}
int main()
{

}