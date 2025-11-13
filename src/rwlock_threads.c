#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define DEFAULT_SIZE 10
#define DEFAULT_READERS 3
#define DEFAULT_WRITERS 2
#define DEFAULT_RUNTIME 5

int *array;
int array_size;
pthread_rwlock_t rwlock;

void* writer(void* arg) {
    int id = *(int*)arg;
    while(1) {
        int idx = rand() % array_size;
        int val = rand() % 100;
        pthread_rwlock_wrlock(&rwlock);
        array[idx] = val;
        pthread_rwlock_unlock(&rwlock);
        usleep(100000);
    }
    return NULL;
}

void* reader(void* arg) {
    int id = *(int*)arg;
    while(1) {
        int idx = rand() % array_size;
        pthread_rwlock_rdlock(&rwlock);
        int vals[3];
        for(int i=0;i<3;i++){
            vals[i] = array[(idx+i)%array_size];
        }
        pthread_rwlock_unlock(&rwlock);
        usleep(150000);
    }
    return NULL;
}

void* monitor(void* arg) {
    while(1) {
        pthread_rwlock_rdlock(&rwlock);
        for(int i=0;i<array_size;i++)
            printf("%d ", array[i]);
        printf("\n");
        pthread_rwlock_unlock(&rwlock);
        sleep(1);
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    srand(time(NULL));
    array_size = (argc>1)?atoi(argv[1]):DEFAULT_SIZE;
    int readers_count = (argc>2)?atoi(argv[2]):DEFAULT_READERS;
    int writers_count = (argc>3)?atoi(argv[3]):DEFAULT_WRITERS;
    int runtime = (argc>4)?atoi(argv[4]):DEFAULT_RUNTIME;

    array = malloc(sizeof(int)*array_size);
    for(int i=0;i<array_size;i++) array[i]=0;

    pthread_rwlock_init(&rwlock, NULL);

    pthread_t* readers = malloc(sizeof(pthread_t)*readers_count);
    pthread_t* writers = malloc(sizeof(pthread_t)*writers_count);
    pthread_t mon;

    int* ids = malloc(sizeof(int)*(readers_count>writers_count?readers_count:writers_count));

    for(int i=0;i<writers_count;i++){
        ids[i]=i;
        pthread_create(&writers[i], NULL, writer, &ids[i]);
    }

    for(int i=0;i<readers_count;i++){
        ids[i]=i;
        pthread_create(&readers[i], NULL, reader, &ids[i]);
    }

    pthread_create(&mon, NULL, monitor, NULL);

    sleep(runtime);

    for(int i=0;i<writers_count;i++)
        pthread_cancel(writers[i]);
    for(int i=0;i<readers_count;i++)
        pthread_cancel(readers[i]);
    pthread_cancel(mon);

    for(int i=0;i<writers_count;i++)
        pthread_join(writers[i], NULL);
    for(int i=0;i<readers_count;i++)
        pthread_join(readers[i], NULL);
    pthread_join(mon, NULL);

    free(array);
    free(readers);
    free(writers);
    free(ids);
    pthread_rwlock_destroy(&rwlock);

    return 0;
}
