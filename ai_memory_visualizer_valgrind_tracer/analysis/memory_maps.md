# C Memory Maps and Valgrind Analysis

## 1. Introduction

This project analyzes how memory behaves in four C programs using step-by-step memory maps and Valgrind.

The analysis focuses on the stack, heap, pointers, memory allocation, memory deallocation, pointer aliasing, and invalid memory access.

### Stack Memory

Stack memory stores local variables and function call information.

- Local variables are created when a function is called.
- Each function call has its own stack frame.
- Local variables stop existing when their function returns.
- Recursive function calls create separate stack frames.

### Heap Memory

Heap memory is used for dynamic memory allocation.

- `malloc()` allocates memory at runtime.
- `free()` releases allocated memory.
- A pointer stores the address of a memory location.
- Calling `free()` does not automatically set the pointer to `NULL`.
- Accessing memory after it has been freed can cause a use-after-free error.

### Important Memory Concepts

- **Pointer:** A variable that stores a memory address.
- **Aliasing:** Two or more pointers refer to the same memory allocation.
- **Dangling Pointer:** A pointer that retains an address after the memory it referred to has been freed or its lifetime has ended.
- **Memory Leak:** Allocated memory that is no longer reachable and cannot be freed normally.
- **NULL Pointer Dereference:** Attempting to read or write through a NULL pointer.
- **Valgrind:** A tool used to detect memory errors and memory leaks.

----------------------------------------------------
## 2. Stack Example — Recursion and Stack Frames

### Program Overview

The `stack_example.c` program demonstrates recursive function calls and how each function call creates its own stack frame.

It contains two functions:

- `walk_stack()`: Calls itself recursively and creates a local variable named `marker`.
- `dump_frame()`: Creates local variables named `local_int`, `local_buf`, and `p_local`.

### Step-by-Step Memory Analysis

**Step 1: main() calls walk_stack(0, 3)**

The `main()` function starts the program and calls `walk_stack()` with depth 0 and maximum depth 3.

**Step 2: Recursive function calls**

Each call to `walk_stack()` creates a separate stack frame.

| Function call | marker | local_int in dump_frame | local_buf[0] |
|---|---:|---:|---|
| walk_stack(0, 3) | 0 | 100 | A |
| walk_stack(1, 3) | 10 | 101 | B |
| walk_stack(2, 3) | 20 | 102 | C |
| walk_stack(3, 3) | 30 | 103 | D |

Each invocation has its own local variables. These variables belong to their respective function calls and do not overwrite the variables of other recursive calls.

**Step 3: Pointer relationship**

Inside `dump_frame()`:

```c
int *p_local = &local_int;
```

The pointer `p_local` stores the address of `local_int` in the same function call's stack frame.

It does not allocate new heap memory.

**Step 4: Function returns**

When the maximum depth is reached, recursion stops.

The function calls return in reverse order:

walk_stack(3, 3)

walk_stack(2, 3)

walk_stack(1, 3)

walk_stack(0, 3)

This behavior is called Last In, First Out (LIFO).

Memory Map

Stack — recursive calls

walk_stack(0)  marker = 0
    |
    +-- walk_stack(1)  marker = 10
            |
            +-- walk_stack(2)  marker = 20
                    |
                    +-- walk_stack(3)  marker = 30

Return order: 3 -> 2 -> 1 -> 0

Each dump_frame() call also creates its own local variables:

dump_frame(depth):
    local_int = 100 + depth
    local_buf[16]
    p_local -> local_int

The dump_frame() stack frame ends when that function returns. Its local variables and pointer no longer exist after the return.

Memory Validation

The program was compiled using the provided Makefile and executed normally.

The output showed:

Different addresses for local variables in different recursive calls.

Different values of marker for each depth.

The expected return order from depth 3 back to depth 0.

This confirms that recursive function calls have separate stack frames.

Conclusion

The program demonstrates that local variables belong to individual function calls. Recursive calls create separate stack frames, and those frames are removed as functions return.

No dynamic heap allocation or memory leak is involved in this example.

----------------------------------------------------
## 3. Heap Example — Dynamic Allocation and Memory Leak

### Program Overview

The `heap_example.c` program demonstrates dynamic memory allocation using `malloc()` and memory deallocation using `free()`.

It defines a structure called `Person`:

```c
typedef struct Person
{
    char *name;
    int age;
} Person;
```

The structure contains:
- `name`: A pointer to a dynamically allocated string.
- `age`: An integer stored inside the structure.

