# Lab 5: Classification of C Functions by Arguments and Return Values

Full report: [`document/5.pdf`](../document/5.pdf)

## Overview
This lab classifies C functions into four types based on whether they take arguments and whether they return a value. Each type is demonstrated by a small, self-contained program.

## Files

| File | Classification | Description |
|------|----------------|-------------|
| `no_arguments_no_return.c` | No arguments, no return | `print_something(void)` prints a fixed message; `main` calls it without using a return value. |
| `no_arguments_with_return.c` | No arguments, with return | `get_fixed_number(void)` returns `42`, which `main` stores and prints. |
| `with_arguments_no_return.c` | With arguments, no return | `print_sum(int a, int b)` prints the sum of its two arguments. |
| `with_arguments_with_return.c` | With arguments, with return | `add(int a, int b)` returns the sum, which `main` prints. |

## Build and run

```bash
gcc no_arguments_no_return.c   -o no_arguments_no_return   && ./no_arguments_no_return
gcc no_arguments_with_return.c -o no_arguments_with_return && ./no_arguments_with_return
gcc with_arguments_no_return.c -o with_arguments_no_return && ./with_arguments_no_return
gcc with_arguments_with_return.c -o with_arguments_with_return && ./with_arguments_with_return
```

## Expected output

| Program | Output |
|---------|--------|
| `no_arguments_no_return` | `No arguments and no return` |
| `no_arguments_with_return` | `Got: 42` |
| `with_arguments_no_return` | `Sum is : 8` |
| `with_arguments_with_return` | `Result: 8` |

## Key observations
* `void` in a parameter list (`int main(void)`) explicitly declares that a function takes no arguments; `void` as a return type declares that it returns nothing.
* A `void` function can still produce output through side effects such as `printf`, as in `print_something` and `print_sum`.
* A function that returns a value lets the caller assign or reuse the result (`int n = get_fixed_number();`, `int result = add(5, 3);`), while a `void` function can only be called as a statement.
* Arguments give a function reusable behaviour: `add` and `print_sum` work for any pair of `int` values rather than one hard-coded calculation.
