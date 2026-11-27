#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int global_init = 100;
int global_uninit;

int main(void){

    static int local_static = 50;

    int local = 10;
    int *heap = malloc(sizeof(int));

    *heap = 200;

    printf("PID: %d\n", getpid());

    printf("main           %p\n", (void *)main);
    printf("global_init:   %p\n", (void *)&global_init);
    printf("global_uninit: %p\n", (void *)&global_uninit);
    printf("local_static:  %p\n", (void *)&local_static);
    printf("local:         %p\n", (void *)&local);
    printf("heap:          %p\n", (void *)heap);

    getchar();

    free(heap);

    return 0;
}
