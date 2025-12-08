#include <pthread.h>

typedef struct job {
    void (*func)(void*);
    void *arg;
    struct job *next;
} job_t;

int active_jobs = 0;
pthread_mutex_t job_done_mutex = PTHREAD_MUTEX_INITIALIZER;
job_t *job_queue = NULL;
pthread_mutex_t job_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t job_cond = PTHREAD_COND_INITIALIZER;

void *worker(void *arg) {
    (void)arg;

    while (1) {
        pthread_mutex_lock(&job_mutex);

        while (job_queue == NULL) {
            pthread_cond_wait(&job_cond, &job_mutex);
        }

        job_t *job = job_queue;
        job_queue = job->next;

        pthread_mutex_unlock(&job_mutex);

        job->func(job->arg);
        free(job);

        pthread_mutex_lock(&job_done_mutex);
        active_jobs--;
        pthread_mutex_unlock(&job_done_mutex);;
    }
}

void threadpool_init(int thread_count) {
    for (int i = 0; i < thread_count; i++) {
        pthread_t tid;
        pthread_create(&tid, NULL, worker, NULL);
        pthread_detach(tid);
    }
}


/* ---------------- Public API ---------------- */

void threadpool_add(void (*func)(void*), void *arg) {
    job_t *job = malloc(sizeof(job_t));
    job->func = func;
    job->arg = arg;
    job->next = NULL;

    pthread_mutex_lock(&job_done_mutex);
    active_jobs++;
    pthread_mutex_unlock(&job_done_mutex);

    pthread_mutex_lock(&job_mutex);

    job_t **p = &job_queue;
    while (*p) p = &(*p)->next;
    *p = job;

    pthread_cond_signal(&job_cond);
    pthread_mutex_unlock(&job_mutex);
}

