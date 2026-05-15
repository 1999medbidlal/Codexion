*This project has been created as part of the 42 curriculum by mbidlal*

# Description:

Codexion is a concurrency project designed to simulate a development environment where multiple coders (represented by threads) compete for limited resources called dongles. The project explores fundamental synchronization challenges, resource management, and scheduling policies like FIFO (First-In-First-Out) and EDF (Earliest Deadline First).  The goal is to ensure that coders can compile, debug, and refactor without falling into deadlocks, data races, or burning out due to resource starvation. 

# Instructions

   **1 - Compilation**

The project must be compiled using ```make```. The Makefile uses the following flags to ensure strict compliance with C89 standards:

``` 
gcc -Wall -Wextra -Werror -pthread 
```
```make```

   This command will compile all source files and generate the executable codexion.

```make clean```
   To remove object files:

```make fclean```
   To remove object files and the executable

```make re```
   To recompile the project from scratch:

**2-Execution**

To run the simulation, use the following syntax:
```
./codexion <nb_coders> <burnout> <compile> <debug> <refactor> <nb_compile> <cooldown> <scheduler>
```
*Example:*
```
./codexion 4 800 200 100 100 5 10 fifo
```

# Resources

- **Multithreading in C :**
https://www.geeksforgeeks.org/c/multithreading-in-c/

- **The Difference Between Process and Thread :**
https://www.youtube.com/watch?v=v8AgQ0xhM6I

- **list of youtube for threads and mutex :**
https://www.youtube.com/watch?v=0sVGnxg6Z3k

- **CPU scheduling :**
https://www.youtube.com/watch?v=v8AgQ0xhM6I

- **AI Usage :** 
AI was used to assist in structuring the project documentation and brainstorming the priority queue logic for the EDF scheduler.

# Blocking cases handled
In this project, we proactively handle the following scenarios to ensure a smooth simulation:

- **Deadlock Prevention:** Deadlock can occur only if all 4 condition the Coffman’s 
are true at the same time:
    1.  Mutual Exclusion:
    2.  Hold and Wait
    3.  No Preemption
    4.  Circular Wait

  We break the (Circular Wait):
  Odd/Even Strategy: Instead of everyone picking the left resource first (which creates a circle), we differentiate between coders.
  Even-indexed coders pick their left dongle first, then their right.
  Odd-indexed coders pick their right dongle first, then their left.

- **Data Races:**  is a type of concurrency bug that occurs when two or more threads access the same memory location simultaneously, at least one of those accesses is a write, and there is no synchronization mechanism (like a mutex) to order these accesses
  we break that when All shared resources, including the simulation status (simulation_on) and global counters, are protected using a shared mutex (share_mutex) and you must ensure mutual exclusion, meaning only one thread can access the critical section at a time

- **Starvation:** By implementing FIFO and EDF schedulers using a priority queue, we ensure that every coder eventually gets access to the dongles, preventing any single thread from being blocked indefinitely.

# Thread synchronization mechanisms
- **pthread_mutex_t:** Used to enforce Mutual Exclusion. Each dongle has its own lock, and there's a specific lock for logging to prevent message interleaving.

- **pthread_cond_t:** Used to handle the Wait and Signal mechanism. Threads wait on a condition variable when a dongle is taken or when they are in a "cooldown" period, and are signaled when the resource becomes available.

- **usleep & gettimeofday:** Used for precise timing and simulating the duration of compiling, debugging, and refactoring tasks.