### Step-by-Step Memory Analysis

**Step 1: Creating Alice**

```c
alice = person_new("Alice", 30);
```

The `person_new()` function performs two separate heap allocations:

1. Allocates memory for the `Person` structure using `malloc(sizeof(Person))`.
2. Allocates memory for the name using `malloc(len + 1)`.

The name allocation contains 6 bytes:

```text
A l i c e \0
```

The structure stores the pointer to the name and the age value `30`.

### Memory Ownership

The `main()` function owns the Person pointers returned by
`person_new()` and is responsible for releasing their allocations.

Each Person structure also owns its separately allocated name
buffer. Both allocations must be freed individually.

Freeing the Person structure does not automatically free its
name buffer.

**Step 2: Creating Bob**

```c
bob = person_new("Bob", 41);
```

Bob also requires two separate heap allocations:

1. One allocation for the `Person` structure.
2. One allocation for the name string.

Bob's name requires 4 bytes:

```text
B o b \0
```

**Step 3: Memory Map After Both Allocations**

```text
STACK
+----------------------+
| alice                | ----+
| bob                  | --+ |
+----------------------+   | |
                           | |
HEAP                       | |
+----------------------+  | |
| Person: Alice        | <-+ |
| name pointer --------|---+ |
| age = 30             |     |
+----------------------+     |
                             |
+----------------------+     |
| Alice name           | <---+
| "Alice\\0"             |
+----------------------+

+----------------------+
| Person: Bob          | <--- bob
| name pointer --------|---+
| age = 41             |   |
+----------------------+   |
                           |
+----------------------+   |
| Bob name             | <-+
| "Bob\\0"               |
+----------------------+
```

The `alice` and `bob` pointer variables are local variables in the stack frame of `main()`. The structures and their name buffers are separate heap allocations.

**Step 4: Freeing Bob**

```c
free(bob->name);
free(bob);
```

The first statement releases Bob's name allocation.

The second statement releases Bob's structure allocation.

Both Bob allocations are correctly freed.

**Step 5: Freeing Alice**

The program calls:

```c
person_free_partial(alice);
```

The function contains:

```c
static void person_free_partial(Person *p)
{
    if (!p)
        return;

    free(p);
}
```

This function releases Alice's `Person` structure, but it does not release the separate memory allocation containing Alice's name.

As a result, the name allocation becomes unreachable after the structure is freed.

This causes a memory leak.

### Valgrind Results

The program was executed using:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./heap_example
```

Valgrind reported:

```text
in use at exit: 6 bytes in 1 blocks

total heap usage: 5 allocs, 4 frees

definitely lost: 6 bytes in 1 blocks
```

The 6 leaked bytes represent:

```text
Alice\\0
```

Five characters plus the null terminator.

Valgrind confirmed that Alice's name allocation was definitely lost.

### Important Pointer Lifetime Detail

Calling:

```c
free(p);
```

releases the heap allocation containing the structure.

It does not automatically change the local pointer variable `alice` in `main()` to `NULL`.

The pointer variable remains in the stack frame until `main()` returns, but its old address no longer refers to a live allocated structure.

### Corrected Memory Cleanup

The cleanup function should release both allocations:

```c
static void person_free_partial(Person *p)
{
    if (!p)
        return;

    free(p->name);
    free(p);
}
```

The name must be freed before the structure because the structure contains the pointer needed to access the name allocation.

### Conclusion

This example demonstrates that nested dynamic allocations must be freed individually.

Freeing a structure does not automatically free the heap memory referenced by its pointer members.

The missing `free(p->name)` caused a 6-byte memory leak.

----------------------------------------------------
## 4. Aliasing Example — Pointer Aliasing and Use-After-Free

### Program Overview

The `aliasing_example.c` program demonstrates pointer aliasing and use-after-free.

It uses a function called `make_numbers()` to allocate an integer array dynamically.

### Step-by-Step Memory Analysis

**Step 1: Allocating the Array**

```c
a = make_numbers(n);
```

The program sets:

```c
int n = 5;
```

The `make_numbers()` function allocates memory for five integers:

```c
arr = (int *)malloc((size_t)n * sizeof(int));
```

Assuming an integer occupies 4 bytes, the allocation size is:

```text
5 * 4 = 20 bytes
```

The function fills the array with:

```text
[0, 11, 22, 33, 44]
```

Then it returns the address of the allocated array.

**Step 2: Creating an Alias**

```c
b = a;
```

This statement copies the address stored in `a` into `b`.

It does not allocate another array or copy the array elements.

Both pointers refer to the same heap allocation.

### Memory Map Before free()

```text
STACK
+----------------------+
| a = 0xADDRESS        | ----+
| b = 0xADDRESS        | --+ |
+----------------------+   | |
                           | |
