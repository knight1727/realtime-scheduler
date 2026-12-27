/* Runs task sets on the kernel and prints which task runs in every tick.
   Input per set: protocol tasks locks ticks; per lock its ceiling; per task: priority period offset steps, then the steps.
   A step n > 0 is n ticks of work, 0 is not allowed, -(1+l) takes lock l and -(101+l) gives it back. */
#include <stdio.h>
#include "../kernel/kernel.h"
#define STEPS 32
static int step[K_TASKS][STEPS], count[K_TASKS], period[K_TASKS], offset[K_TASKS], at[K_TASKS], left[K_TASKS];
int main(void) {
  int p, n, m, ticks;
  while (scanf("%d %d %d %d", &p, &n, &m, &ticks) == 4) {
    k_kernel k; if (k_init(&k, (uint8_t)n, (uint8_t)m, (k_protocol)p)) return 1;
    for (int l = 0; l < m; l++) { int c; if (scanf("%d", &c) != 1) return 1; k_set_ceiling(&k, (uint8_t)l, (uint8_t)c); }
    for (int t = 0; t < n; t++) { int pr; if (scanf("%d %d %d %d", &pr, &period[t], &offset[t], &count[t]) != 4 || count[t] < 1 || count[t] > STEPS || period[t] < 1) return 1; k_set_priority(&k, (uint8_t)t, (uint8_t)pr); for (int s = 0; s < count[t]; s++) if (scanf("%d", &step[t][s]) != 1) return 1; at[t] = left[t] = 0; }
    for (int now = 0; now < ticks; now++) {
      for (int t = 0; t < n; t++) if (now >= offset[t] && (now - offset[t]) % period[t] == 0 && k.task[t].state == T_IDLE) { k_release(&k, (uint8_t)t); at[t] = 0; left[t] = step[t][0] > 0 ? step[t][0] : 0; }
      int run;
      for (;;) { /* locks cost no time; work costs one tick */
        run = k_pick(&k); if (run == K_NONE || left[run] > 0) break;
        const int s = step[run][at[run]];
        if (s < -100) { if (k_give(&k, (uint8_t)run, (uint8_t)(-s - 101))) return 2; }
        else if (s < 0) { const int got = k_take(&k, (uint8_t)run, (uint8_t)(-s - 1)); if (got < 0) return 2; if (!got) continue; }
        if (++at[run] == count[run]) k_finish(&k, (uint8_t)run); else left[run] = step[run][at[run]] > 0 ? step[run][at[run]] : 0;
      }
      putchar(run == K_NONE ? '.' : 'A' + run);
      if (run != K_NONE && --left[run] == 0) { if (++at[run] == count[run]) k_finish(&k, (uint8_t)run); else left[run] = step[run][at[run]] > 0 ? step[run][at[run]] : 0; while (k.task[run].state == T_READY && left[run] == 0 && step[run][at[run]] < -100) { if (k_give(&k, (uint8_t)run, (uint8_t)(-step[run][at[run]] - 101))) return 2; if (++at[run] == count[run]) k_finish(&k, (uint8_t)run); else left[run] = step[run][at[run]] > 0 ? step[run][at[run]] : 0; } }
    }
    putchar('\n');
  }
  return 0;
}
