# Philosophers

A multithreaded C implementation of the **Dining Philosophers** problem using POSIX threads (`pthread_mutex_t` and `pthread_cond_t`), extended with configurable **FIFO** and **EDF (Earliest Deadline First)** priority-queue scheduling and per-fork cooldowns.

## Quickstart

```bash
make
./philosophers 5 1000 60 60 60 2 10 edf
```

Usage:
```bash
./philosophers <nb_philos> <time_to_die> <time_to_eat> <time_to_sleep> <time_to_think> <meals_required> <fork_cooldown> <scheduler>
```

---

## Description

### Overview
This project implements the classic **Dining Philosophers** problem, in which multiple philosophers sit together at a round table and need to share a limited number of forks in order to eat and avoid starving. Each philosopher follows the same routine: **eat -> sleep -> think**.

```bash
 % ./philosophers 2 1000 60 60 60 2 10 edf
0 2 has taken a fork
0 2 has taken a fork
0 2 is eating
60 2 is sleeping
71 1 has taken a fork
71 1 has taken a fork
71 1 is eating
120 2 is thinking
131 1 is sleeping
180 2 has taken a fork
180 2 has taken a fork
180 2 is eating
191 1 is thinking
240 2 is sleeping
251 1 has taken a fork
251 1 has taken a fork
251 1 is eating
300 2 is thinking
311 1 is sleeping

# Each log entry follows the same format: <timestamp (ms)> <philosopher id> <message>
# Example: <200> <1> <has taken a fork>
```

In order to eat, a philosopher needs two forks, which are situated between each pair. This means that each philosopher has a fork to their left and right, and that the number of forks is equivalent to the number of philosophers. Eating, sleeping, and thinking all take a certain amount of time, and if too much time passes before a philosopher starts eating again, they starve and the simulation ends.

The idea is simple, but there are multiple problems to take into account. For example, what happens if every philosopher picks up the fork to their left? In this case, each of them would then attempt to pick up the fork to their right, only to be forced to wait, as it is already taken by their neighbour. In this case, each of them will wait for the necessary fork to be available and they will all starve. This is called a **deadlock**, and it is not the only obstacle standing in the way of mastering concurrent algorithm design.

To solve this problem, we need to make multiple threads work together without them being able to communicate with each other. The solution is imposing rules that each thread must follow, and creating shared resources (mutexes) that each of them must reserve before being allowed to continue. If the necessary resource is already reserved by another thread, they must wait until it is freed first.


### Blocking Cases
That said, as with everything else in life, it is not actually that simple. In order to prevent deadlocks, detect when a philosopher has starved, or check if they've all met the meal requirement, we need a monitor thread that oversees each philosopher and keeps track of who's doing what. Using this, we can properly manage each blocking case.

#### Deadlock prevention
As mentioned previously, a deadlock happens when all philosophers hold their own fork, which leads to none of them being able to eat. For example:

```bash
philosopher 1 --- fork 1 --- philosopher 2 --- fork 2 --- (back to philosopher 1)

Philosopher 1 takes fork 1
Philosopher 2 takes fork 2
# Neither of them can do anything from here, so they both starve
```

In order to prevent deadlocks, we can make all philosophers follow a simple rule: pick up the fork with the lower ID number first.

This may not seem like it would change anything, but let's try that same example again using this rule.

```bash
philosopher 1 --- fork 1 --- philosopher 2 --- fork 2 --- (back to philosopher 1)

Philosopher 1 takes fork 1
Philosopher 2 tries to take fork 1, but it is already taken  # It must wait
Philosopher 1 takes fork 2
Philosopher 1 finishes eating and releases the forks
Philosopher 2 takes fork 1
Philosopher 2 takes fork 2
```

We can see that using this simple rule, deadlocks are no longer possible.

#### Starvation prevention
There is not much we can do to completely prevent starvation, since philosophers are not allowed to communicate with each other. In the **edf** schedule mode, philosophers with an earlier deadline have priority over the forks, which helps keep tighter schedules alive without any direct thread-to-thread coordination.

#### Cooldown handling
After a philosopher finishes eating, they release the forks so that they can be used by another philosopher. However, before a fork can be picked up by someone else, a configurable cooldown period must pass. A philosopher cannot pick up a fork before this cooldown time has elapsed.

Implementing this feature was surprisingly straightforward. Whenever a philosopher finishes eating and releases the forks, we calculate the timestamp at which the fork will next be available (`current_time + cooldown_time`) and store it in the fork structure. This way, the next philosopher can wait until `current_time >= available_time`, then freely pick up the fork.

#### Precise starvation detection
If a philosopher starves, the simulation should stop within 10ms of it happening. To ensure starvations are detected in time, a monitor thread runs in the background and checks on all philosophers every 500 microseconds (0.5 milliseconds).

The monitor calculates the amount of time that has passed since each philosopher last started eating, and if that amount exceeds `time_to_die`, it forces every philosopher to stop. Since we run this check every 0.5 milliseconds, starvation is detected well within the 10ms window.

