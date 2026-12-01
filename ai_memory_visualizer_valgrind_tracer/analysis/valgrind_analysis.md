# Valgrind Memory Analysis

## 1. Introduction

In this task, I used Valgrind to check four C programs and understand how they use memory. I compared the Valgrind results with the source code to identify the cause of each memory issue.

Valgrind version: `3.18.1`

## 2. Stack Example

**Result: No errors or memory leaks.**

```text
in use at exit: 0 bytes in 0 blocks
ERROR SUMMARY: 0 errors from 0 contexts
```

The program uses recursion to demonstrate stack frames. Each function call has its own local variables, and their lifetime ends when the function returns.

No invalid memory accesses or uninitialized-value warnings were reported.

## 3. Heap Example

**Result: 6 bytes definitely lost.**

```text
definitely lost: 6 bytes in 1 blocks
```

The problem is in `person_free_partial()`:

```c
free(p);
```

This frees the `Person` structure but does not free the separately allocated `p->name`.

Alice's name needs 6 bytes (5 characters plus `'\0'`). Since the structure is freed first, the program loses its valid way to access and free the name.

Bob does not leak because both his name and structure are freed.

**Error type:** Memory leak caused by lost ownership.

## 4. Aliasing Example

**Result: Three invalid memory accesses.**

Valgrind reported:
- Invalid read at line 42.
- Invalid write at line 44.
- Invalid read at line 45.

The pointers `a` and `b` refer to the same allocated array:

```c
b = a;
free(a);
```

After freeing the array through `a`, the program continues using `b`.

This causes use-after-free because `b` still refers to the freed memory.

There were no memory leaks because the allocated block was freed.

**Error type:** Use-after-free caused by pointer aliasing.

## 5. Crash Example

**Result: Invalid write at address `0x0`.**

The program sets `n = 0`. The function `allocate_numbers()` returns `NULL` because of this condition:

```c
if (n <= 0)
    return NULL;
```

However, `main()` does not check the returned pointer before executing:

```c
nums[0] = 42;
```

This causes a NULL pointer dereference and a segmentation fault.

Valgrind also reported 1,024 bytes as `still reachable`. The allocation stack points to `puts()` and the standard library's output buffering, not the `nums` array. The array was never allocated because the function returned before calling `malloc()`.

**Error type:** NULL pointer dereference.

## 6. AI Interpretation Review

An initial AI interpretation attributed the 1,024 bytes still reachable to the `nums` array.

After checking the source code and Valgrind's allocation stack, I found this explanation was incorrect. The array was never allocated, and the memory belongs to standard library output buffering.

This showed me why AI explanations must be checked against the actual code and Valgrind output.

## 7. Uninitialized Memory

No uninitialized-value warnings were reported in the four tested programs. The variables and array elements used in the tested execution paths were initialized before being accessed.

## 8. Final Summary

| Program | Result |
|---|---|
| `stack_example` | No errors |
| `heap_example` | 6-byte memory leak |
| `aliasing_example` | 3 use-after-free errors |
| `crash_example` | NULL pointer dereference |

## 9. Conclusion

This task helped me understand how memory problems appear in Valgrind. I learned that freeing memory does not make every pointer safe, that allocated memory needs clear ownership, and that NULL pointers must be checked before use.

I also learned to verify AI explanations by checking the source code and Valgrind's allocation information.