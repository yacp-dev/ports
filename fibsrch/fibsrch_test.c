#include <stdio.h>
#include "fibsrch.h"

int main(int argc, char **argv)
{
int data[]={1, 4, 5, 7, 9, 11, 13, 16, 18, 20, 25, 27, 30, 32, 33, 36, 39, 41, 44, 47, 51, 53, 55};
int i, x, n;

  x=30; n=sizeof(data)/sizeof(int);
  i=fibsrch(data, n, x);
  if(i>=0)
    printf("%d found at index %d\n", x, i);
  else
    printf("%d was not found\n", x);
}
