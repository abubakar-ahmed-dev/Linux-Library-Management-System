#include "sync.h"
#include <stdio.h>

// Define the global synchronization variables
pthread_mutex_t reader_count_mutex;
sem_t writer_lock;
int reader_count = 0;

int get_reader_count(){
    return reader_count;
}

// Initialize synchronization primitives
void initialize_sync() {
    pthread_mutex_init(&reader_count_mutex, NULL);
    sem_init(&writer_lock, 0, 1); // Binary semaphore: initialized to 1 (available)
}

// Reader enters (starts reading)
void reader_enter() {
    pthread_mutex_lock(&reader_count_mutex);

    reader_count++;
    if (reader_count == 1) {
        // First reader locks the writer lock
        sem_wait(&writer_lock);
    }

    pthread_mutex_unlock(&reader_count_mutex);
}

// Reader exits (finishes reading)
void reader_exit() {
    pthread_mutex_lock(&reader_count_mutex);

    reader_count--;
    if (reader_count == 0) {
        // Last reader releases the writer lock
        sem_post(&writer_lock);
    }

    pthread_mutex_unlock(&reader_count_mutex);
}

// Writer enters (starts writing)
void writer_enter() {
    sem_wait(&writer_lock); // Wait until no readers are reading
}

// Writer exits (finishes writing)
void writer_exit() {
    sem_post(&writer_lock); // Release the lock for others
}

// Destroy synchronization primitives (to be called on program exit)
void destroy_sync() {
    pthread_mutex_destroy(&reader_count_mutex);
    sem_destroy(&writer_lock);
}
