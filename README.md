# Real-time scheduler

A small kernel in C that keeps urgent tasks on time.

![Tool](report/figures/tool.png)

## Features

- Fixed priorities with priority inheritance or ceilings
- Calculates the longest response time of each task
- 3000 random runs: C kernel and model always agree

## Results

| Lock rule | Response time of the urgent task (limit 12 ms) |
|---|---|
| None | 23 ms |
| Inheritance | 7 ms |
| Ceiling | 7 ms |

Method and limits: [report](report/report.pdf).

## Run it

Needs Node.js 22 or newer. There are no packages to install.

```
npm start              # http://127.0.0.1:4409
npm test
npm run experiments
```

The kernel was tested on a computer. The code that switches tasks on a real chip is missing. `npm test` needs a C compiler.

Developed with AI assistance (Claude).