#### Log serialization
Philosophers have 4 actions they can perform: take a fork, eat, sleep, and think. Whenever they carry out an action, they print a message to standard output containing the timestamp in milliseconds, their ID, and which action they performed.

In order for each philosopher to tell the time, we call `gettimeofday()` at the beginning and store the result inside a structure that every philosopher has access to. They can then call `gettimeofday()` themselves, and by comparing that value with the start timestamp (`current_time - start_time`), convert the result to milliseconds and output a consistent log entry.


### Thread Synchronization
There are two threading primitives that are essential for managing concurrent threads: `pthread_mutex_t` and `pthread_cond_t`. Each plays a vital role in preventing threads from interfering with each other.

#### Mutexes
A mutex, or mutual exclusion lock, prevents two threads from accessing a resource at the same time. Only one thread can lock a mutex at a time, and any other thread that attempts to lock it while it is already in use will be forced to wait. This prevents two threads from reading and writing the same data simultaneously, avoiding race conditions.

#### Conditions
A condition variable works alongside a mutex and solves a different problem. A mutex can tell a thread to wait until a resource is free, but it cannot tell a thread to wait until a condition is true. For example, a philosopher needs to wait until the fork is free, they are at the front of the reservation queue, AND the fork's cooldown has expired. A condition variable allows a thread to sleep and release its mutex atomically until it receives a signal or broadcast from another thread, at which point it wakes up and rechecks.

#### Implementation
Each philosopher owns one fork object, and each fork contains:
- a `pthread_mutex_t`,
- a `pthread_cond_t`,
- an `owner_id` and `available_time`,
- and a reservation priority queue (min-heap).

To pick up a fork, a philosopher first pushes a request into that fork's queue, then waits until three conditions are true at the same time: the philosopher is at the top of the queue, the fork has no owner, and the cooldown time has elapsed. It can only take the fork when all of these are true.

The queue ordering depends on the selected scheduler: **fifo** uses arrival order, while **edf** uses earliest deadline first (`last_meal + time_to_die`).

Global shared state is split across dedicated mutexes:
- `table->printer` serializes all log output,
- `table->race_lock` protects `ongoing` and the global arrival counter,
- Each `philo->race_lock` protects that philosopher's `last_meal` and `nb_meals`.

This means the monitor can read philosopher state safely, philosophers can update their own stats safely, and logs remain non-interleaved.

Startup and shutdown are synchronized too:
- a `start_barrier` mutex acts as a barrier so all worker threads and the monitor start from the same timestamp,
- when starvation or completion is detected, `stop_simulation` sets `ongoing = 0` and broadcasts on every fork condition variable,
- waiting philosophers wake up, re-check conditions, see the stop flag, and exit cleanly.

##### Example
Without these systems in place, two philosophers might both try to print a log message at the same time, which could look something like this:

```bash
200 1 has t201 2 is sleken a forkeping   # Both outputs end up on the same line
```

By making both of them lock the `table->printer` mutex before printing, and unlocking it after, we make sure this cannot occur.

```bash
200 1 has taken a fork            # 1 locks printer mutex first, 2 is forced to wait
201 2 is sleeping                 # Once 1 has finished printing, it unlocks the mutex. 2 can now lock it and continue
```

This same logic is applied to all variables that can be accessed or modified by multiple threads at the same time, preventing data races.


## Instructions

### Running the Program
Compile the program from the project root:

```bash
make
```

This builds the **philosophers** executable, which can be run using:

```bash
./philosophers <nb_philos> <time_to_die> <time_to_eat> <time_to_sleep> <time_to_think> <meals_required> <fork_cooldown> <scheduler>
```

Argument constraints:
- `nb_philos` must be an integer between 1 and 200
- All **time** arguments must be non-negative integers, measured in milliseconds
- `meals_required` must be a non-negative integer
- `scheduler` must be either **fifo** or **edf**

Example:

```bash
./philosophers 5 1000 60 60 60 2 10 edf
```

This launches 5 philosophers with a 1000ms starvation threshold, 60ms eat/sleep/think durations, a requirement of 2 meals per philosopher, a 10ms fork cooldown, and EDF scheduling.


### Memory and Thread Errors
To check for memory leaks or conditional jumps, run the program with `valgrind`:

```bash
valgrind ./philosophers 5 1000 60 60 60 2 10 fifo
```

You can also run it with `helgrind` to check for data races and locking errors:

```bash
valgrind --tool=helgrind ./philosophers 2 1000 60 60 60 2 10 fifo
```


## Resources
- [Dining philosophers problem — Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [Deadlock — Wikipedia](https://en.wikipedia.org/wiki/Deadlock_(computer_science))


## AI
AI was used to get personalized explanations on the concurrency concepts introduced in this project, such as thread condition variables and broadcasting, and also helped with implementing the priority queue system.
