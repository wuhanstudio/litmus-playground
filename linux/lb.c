#include <pthread.h>
#include <stdio.h>
#include <assert.h>
 
volatile int x, y, tmp1, tmp2, flag;
 
void *t0 (void *arg)
{
  while (!flag) { }

  tmp1 = x;
  y = 1;

  return 0;
}

void *t1 (void *arg)
{
  while (!flag) { }

  tmp2 = y;
  x = 1;

  return 0;
}
 
int main (void)
{
  while (1) {
    int res;
    pthread_t thread0, thread1;
    x = y = tmp1 = tmp2 = flag = 0;

    res = pthread_create (&thread0, NULL, t0, NULL);
    assert (res==0);

    res = pthread_create (&thread1, NULL, t1, NULL);
    assert (res==0);

    flag = 1;

    res = pthread_join (thread1, NULL);
    assert (res==0);

    res = pthread_join (thread0, NULL);
    assert (res==0);

    printf ("%d %d\n", tmp1, tmp2);
    if (tmp1==1 && tmp2==1) break;
    if (tmp1==0 && tmp2==0) break;
  }

  return 0;
}
