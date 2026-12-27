/* Small fixed-priority kernel for microcontrollers. No dynamic memory; every loop has a fixed limit.
   A larger number means a more urgent task. The port calls k_tick() from the timer interrupt. */
#ifndef KERNEL_H
#define KERNEL_H
#include <stdint.h>
#define K_TASKS 8
#define K_LOCKS 4
#define K_NONE (-1)
typedef enum { K_PLAIN, K_INHERIT, K_CEILING } k_protocol;
typedef enum { T_IDLE, T_READY, T_BLOCKED } k_state;
typedef struct { uint8_t base, prio, state; int8_t waits; } k_task;
typedef struct { int8_t owner; uint8_t ceiling; } k_lock;
typedef struct { k_task task[K_TASKS]; k_lock lock[K_LOCKS]; uint8_t tasks, locks; k_protocol protocol; } k_kernel;
int  k_init(k_kernel *k, uint8_t tasks, uint8_t locks, k_protocol p);
int  k_set_priority(k_kernel *k, uint8_t task, uint8_t prio);
int  k_set_ceiling(k_kernel *k, uint8_t lock, uint8_t ceiling); /* highest priority of the tasks that use the lock */
void k_release(k_kernel *k, uint8_t task);
void k_finish(k_kernel *k, uint8_t task);
int  k_pick(const k_kernel *k);                                 /* task to run now, or K_NONE */
int  k_take(k_kernel *k, uint8_t task, uint8_t lock);           /* 1: got it, 0: the task is blocked, -1: wrong use */
int  k_give(k_kernel *k, uint8_t task, uint8_t lock);           /* 0: done, -1: the task does not own the lock */
#endif
