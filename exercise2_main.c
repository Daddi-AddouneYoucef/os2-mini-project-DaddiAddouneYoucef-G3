#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

// Game indices
#define GAME_FOOTBALL  0
#define GAME_SUPERMARIO 1
#define GAME_NFS       2

// Maximum simultaneous players per game
#define MAX_FOOTBALL  4
#define MAX_SUPERMARIO 2
#define MAX_NFS       1

// Number of threads per game
#define NUM_FOOTBALL   8
#define NUM_SUPERMARIO 4
#define NUM_NFS        4
#define TOTAL_THREADS (NUM_FOOTBALL + NUM_SUPERMARIO + NUM_NFS)

// Shared variables
static int active_game = -1;          // -1 = none, 0=Football, 1=SM, 2=NFS
static int count[3] = {0};            // current players per game
static sem_t mutex;                   // binary semaphore to protect active_game & counts
static sem_t cap[3];                  // capacity semaphores (max players per game)
static sem_t console_free;            // signalled when a game becomes empty

// Forward declarations
void enter_F_game(void);
void quit_F_game(void);
void enter_SM_game(void);
void quit_SM_game(void);
void enter_NFS_game(void);
void quit_NFS_game(void);

// Generic enter function
static void enter_game(int game, int max_players) {
    sem_wait(&mutex);
    while (active_game != game && active_game != -1) {
        sem_post(&mutex);
        sem_wait(&console_free);
        sem_wait(&mutex);
    }
    // Now either active_game == game or active_game == -1
    if (active_game == -1) {
        active_game = game;
    }
    sem_post(&mutex);

    // Wait for a free capacity slot
    sem_wait(&cap[game]);

    // Update count under mutex
    sem_wait(&mutex);
    count[game]++;
    int current = count[game];
    sem_post(&mutex);

    // Print entering message
    const char* names[] = {"Football", "Super Mario", "Need for Speed"};
    printf("%s player is playing. Current players: %d\n", names[game], current);
}

// Generic quit function
static void quit_game(int game) {
    sem_wait(&mutex);
    count[game]--;
    int current = count[game];
    const char* names[] = {"Football", "Super Mario", "Need for Speed"};
    printf("%s player is leaving. Current players: %d\n", names[game], current);
    if (current == 0) {
        active_game = -1;
        for (int i = 0; i < TOTAL_THREADS; i++)
            sem_post(&console_free);  // wake all waiting threads so each can re-check
    }
    sem_post(&mutex);
    sem_post(&cap[game]);  // release capacity slot
}

// Public interfaces
void enter_F_game()   { enter_game(GAME_FOOTBALL, MAX_FOOTBALL); }
void quit_F_game()    { quit_game(GAME_FOOTBALL); }
void enter_SM_game()  { enter_game(GAME_SUPERMARIO, MAX_SUPERMARIO); }
void quit_SM_game()   { quit_game(GAME_SUPERMARIO); }
void enter_NFS_game() { enter_game(GAME_NFS, MAX_NFS); }
void quit_NFS_game()  { quit_game(GAME_NFS); }

// Thread routines
void* football_player(void* arg) {
    int id = *(int*)arg;
    free(arg);
    printf("Football player %d wants to play\n", id);
    enter_F_game();
    sleep(rand() % 3 + 1);   // play for 1-3 seconds
    quit_F_game();
    printf("Football player %d finished\n", id);
    return NULL;
}

void* supermario_player(void* arg) {
    int id = *(int*)arg;
    free(arg);
    printf("Super Mario player %d wants to play\n", id);
    enter_SM_game();
    sleep(rand() % 3 + 1);
    quit_SM_game();
    printf("Super Mario player %d finished\n", id);
    return NULL;
}

void* nfs_player(void* arg) {
    int id = *(int*)arg;
    free(arg);
    printf("Need for Speed player %d wants to play\n", id);
    enter_NFS_game();
    sleep(rand() % 3 + 1);
    quit_NFS_game();
    printf("Need for Speed player %d finished\n", id);
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t threads[TOTAL_THREADS];
    int idx = 0;

    // Initialize semaphores
    sem_init(&mutex, 0, 1);
    sem_init(&cap[GAME_FOOTBALL], 0, MAX_FOOTBALL);
    sem_init(&cap[GAME_SUPERMARIO], 0, MAX_SUPERMARIO);
    sem_init(&cap[GAME_NFS], 0, MAX_NFS);
    sem_init(&console_free, 0, 0);   // initially no free console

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

    // Destroy semaphores
    sem_destroy(&mutex);
    sem_destroy(&cap[GAME_FOOTBALL]);
    sem_destroy(&cap[GAME_SUPERMARIO]);
    sem_destroy(&cap[GAME_NFS]);
    sem_destroy(&console_free);

    return 0;
}