HEAP                       | |
+----------------------+  | |
| arr[0] = 0           |  | |
| arr[1] = 11          |  | |
| arr[2] = 22          | <-+
| arr[3] = 33          | <-+
| arr[4] = 44          |  |
+----------------------+--+
       One allocation
       20 bytes
```

The two pointers share the same allocation. This is called aliasing.

**Step 3: Freeing the Allocation**

```c
free(a);
```

This releases the 20-byte heap allocation.

However, `free(a)` does not automatically set either `a` or `b` to `NULL`.

Both pointer variables still contain the old address, but that address no longer refers to a live allocated array.

```text
STACK
+----------------------+
| a = old address      | ----+
| b = old address      | --+ |
+----------------------+   | |
                           | |
HEAP                       | |
+----------------------+  | |
| Allocation freed     | <-+ |
| No longer valid      | <--+
+----------------------+
```

Both pointers are now dangling pointers.

**Step 4: Invalid Read**

```c
printf("  reading b[2]=%d\n", b[2]);
```

The program attempts to read the third element through `b`.

But the allocation has already been freed.

This is an invalid memory read and is classified as use-after-free.

**Step 5: Invalid Write**

```c
b[3] = 1234;
```

The program attempts to modify the fourth element after the allocation has been freed.

This is an invalid memory write.

The following statement also attempts another invalid read:

```c
printf("  wrote b[3]=%d\n", b[3]);
```

### Valgrind Results

The program was executed using:

```bash
valgrind --track-origins=yes ./aliasing_example
```

Valgrind reported three errors:

1. Invalid read of size 4 at `aliasing_example.c:42`.
2. Invalid write of size 4 at `aliasing_example.c:44`.
3. Invalid read of size 4 at `aliasing_example.c:45`.

Valgrind also showed that the invalid accesses occurred inside the same 20-byte heap block that had already been freed.

The report showed:

```text
in use at exit: 0 bytes in 0 blocks
total heap usage: 2 allocs, 2 frees
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 3 errors from 3 contexts
```

This demonstrates that a program can have memory access errors even when it has no memory leaks.

### Important Pointer Lifetime Detail

The heap array's lifetime ends when `free(a)` is executed.

The local pointer variables `a` and `b` remain in the stack frame of `main()` until the function returns.

However, neither pointer can safely be used to access the released array.

### Conclusion

This example demonstrates that copying a pointer does not create a new memory allocation.

When two pointers refer to the same allocation, freeing that allocation through one pointer makes the allocation unavailable through all aliases.

Using another alias after the allocation has been freed causes use-after-free errors.

----------------------------------------------------
## 5. Crash Example — NULL Pointer Dereference

### Program Overview

The `crash_example.c` program demonstrates a NULL pointer dereference.

It uses `allocate_numbers()` to allocate an integer array dynamically.

### Step-by-Step Memory Analysis

**Step 1: Initial Variables**

In `main()`:

```c
int *nums = NULL;
int n = 0;
```

The local pointer `nums` is initialized to `NULL`, and `n` is initialized to zero.

Both variables are local variables stored in the stack frame of `main()`.

**Step 2: Calling allocate_numbers()**

```c
nums = allocate_numbers(n);
```

The function checks:

```c
if (n <= 0)
    return NULL;
```

Since `n` is zero, the function immediately returns `NULL`.

The `malloc()` statement is never executed.

Therefore, no array is allocated by this function.

**Step 3: Pointer Assignment**

The returned value is assigned to `nums`.

```text
STACK
+----------------------+
| n = 0                |
| nums = NULL          |
+----------------------+

HEAP
No array allocation was created.
```

**Step 4: Invalid Memory Access**

The program executes:

```c
nums[0] = 42;
```

This attempts to write an integer through a NULL pointer.

Since `nums` does not contain the address of a valid allocated array, the operation is invalid.

The program terminates with a segmentation fault.

### Memory Map at the Failure Point

```text
STACK
+----------------------+
| n = 0                |
| nums = NULL          |
+----------------------+
          |
          | Attempt to access nums[0]
          v
      INVALID ACCESS

