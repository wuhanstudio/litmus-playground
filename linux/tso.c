#include <pthread.h>
#include <stdio.h>
#include <assert.h>
#include <stdint.h>

volatile int A, B, flag, sync;
 
void *t0 (void *arg)
{
  while (!sync) { }

  A = 1;
  B = 1;
  flag = 1;

  return 0;
}

void *t1 (void *arg)
{
  while (!sync) { }

  while (flag==0) { }

  printf ("%d %d\n", A, B);

  return 0;
}

int main (void)
{
  while (1) {
    int res;
    pthread_t thread0, thread1;
    A = B = flag = sync = 0;

    res = pthread_create (&thread0, NULL, t0, NULL);
    assert (res==0);

    res = pthread_create (&thread1, NULL, t1, NULL);
    assert (res==0);

    sync = 1;

    res = pthread_join (thread0, NULL);
    assert (res==0);

    res = pthread_join (thread1, NULL);
    assert (res==0);
}

  return 0;
}
