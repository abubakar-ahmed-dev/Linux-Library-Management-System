#ifndef SYNC_H
#define SYNC_H

#include <pthread.h>
#include <semaphore.h>

// Mutex to control access to reader count
extern pthread_mutex_t reader_count_mutex;

// Semaphore to control access to the book records (writer lock)
extern sem_t writer_lock;

// Reader count variable
extern int reader_count;

// Function prototypes for synchronization operations
void initialize_sync();
int get_reader_count();
void reader_enter();
void reader_exit();
void writer_enter();
void writer_exit();
void destroy_sync();

#endif // SYNC_H
