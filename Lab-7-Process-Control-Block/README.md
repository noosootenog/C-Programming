# Lab 7: Sample OS Process Control Block (PCB) Table Using Struct

Full report: [`document/7.pdf`](../document/7.pdf)

## Overview
This lab introduces C `struct` as a way to group variables of different types under one name, then uses an array of structs to model an operating system's process table. Each element is a Process Control Block (PCB) holding a process's ID, state, program counter, saved registers and CPU burst time.

## Files

| File | Description |
|------|-------------|
| `PCB_Struct.c` | Defines `struct PCB`, initialises a three-entry `process_table` array and prints the table. |

## Build and run

```bash
gcc PCB_Struct.c -o PCB_Struct
./PCB_Struct
```

## The `struct PCB` blueprint

| Member | Type | Meaning |
|--------|------|---------|
| `pid` | `int` | Process ID |
| `state` | `char` | `'X'` = Running, `'R'` = Ready, `'W'` = Waiting |
| `pc` | `int` | Program Counter (saved instruction address, in hex) |
| `cpu_registers[4]` | `int[4]` | Saved CPU registers for context switching |
| `burst_time` | `int` | CPU time needed by the process |

`process_table[3]` stores three initialised PCBs. Members are accessed with the dot (`.`) operator, for example `process_table[i].pid`.

## Sample output

```text
--- OS Kernel Process Table ---
PID | State | Program Counter | Burst
-------------------------------------
101 |   X   | 0x4000          | 50
102 |   R   | 0x5000          | 30
103 |   W   | 0x6000          | 80
```

`cpu_registers` is initialised and stored in each PCB, though this program's table does not print it.

## Key observations and post-lab answers
* **Access operator:** the dot (`.`) operator selects a single member of a struct variable (for a pointer to a struct it would be `->`).
* **Layout in memory:** struct members are laid out side by side in declaration order in a contiguous block of memory. Because of alignment requirements, the compiler may insert **padding bytes** between members or after the last one, so `sizeof(struct)` can exceed the sum of its members' sizes (e.g. a `char[10]` plus an `int` totals 14 bytes of data but occupies 16 bytes).
* **Defining a custom type:** the `struct` keyword begins the definition, for example:

  ```c
  struct student {
      char name[10];
      int roll_no;
  };

  struct student s1 = {"Alice", 1};
  struct student s2 = {"Bob", 2};
  ```

* An array of structs lets the OS keep a uniform table of PCBs, one per process, and iterate over them with a single loop to inspect or schedule processes.
