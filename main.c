#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N_READERS  8
#define N_WRITERS  3

#define BLUE   "\033[34m"
#define YELLOW "\033[33m"
#define RESET  "\033[0m"

sem_t service_queue, reader_count_me, resource;
int reader_counter =0, shared_data =0;

void* reader(void* arg){
    int id = *(int*)arg;
    sem_wait(&service_queue);
    sem_wait(&reader_count_me);
    reader_counter++;
    if(reader_counter==1) sem_wait(&resource);
    sem_post(&service_queue);
    sem_post(&reader_count_me);

    printf(BLUE "Reader %d is reading: %d\n" RESET,id,shared_data);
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
    sem_wait(&resource);
    sem_post(&service_queue);
    shared_data++;

    printf(YELLOW "Writer %d is writing: %d\n" RESET,id,shared_data);
    sleep(2);
    sem_post(&resource);
    return NULL;
}

int main(void){

    pthread_t readers[N_READERS];
    pthread_t writers[N_WRITERS];
    int reader_ids[N_READERS], writer_ids[N_WRITERS];

    sem_init(&service_queue, 0, 1);
    sem_init(&reader_count_me, 0, 1);
    sem_init(&resource, 0, 1);

    for(int i=0; i<N_READERS; i++){
        reader_ids[i] = i+1;
        pthread_create(&readers[i], NULL, reader, &reader_ids[i]);
    }
    for(int j=0; j<N_WRITERS; j++){
        writer_ids[j] = j+1;
        pthread_create(&writers[j], NULL, writer, &writer_ids[j]);
    }
    for(int i=0; i<N_READERS; i++){
        pthread_join(readers[i], NULL);
    }
    for(int j=0; j<N_WRITERS; j++){
        pthread_join(writers[j], NULL);
    }

    sem_destroy(&service_queue);
    sem_destroy(&resource);
    sem_destroy(&reader_count_me);

    return 0;
}