#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_FOOTBALL  8
#define NUM_SUPERMARIO 4
#define NUM_NFS       4
#define TOTAL_THREADS (NUM_FOOTBALL + NUM_SUPERMARIO + NUM_NFS)

// Thread functions
void* football_player(void* arg) {
    int id = *(int*)arg;
    free(arg);
    printf("Football player %d is waiting to play\n", id);
    sleep(rand() % 3 + 1);  // 1-3 seconds
    printf("Football player %d is done playing\n", id);
    return NULL;
}

void* supermario_player(void* arg) {
    int id = *(int*)arg;
    free(arg);
    printf("Super Mario player %d is waiting to play\n", id);
    sleep(rand() % 3 + 1);
    printf("Super Mario player %d is done playing\n", id);
    return NULL;
}

void* nfs_player(void* arg) {
    int id = *(int*)arg;
    free(arg);
    printf("Need for Speed player %d is waiting to play\n", id);
    sleep(rand() % 3 + 1);
    printf("Need for Speed player %d is done playing\n", id);
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t threads[TOTAL_THREADS];
    int idx = 0;

    // Create 8 Football players
    for (int i = 0; i < NUM_FOOTBALL; i++) {
        int* id = malloc(sizeof(int));
        *id = i;
        pthread_create(&threads[idx++], NULL, football_player, id);
    }
    // Create 4 Super Mario players
    for (int i = 0; i < NUM_SUPERMARIO; i++) {
        int* id = malloc(sizeof(int));
        *id = i;
        pthread_create(&threads[idx++], NULL, supermario_player, id);
    }
    // Create 4 Need for Speed players
    for (int i = 0; i < NUM_NFS; i++) {
        int* id = malloc(sizeof(int));
        *id = i;
        pthread_create(&threads[idx++], NULL, nfs_player, id);
    }

    // Join all threads
    for (int i = 0; i < TOTAL_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}