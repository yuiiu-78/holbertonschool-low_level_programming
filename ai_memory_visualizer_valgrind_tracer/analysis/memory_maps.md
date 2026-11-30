
# AI Memory Visualizer – Memory Maps Analysis

## 1. Introduction

This report analyzes memory behavior in three C programs:

- `stack_example.c`
- `aliasing_example.c`
- `heap_example.c`

The programs were compiled successfully using the provided Makefile with GCC.

The analysis focuses on stack frames, recursion, heap allocation, pointer aliasing, memory lifetime, use-after-free, and memory leaks.

---

## 2. Stack Example – Recursion and Stack Frames

### Program behavior

The program calls `walk_stack(0, 3)`. This function calls itself recursively until `depth` reaches 3.

Therefore, four separate function calls are active at the deepest point:

| Stack Frame | Depth | Marker | Local Integer | Buffer First Character |
|---|---:|---:|---:|---|
| Frame 0 | 0 | 0 | 100 | A |
| Frame 1 | 1 | 10 | 101 | B |
| Frame 2 | 2 | 20 | 102 | C |
| Frame 3 | 3 | 30 | 103 | D |

### Conceptual memory map

At the deepest recursion point, the stack contains four active `walk_stack` calls:

```text
Active Stack Frames
+---------------------------+
| walk_stack(depth = 3)     |
| marker = 30               |
| local variables           |
+---------------------------+
| walk_stack(depth = 2)     |
| marker = 20               |
| local variables           |
+---------------------------+
| walk_stack(depth = 1)     |
| marker = 10               |
| local variables           |
+---------------------------+
| walk_stack(depth = 0)     |
| marker = 0                |
| local variables           |
+---------------------------+
```

Each function call has its own local variables and parameters.

The `dump_frame` function also creates its own local variables:

- `local_int`: stores `100 + depth`.
- `local_buf`: a local character array of 16 bytes.
- `p_local`: a pointer to `local_int`.

The output confirms that `p_local` and `&local_int` have the same address during each call. This means that `p_local` points to the local integer.

### Function return and variable lifetime

When recursion reaches depth 3, the function calls return in reverse order:

1. Depth 3 returns.
2. Depth 2 returns.
3. Depth 1 returns.
4. Depth 0 returns.

The local variables of a function call stop existing when that call returns.

The `dump_frame` local variables also stop existing when `dump_frame` returns.

### Important observation

In this execution, the displayed stack addresses became lower as recursion depth increased. This is an observation about this environment, not a guarantee of the C language or every computer system.

---

## 3. Aliasing Example – Pointers and Use-After-Free

### Program behavior

The function `make_numbers(5)` allocates memory for five integers using `malloc`.

It initializes the array with:

```text
[0, 11, 22, 33, 44]
```

The returned pointer is stored in `a`.

Then:

```c
b = a;
```

Both pointers refer to the same heap allocation.

### Memory map before free

```text
Stack                         Heap
+-----------+                 +----------------------+
| a         |---------------->| 0 | 11 | 22 | 33 | 44 |
+-----------+                 +----------------------+
| b         |--------------------^
+-----------+
```

The program output confirms that `a` and `b` had the same address, and both `a[2]` and `b[2]` returned 22.

This is called **pointer aliasing**: two pointers refer to the same memory location.

### After free(a)

The program executes:

```c
free(a);
```

This releases the allocated heap memory.

It does not automatically set `b` to `NULL` or update other pointer variables.

After the pointed-to object's lifetime ends, the pointer values become indeterminate under the C language rules. They must not be relied upon or used.

### Use-After-Free

The program then attempts:

```c
b[2];
b[3] = 1234;
```

Both operations access memory after it has been freed.

This is a **Use-After-Free** bug.

The observed output included a negative integer when reading `b[2]`, followed by a write message. These results are not reliable because the behavior is undefined.

The program must not read from or write to the freed allocation.

---

## 4. Heap Example – Allocation and Memory Leak

### Program behavior

The program creates two `Person` objects: Alice and Bob.

Each object requires two heap allocations:

1. Memory for the `Person` structure.
2. Memory for the person's name.

The name allocation includes space for the null terminator `\0`.

### Heap allocation map

```text
Heap Allocations

Alice:
+-------------------+
| Person structure  |
| name pointer      |
| age = 30          |
+-------------------+
          |
          v
+-------------------+
| "Alice\0"         |
+-------------------+

Bob:
+-------------------+
| Person structure  |
| name pointer      |
| age = 41          |
+-------------------+
          |
          v
+-------------------+
| "Bob\0"            |
+-------------------+
```

The output confirms that Alice and Bob have separate structure addresses and separate name addresses.

### Memory release

For Bob, the program executes:

```c
free(bob->name);
free(bob);
```

Both Bob's name allocation and structure allocation are released.

For Alice, the program calls:

```c
person_free_partial(alice);
```

This function only releases the `Person` structure:

```c
free(p);
```

It does not release the separately allocated name.

Therefore, Alice's name allocation remains allocated but is no longer reachable through the freed structure.

This is a **Memory Leak**.

### Important observation

Calling `free()` on a structure does not automatically free memory allocated by its pointer members.

Each separately allocated block must be released explicitly.

A correct cleanup for Alice would release the name first, then the structure:

```c
free(alice->name);
free(alice);
```

---

## 5. AI Analysis Review and Corrections

The AI-generated explanations were reviewed against the actual source code and program behavior.

### Misleading statement 1

Incorrect: `free(a)` automatically sets all pointers referring to the same allocation to `NULL`.

Correction: `free(a)` releases the allocation but does not update other pointer variables. After the object's lifetime ends, pointer values become indeterminate and must not be used.

### Misleading statement 2

Incorrect: The local pointer `arr` in `make_numbers` points to a local array that disappears when the function returns.

Correction: `arr` is a local pointer variable, but it points to dynamically allocated heap memory. The pointer variable's lifetime ends when the function returns, while the allocated heap block remains allocated until it is freed.

### Misleading statement 3

Incorrect: Freeing a `Person` structure automatically frees its `name` pointer.

Correction: `free()` releases only the specified allocation. The name is a separate allocation and must be freed separately.

---

## 6. Conclusion

The experiments demonstrate three important memory concepts in C:

- **Stack:** Function calls create separate stack frames, and local variables have limited lifetimes.
- **Heap:** Dynamically allocated memory remains allocated until it is explicitly released.
- **Pointers:** Multiple pointers can refer to the same allocation, and accessing memory after it has been freed causes undefined behavior.

The experiments also demonstrate two important memory errors:

- Use-After-Free in `aliasing_example.c`.
- Memory Leak in `heap_example.c`.

Understanding memory allocation, pointer ownership, and variable lifetime is essential for writing safe C programs.
