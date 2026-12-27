#include "kernel.h"

int k_init(k_kernel *k, uint8_t tasks, uint8_t locks, k_protocol p) {
  if (!k || tasks == 0 || tasks > K_TASKS || locks > K_LOCKS) return -1;
  k->tasks = tasks; k->locks = locks; k->protocol = p;
  for (uint8_t i = 0; i < K_TASKS; i++) { k->task[i].base = k->task[i].prio = 0; k->task[i].state = T_IDLE; k->task[i].waits = K_NONE; }
  for (uint8_t i = 0; i < K_LOCKS; i++) { k->lock[i].owner = K_NONE; k->lock[i].ceiling = 0; }
  return 0;
}
int k_set_priority(k_kernel *k, uint8_t t, uint8_t prio) { if (t >= k->tasks) return -1; k->task[t].base = k->task[t].prio = prio; return 0; }
int k_set_ceiling(k_kernel *k, uint8_t l, uint8_t c) { if (l >= k->locks) return -1; k->lock[l].ceiling = c; return 0; }

/* Works out all priorities again. One pass moves a priority one step along a chain of waiting tasks,
   so K_TASKS passes are always enough. */
static void update(k_kernel *k) {
  for (uint8_t t = 0; t < k->tasks; t++) {
    k->task[t].prio = k->task[t].base;
    if (k->protocol == K_CEILING) for (uint8_t l = 0; l < k->locks; l++) if (k->lock[l].owner == (int8_t)t && k->lock[l].ceiling > k->task[t].prio) k->task[t].prio = k->lock[l].ceiling;
  }
  if (k->protocol != K_INHERIT) return;
  for (uint8_t pass = 0; pass < k->tasks; pass++) {
    uint8_t changed = 0;
    for (uint8_t t = 0; t < k->tasks; t++) {
      if (k->task[t].state != T_BLOCKED) continue;
      const int8_t o = k->lock[k->task[t].waits].owner;
      if (o != K_NONE && k->task[t].prio > k->task[o].prio) { k->task[o].prio = k->task[t].prio; changed = 1; }
    }
    if (!changed) break;
  }
}
void k_release(k_kernel *k, uint8_t t) { if (t < k->tasks && k->task[t].state == T_IDLE) k->task[t].state = T_READY; }
void k_finish(k_kernel *k, uint8_t t) { if (t < k->tasks) k->task[t].state = T_IDLE; }
int k_pick(const k_kernel *k) {
  int best = K_NONE;
  for (uint8_t t = 0; t < k->tasks; t++) {
    if (k->task[t].state != T_READY) continue;
    if (best == K_NONE || k->task[t].prio > k->task[best].prio || (k->task[t].prio == k->task[best].prio && k->task[t].base < k->task[best].base)) best = t;
  }
  return best;
}
int k_take(k_kernel *k, uint8_t t, uint8_t l) {
  if (t >= k->tasks || l >= k->locks || k->lock[l].owner == (int8_t)t) return -1;
  if (k->lock[l].owner == K_NONE) { k->lock[l].owner = (int8_t)t; update(k); return 1; }
  k->task[t].state = T_BLOCKED; k->task[t].waits = (int8_t)l; update(k); return 0;
}
int k_give(k_kernel *k, uint8_t t, uint8_t l) {
  if (t >= k->tasks || l >= k->locks || k->lock[l].owner != (int8_t)t) return -1;
  k->lock[l].owner = K_NONE;
  for (uint8_t i = 0; i < k->tasks; i++) if (k->task[i].state == T_BLOCKED && k->task[i].waits == (int8_t)l) { k->task[i].state = T_READY; k->task[i].waits = K_NONE; }
  update(k); return 0;
}
