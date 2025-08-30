#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define PRODUCE_COUNT 10

int buffer[BUFFER_SIZE];
int in = 0, out = 0;

pthread_mutex_t mutex;
sem_t empty;
sem_t full;

int produce_item() {
    return rand() % 100;
}

void consume_item(int item) {
    printf("Consumer consumed: %d\n", item);
}

// Thread producer
void* producer(void* arg) {
    for (int i = 0; i < PRODUCE_COUNT; i++) {
        int item = produce_item();
        sem_wait(&empty);                 // Tunggu slot kosong
        pthread_mutex_lock(&mutex);      // Kunci buffer

        buffer[in] = item;
        printf("Producer produced: %d\n", item);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);    // Lepas kunci
        sem_post(&full);                 // Tambah item yang tersedia

        sleep(1);  // Simulasi delay
    }
    return NULL;
}

// Thread consumer
void* consumer(void* arg) {
    for (int i = 0; i < PRODUCE_COUNT; i++) {
        sem_wait(&full);                 // Tunggu item tersedia
        pthread_mutex_lock(&mutex);     // Kunci buffer

        int item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);   // Lepas kunci
        sem_post(&empty);               // Tambah slot kosong

        consume_item(item);
        sleep(2);  // Simulasi delay
    }
    return NULL;
}

int main() {
    pthread_t producer_thread, consumer_thread;

    // Inisialisasi
    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    // Buat thread
    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    // Tunggu thread selesai
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    // Hancurkan mutex dan semaphore
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}
