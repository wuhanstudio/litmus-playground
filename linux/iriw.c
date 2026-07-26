#include <pthread.h>
#include <stdio.h>
#include <stdatomic.h>

atomic_int x = 0;
atomic_int y = 0;

volatile int r1, r2, r3, r4;
volatile int start = 0;

void *writer0(void *arg)
{
    while (!start) { }

    atomic_store_explicit(&x, 1, memory_order_relaxed);
    return NULL;
}

void *writer1(void *arg)
{
    while (!start) { }

    atomic_store_explicit(&y, 1, memory_order_relaxed);
    return NULL;
}

void *reader0(void *arg)
{
    while (!start) { }

    r1 = atomic_load_explicit(&x, memory_order_relaxed);
    r2 = atomic_load_explicit(&y, memory_order_relaxed);
    return NULL;
}

void *reader1(void *arg)
{
    while (!start) { }

    r3 = atomic_load_explicit(&y, memory_order_relaxed);
    r4 = atomic_load_explicit(&x, memory_order_relaxed);
    return NULL;
}

int main(void)
{
    while (1)
    {
        start = 0;
        r1 = r2 = r3 = r4 = -1;
        x = y = 0;

        pthread_t t0, t1, t2, t3;
    
        pthread_create(&t0, NULL, writer0, NULL);
        pthread_create(&t1, NULL, writer1, NULL);
        pthread_create(&t2, NULL, reader0, NULL);
        pthread_create(&t3, NULL, reader1, NULL);
    
        start = 1;
    
        pthread_join(t0, NULL);
        pthread_join(t1, NULL);
        pthread_join(t2, NULL);
        pthread_join(t3, NULL);
    
        printf("r1=%d r2=%d r3=%d r4=%d\n", r1, r2, r3, r4);
    
        if (r1 == 1 && r2 == 0 &&
            r3 == 1 && r4 == 0)
        {
            printf("IRIW outcome observed!\n");
            break;
        }
    }
    
    return 0;
}