HEAP
No array allocated by allocate_numbers()
```

### Valgrind Results

The program was executed using:

```bash
valgrind --track-origins=yes ./crash_example
```

Valgrind reported:

```text
Invalid write of size 4
at main (crash_example.c:32)

Address 0x0 is not stack'd, malloc'd or (recently) free'd

Process terminating with signal 11 (SIGSEGV)
Access not within mapped region at address 0x0
```

This confirms that the program attempted to write to address `0x0`, which corresponds to the NULL pointer in this case.

### Memory Lifetime and Allocation Details

- `nums` and `n` are local variables in the stack frame of `main()`.
- `allocate_numbers()` returns `NULL` because the requested size is not positive.
- No array is allocated by `allocate_numbers()`.
- The invalid access occurs before the program reaches `free(nums)`.

The Valgrind report also showed 1,024 bytes as still reachable at program exit. This is not evidence of a leaked array from this program; the allocation inside `allocate_numbers()` never happened.

### Corrected Approach

The program should check the returned pointer before accessing the array:

```c
nums = allocate_numbers(n);

if (nums == NULL)
    return 1;

nums[0] = 42;
```

This prevents the program from dereferencing a NULL pointer.

### Conclusion

This example demonstrates why a pointer returned from a function must be checked before it is used.

A function may return `NULL` when an allocation cannot be performed or when its input is invalid.

----------------------------------------------------
## 6. Critical Review of AI-Generated Memory Maps

### Example of an Incorrect AI Explanation

During the review of the AI-generated memory visualization for `heap_example.c`, the diagram incorrectly suggested that the `alice` and `bob` pointer variables were set to `NULL` after their memory was freed.

This was misleading because the actual source code does not assign `NULL` to either pointer after calling `free()`.

### Why Was It Incorrect?

The actual code contains:

```c
free(bob->name);
free(bob);

person_free_partial(alice);
```

Inside `person_free_partial()`:

```c
free(p);
```

The `free()` function releases the allocated heap memory, but it does not automatically change the value stored in the pointer variable.

Therefore:

- `bob` still contains its old address after `free(bob)`.
- `alice` still contains its old address after `person_free_partial(alice)` returns.
- Both pointer variables remain local variables in the stack frame of `main()` until `main()` returns.
- Their old addresses no longer refer to live allocated structures.

### How Was the Explanation Corrected?

The memory map was corrected to distinguish between:

1. Releasing a heap allocation using `free()`.
2. Changing a pointer variable's stored value by assigning `NULL`.

These are two different operations.

For example:

```c
free(p);
p = NULL;
```

The first statement releases the allocated memory.

The second statement changes the pointer variable's value to `NULL`. It does not release memory by itself.

### Validation Against Actual Program Behavior

The corrected explanation was checked against the source code and Valgrind output.

Valgrind confirmed that:

- Bob's structure and name allocations were freed.
- Alice's structure was freed.
- Alice's name allocation was definitely lost, causing a 6-byte memory leak.

This confirmed that the original diagram was inaccurate and that the corrected memory map better represented the actual program behavior.

### Lessons Learned

AI-generated memory diagrams are useful for understanding pointer relationships and memory lifetimes, but they must be checked against the actual source code and runtime evidence.

A correct memory analysis must distinguish between pointer variables and the memory allocations they reference.

----------------------------------------------------
## 7. Final Validation Summary

All four programs were compiled using the provided Makefile with the following compiler flags:

```bash
-Wall -Wextra -Werror -pedantic -std=gnu89 -g
```

The programs were executed normally and their memory behavior was analyzed using Valgrind where appropriate.

| Program | Main Concept | Observed Result |
|---|---|---|
| `stack_example.c` | Stack frames and recursion | Separate stack frames and reverse return order |
| `heap_example.c` | Dynamic allocation and memory leaks | 6 bytes definitely lost |
| `aliasing_example.c` | Pointer aliasing and use-after-free | 3 Valgrind errors |
| `crash_example.c` | NULL pointer dereference | Invalid write and segmentation fault |

### Final Conclusion

This project demonstrated how stack and heap memory behave in C programs.

The analysis showed that:

- Recursive function calls create separate stack frames.
- Heap allocations must be released individually.
- Multiple pointers can refer to the same allocation.
- Freeing memory does not automatically update other pointers that hold the same address.
- Accessing freed memory or dereferencing a NULL pointer causes invalid memory operations.
- Valgrind helps identify memory errors, but understanding the source code is necessary to explain their causes.

The memory maps were reviewed and corrected using source code inspection, normal program execution, and Valgrind reports.