const T = (name, prio, period, deadline, offset, steps) => ({ name, prio, period, deadline, offset, steps });
export const EXAMPLES = [
  { name: 'Shared data bus', ticks: 80, tasks: [T('Bus control', 3, 40, 12, 4, [1, { take: 0 }, 2, { give: 0 }, 1]), T('Radio', 2, 80, 60, 5, [16]), T('Weather', 1, 80, 80, 0, [2, { take: 0 }, 5, { give: 0 }, 2])] },
  { name: 'Drone', ticks: 80, tasks: [T('Attitude', 4, 20, 9, 3, [1, { take: 0 }, 1, { give: 0 }, 1]), T('Camera', 3, 40, 30, 4, [9]), T('Position', 2, 40, 30, 26, [1, { take: 1 }, 2, { give: 1 }, 1]), T('Logger', 1, 80, 80, 0, [1, { take: 0 }, 4, { give: 0 }, 3])] },
  { name: 'Chain of two locks', ticks: 80, tasks: [T('Brake', 4, 80, 14, 6, [1, { take: 1 }, 2, { give: 1 }, 1]), T('Display', 3, 80, 60, 7, [14]), T('Speed', 2, 80, 60, 3, [1, { take: 1 }, 1, { take: 0 }, 2, { give: 0 }, 1, { give: 1 }]), T('Storage', 1, 80, 80, 0, [1, { take: 0 }, 5, { give: 0 }, 1])] }];
