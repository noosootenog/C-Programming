# Lab 6: Function, Process Creation, Execution and Synchronization

Full report: [`document/6.pdf`](../document/6.pdf)

## Overview
This lab demonstrates process creation and synchronization on Linux. A parent process uses `fork()` to create three child processes, each of which calls `calculate_sum()` on a different pair of numbers. The parent then uses `wait()` to synchronize with its children before exiting.

## Files

| File | Description |
|------|-------------|
| `process_approach.c` | Forks three children (10 + 5, 50 + 25, 100 + 200), each printing its own result, and waits for all three to finish. |

## Build and run

```bash
gcc process_approach.c -o process_approach
./process_approach
```

## How it works

| Step | Code | What happens |
|------|------|--------------|
| 1 | `pid1 = fork();` | Creates child 1; the child prints `10 + 5 = 15` and returns. |
| 2 | `pid2 = fork();` | Creates child 2; the child prints `50 + 25 = 75` and returns. |
| 3 | `pid3 = fork();` | Creates child 3; the child prints `100 + 200 = 300` and returns. |
| 4 | `wait(NULL);` × 3 | The parent blocks until all three children have terminated. |
| 5 | Final `printf` | The parent prints its completion message and exits. |

Each child returning immediately after its calculation is what prevents it from continuing into the later `fork()` calls and creating grandchildren.

## Key observations
* `fork()` duplicates the calling process, including any output still waiting in the `stdout` buffer.
* Each child has its own address space, so its local variables (`a`, `b`, `total`, `id`) are independent of the parent's and of the other children's.
* `wait(NULL)` provides synchronization: it reaps a terminated child and guarantees the parent's final message is printed only after all children finish.
* **Output order is not guaranteed.** The three children run concurrently and the scheduler decides when each one runs. In the report's runs they printed in order 1, 2, 3, but the program does not enforce this.

## Sample output

In a terminal:

```text
[parent process] Forking children to perform parallel calculations ...

[Child process 1] Math : 10 +5 = 15
[Child process 2] Math : 50 +25 = 75
[Child process 3] Math : 100 +200 = 300

 [Parent process] All children finished their work. Exiting.
```

## Output when piped or redirected
With `./process_approach | cat` or `./process_approach > out.txt`, the first banner appears four times. `stdout` is then fully buffered, so a newline does not flush it. Each of the three children inherits a copy of the unwritten banner and flushes it on exit, as does the parent. Calling `fflush(stdout)` before the first `fork()` prevents this.
