# Threading Exercises in C


# Exercise 1

In the first exercise, I created a simple multithreading simulation with three different games:

- Football
- Super Mario
- Need for Speed

Each player is represented by a thread.

At the beginning of the program, I defined the number of players using constants like `NUM_FOOTBALL`, `NUM_SUPERMARIO`, and `NUM_NFS`.

Then, in the `main()` function, I created all the threads using `pthread_create()`.  
Each thread executes one of the player functions:

- `football_player()`
- `supermario_player()`
- `nfs_player()`

Inside these functions, the player prints a message, waits for a random amount of time using `sleep()`, then prints another message when finished.

I also used `pthread_join()` at the end of the program so the main thread waits until all player threads finish execution.

This exercise helped me understand:

- how threads are created
- how multiple threads run concurrently
- how thread functions work
- basic thread management with `pthread`

---

# Exercise 2

In the second exercise, I added synchronization using semaphores.

The main idea was to control access to a shared console with the following rules:

- only one type of game can play at the same time
- each game has a maximum number of players

For synchronization, I used several semaphores:

- `mutex`
- `cap[]`
- `console_free`

The `mutex` semaphore protects shared variables like `active_game` and `count[]`.

The `cap[]` semaphores limit the number of simultaneous players for each game.

The `console_free` semaphore is used to make waiting threads sleep until the console becomes available.

I implemented the synchronization logic inside:

- `enter_game()`
- `quit_game()`

The `enter_game()` function checks whether another game is currently active.  
If the console is busy, the thread waits until it becomes free.

The `quit_game()` function decreases the number of active players and releases the console when no players remain.

The player functions:

- `football_player()`
- `supermario_player()`
- `nfs_player()`

now use the synchronization functions before and after playing.

In the `main()` function, I initialized the semaphores using `sem_init()` and destroyed them at the end using `sem_destroy()`.