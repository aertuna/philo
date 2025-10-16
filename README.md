# 🧠 Philosophers (philo)

This project is an implementation of the **Dining Philosophers Problem**, one of the most classic examples of synchronization and multithreading in computer science.  
It demonstrates the use of **POSIX threads (pthreads)** and **mutex locks** to manage concurrent access to shared resources (forks) among philosophers seated around a table.

---

## 📘 Table of Contents
- [Overview](#overview)
- [Philosophers Problem](#philosophers-problem)
- [Project Structure](#project-structure)
- [Usage](#usage)
- [Program Behavior](#program-behavior)
- [Implementation Details](#implementation-details)
- [Example Output](#example-output)
- [License](#license)

---

## 🧩 Overview

In the **Dining Philosophers Problem**, a certain number of philosophers sit around a circular table.  
Each philosopher alternates between **thinking**, **eating**, and **sleeping**.  
To eat, a philosopher needs to pick up **two forks** — one on the left and one on the right.  
Since the forks are shared, proper synchronization is required to avoid:
- **Deadlocks** (where no philosopher can continue)
- **Race conditions** (corrupted state or timing errors)
- **Starvation** (some philosophers never get to eat)

This implementation ensures that all philosophers behave correctly using **mutex-based synchronization**.

---

## 🧠 Philosophers Problem

The program accepts 5 or 6 arguments:

./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]

markdown
Kodu kopyala

### Parameters:
1. **number_of_philosophers** – Total number of philosophers (and forks).
2. **time_to_die** – Maximum time (in ms) a philosopher can go without eating before dying.
3. **time_to_eat** – Time (in ms) it takes for a philosopher to finish eating.
4. **time_to_sleep** – Time (in ms) a philosopher spends sleeping.
5. *(Optional)* **number_of_times_each_philosopher_must_eat** – If provided, simulation stops when all philosophers have eaten this number of times.

---

## 📁 Project Structure

philo/
├── Makefile
├── philo.c # Entry point & main loop
├── philo.h # Data structures & function prototypes
├── init.c # Initialization of philosophers and resources
├── philo_move.c # Philosophers' actions (eat, sleep, think)
├── utils.c # Helper functions (time, printing, etc.)
├── utils2.c # Additional helpers (input handling, etc.)
├── input_check.c # Argument validation and error handling
└── philos.png # (Optional) Diagram or visual explanation

yaml
Kodu kopyala

---

## ⚙️ Usage

### 1️⃣ Compile
Run the following command to compile:

bash
make
2️⃣ Run
Example with 5 philosophers:

bash
Kodu kopyala
./philo 5 800 200 200
Example with must-eat limit:

bash
Kodu kopyala
./philo 5 800 200 200 7
3️⃣ Clean Up
bash
Kodu kopyala
make clean     # remove object files
make fclean    # remove object files and binary
make re        # recompile everything
🔄 Program Behavior
Each philosopher is represented by a thread.

Each fork is a mutex.

The simulation starts simultaneously for all philosophers.

Each philosopher:

Thinks

Picks up two forks (mutex locks)

Eats (updates last_meal timestamp)

Puts down forks

Sleeps

The program stops when:

A philosopher dies (fails to eat before time_to_die), or

All philosophers have eaten the required number of times.

🔍 Implementation Details
Thread Management:
Threads are created in initialize() (init.c) using pthread_create.
Each philosopher runs its own routine (philo_routine() in philo.c).

Synchronization:
Forks are protected using pthread_mutex_t.
A global mutex (dead_lock) ensures that output messages and death checks are thread-safe.

Time Handling:
Uses gettimeofday() to measure elapsed time in milliseconds.

Error Handling:
Input validation ensures correct number of arguments and positive integer values (input_check.c).

Termination Conditions:
The program monitors both death detection and satisfaction completion within an infinite loop until one condition is met.

🧾 Example Output
csharp
Kodu kopyala
0 1 is thinking.
0 2 is thinking.
10 1 has taken a fork.
12 1 has taken a fork.
13 1 is eating.
215 1 is sleeping.
416 1 is thinking.
420 3 has taken a fork.
421 3 has taken a fork.
422 3 is eating.
...
1000 4 died.
