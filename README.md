*This project has been created as part of the 42 curriculum by <alebarbo>.*

# Philosophers

## Description
**Philosophers** is a project designed to explore the basic concepts competition and data racing. The objective is to control access to limited resources by competing threads, and to achieve this the use of mutexes is employed.

We call each thread a *philosopher*, and each philosopher needs to compete for access to *forks*, which are secured by mutexes to avoid data racing. As the program runs, the philosophers try to acquire forks so they can eat, then sleep and think.

This cycle repeats until a philosopher dies of hunger, meaning it couldn't eat before the death timer ran out.

The total of forks is the same as the total of philosophers, and a philosopher needs at least 2 forks to start eating. Each philosopher has access to a fork on its left and a fork on its right. The death timer starts counting as each thread is created, and is reset when a philosophers starts eating.

An extra value can be added to stop the simulation after each philosopher as eaten at least **X** times. This does not overrule the death timer and philosphers could still die.

On the bonus part, all rules are the same, except all the forks are now available to all philosophers. Each philosopher is now represented by a separate proccess, and all forks are represented by a semaphore.

## Instructions
**Installation**
* Run **make** on the root folder of the project.
* For the *bonus* part, run **make bonus** on the root folder of the project.

**Execution**
* Run **philo** on the root folder of the project after installation.
* For the *bonus* part, run **philo_bonus** on the root folder of the project after installation.

The program accepts 5 arguments (in the following order), 4 mandatory and 1 optional:
1. *number_of_philosophers*: the number of philosophers and forks.
2. *time_to_die* (in miliseconds): if a philosopher has not started eating within *time_to_die* miliseconds since the start of their last meal or the start of the simulation, they die.
3. *time_to_eat* (in miliseconds): the time it takes for a philosopher to eat.
4. *time_to_sleep* (in miliseconds): the time a philosopher will spend sleeping.
5. *number_of_times_each_philosopher_must_eat* (optional): if all philosophers have eaten at least *number_of_times_each_philosopher_must_eat* times, the simulation stops. If not specified, the simulation stops when a philosopher dies.

## Resources
[pthread_mutex_init(3) — Linux manual page](https://www.man7.org/linux/man-pages/man3/pthread_mutex_lock.3.html)
[pthread_create(3) — Linux manual page](https://www.man7.org/linux/man-pages/man3/pthread_create.3.html)
[pthread_join(3) — Linux manual page](https://www.man7.org/linux/man-pages/man3/pthread_join.3.html)
[semaphore.h(0p) — Linux manual page](https://www.man7.org/linux/man-pages/man0/semaphore.h.0p.html)
[Multithreading in C](https://www.geeksforgeeks.org/c/multithreading-in-c/)
[How to use POSIX semaphores in C language](https://www.geeksforgeeks.org/c/use-posix-semaphores-c/)

**No AI resources were used on this project**