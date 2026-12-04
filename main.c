#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t service_queue, reader_count_me, resource;
int reader_counter =0, shared_data =0;

void* reader(void* arg){
    int id = *(int*)arg;
    sem_wait(&service_queue);
    sem_wait(&reader_count_me);
    reader_counter++;
    if(reader_counter==1) sem_wait(&resource);
    sem_post(&service_queue);
    sem_post(reader_count_me);

    printf("Reader %d is reading: %d\n",id,shared_data);
    sleep(2);
    sem_wait(&reader_count_me);
    reader_counter--;
    if(!reader_counter) sem_post(&resource);
    sem_post(&reader_count_me);
    return NULL;
}

void* writer(void* arg){
    int id = *(int*)arg;
    sem_wait(&service_queue);
    sem_wait(resource);
    sem_post(&service_queue);
    shared_data++;

    printf("Writer %d is writing: %d\n",id,shared_data);
    sleep(2);
    sem_post(&resource);
    return NULL;
}