
#include<stdio.h>
#include<stdlib.h>

#ifdef CONFIG_FEATURE_LS_RECURSIVE
void dfree(int **arr)
{
  int i = 1;
  int *cur;

  cur = arr[0]; // is no longer the head

  while(i < 5) {
    free(cur);
    cur = arr[i++];
  }
}
#endif

void showdirs(int **arr)
{
  for (int i = 0; i < 5; ++i) {
    printf("\n%d", *arr[i]);
  }
  
#ifdef CONFIG_FEATURE_LS_RECURSIVE
  dfree(arr); //ERROR
#endif
}

#ifdef CONFIG_FEATURE_LS_SORTFILES
void sort(int **arr, int size)
{
  int **temp;
  int i, j;

  if (arr == NULL || size < 1)
    return;

  for(i=0;i<size;i++) {
    for(j=i;j<size;j++) {
      if(*arr[i] > *arr[j]) {
        temp=*arr[i];
        *arr[i]=*arr[j];
        *arr[j]=temp;
      }
    }
  }
}
#endif

void setArr(int **num, int index)
{
  int *i = malloc(sizeof(int));
  *i = rand() % 11;
  num[index] = i;
}

int main(int argc, char **argv)
{
  int size = 5;
  int *arr[size];

  for (int i = 0; i < size; i++) {
    setArr(arr, i);
  }

  if (rand() % 2) {
#ifdef CONFIG_FEATURE_LS_SORTFILES
    sort(arr, size);
#endif
    showdirs(arr);
  }
  return 0;
}