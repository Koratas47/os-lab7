#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

typedef struct {
    double a, b;
    int n;
    double* result;
    pthread_mutex_t* mutex;
} thread_data_t;

double f(double x) {
    return 4.0 - x*x;
}

void* integrate_part(void* arg) {
    thread_data_t* data = (thread_data_t*)arg;
    double sum = 0.0;
    double h = (data->b - data->a) / data->n;
    for(int i = 0; i < data->n; i++) {
        double x = data->a + i*h + h/2.0;
        sum += f(x);
    }
    sum *= h;

    pthread_mutex_lock(data->mutex);
    *(data->result) += sum;
    pthread_mutex_unlock(data->mutex);

    return NULL;
}

int main(int argc, char* argv[]) {
    if(argc != 5) {
        printf("Використання: %s <a> <b> <точність> <потоки>\n", argv[0]);
        return 1;
    }

    double a = atof(argv[1]);
    double b = atof(argv[2]);
    double eps = atof(argv[3]);
    int threads_count = atoi(argv[4]);

    int n = 1000;
    double I_n = 0.0, I_2n = 0.0;

    pthread_mutex_t mutex;
    pthread_mutex_init(&mutex, NULL);

    do {
        I_n = 0.0;
        pthread_t* threads = malloc(sizeof(pthread_t)*threads_count);
        thread_data_t* tdata = malloc(sizeof(thread_data_t)*threads_count);

        int seg = n / threads_count;

        for(int i = 0; i < threads_count; i++) {
            tdata[i].a = a + i*seg*(b-a)/n;
            tdata[i].b = tdata[i].a + seg*(b-a)/n;
            tdata[i].n = seg;
            tdata[i].result = &I_n;
            tdata[i].mutex = &mutex;
            pthread_create(&threads[i], NULL, integrate_part, &tdata[i]);
        }

        for(int i = 0; i < threads_count; i++)
            pthread_join(threads[i], NULL);

        free(threads);
        free(tdata);

        n *= 2;
        I_2n = I_n;
    } while(fabs(I_2n - I_n) > eps);

    pthread_mutex_destroy(&mutex);

    printf("Інтеграл від %.2f до %.2f = %.6f\n", a, b, I_2n);
    return 0;
}
