#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t service_queue, reader_count_me, resource;
int reader_counter =0, shared_data =0;
