
#include<stdio.h>
#include<stdlib.h>

#if defined (BB_AR)
int main(int argc, char **argv)
{
//  copyFile();
#if defined (BB_CP_MV)
  int src, dst;
  src = rand() % 100;
  dst = rand() % 200;

#if defined (BB_AR)
  printf("Copy readSize bytes between two file descriptors");
#endif
#endif  
  return 0;
}