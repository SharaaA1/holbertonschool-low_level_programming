# Memory Maps Analysis

## 1. Program: `stack_example.c`

### Memory Layout: Stack vs. Heap
* **Stack Memory:** Used exclusively for all function calls, parameters (`depth`, `max_depth`, `label`), and local variables (`marker`, `local_int`, `local_buf`, `p_local`).
* **Heap Memory:** None. This program does not perform any dynamic memory allocation (`malloc`, `calloc`, or `realloc`).
* **Read-Only Data (`.rodata`):** The string literals `"enter"` and `"exit"` reside in `.rodata`, and the pointer `label` on the stack points to these read-only addresses.

### Step-by-Step Stack Execution & Lifetimes
1. **`main()` Frame:**
   * Created at program start. Calls `walk_stack(0, 3)`.
   * Lifetime: Remains on the stack until `main()` returns `0`.
2. **Recursion (`walk_stack` from `depth = 0` to `depth = 3`):**
   * Each recursive call pushes a new stack frame downward (to lower memory addresses, e.g., `&marker` moves from `0x7ffe74389634` at `depth=0` down to `0x7ffe743895a4` at `depth=3`).
   * `marker` (`depth * 10`) lives on each `walk_stack` frame until that specific recursive call finishes.
3. **`dump_frame("enter", depth)` & `dump_frame("exit", depth)`:**
   * Each call pushes a temporary frame containing `local_int`, `local_buf[16]`, and `p_local`.
   * **Pointer Aliasing:** `p_local` stores the stack address of `local_int` (`p_local == &local_int`). Both refer to the exact same 4-byte integer on the stack.
   * **Lifetime:** As soon as `dump_frame` returns, its stack frame is popped and `local_int`, `local_buf`, and `p_local` cease to exist. When `dump_frame("exit", depth)` is called later for the same `depth`, a new frame is allocated at the exact same stack addresses.

---

## 2. Program: `aliasing_example.c`

### Memory Layout: Stack vs. Heap
* **Stack Memory:** Stores `main`'s local variables (`a`, `b`, `n`) and `make_numbers`'s local variables (`n`, `i`, `arr`).
* **Heap Memory:** Stores the 5-integer array (`20` bytes) allocated by `malloc((size_t)n * sizeof(int))` inside `make_numbers` (e.g., at address `0x55c341aa16b0`).

### Step-by-Step Execution, Lifetimes & Pointer Aliasing
1. **`make_numbers(5)` Call:**
   * Allocates 20 bytes on the **Heap** and initializes it to `[0, 11, 22, 33, 44]`.
   * When `make_numbers` returns `arr`, its **Stack** frame (`n`, `i`, `arr`) is destroyed, but the **Heap** block remains alive and valid.
   * `a` (on `main`'s stack) receives and holds the heap address `0x55c341aa16b0`.
2. **Aliasing (`b = a;`):**
   * `b` (on `main`'s stack) copies the address stored in `a`.
   * Both `a` and `b` are now **aliases** pointing to the exact same heap block (`0x55c341aa16b0`). Reading `a[2]` and `b[2]` accesses the same memory location and yields `22`.
3. **Deallocation (`free(a);`) & Use-After-Free:**
   * `free(a)` ends the lifetime of the heap block at `0x55c341aa16b0` and returns it to the memory allocator.
   * **Dangling Pointer:** `b` is never set to `NULL`; it still holds `0x55c341aa16b0`, making `b` a dangling pointer.
   * **Invalid Access:**
     * `b[2]` performs an invalid read (use-after-free), printing garbage/allocator metadata (`-1042071721`).
     * `b[3] = 1234;` performs an invalid write (use-after-free), corrupting freed heap memory (Undefined Behavior).

---

## 3. Documented AI Error & Correction

* **AI Mistake / Misleading Claim:**
  When analyzing `aliasing_example.c`, the AI initially stated that *"freeing `a` invalidates `a`, while `b` remains a separate pointer to the array"* (implying `b` might still safely access the data or that `a` and `b` had independent ownership). Additionally, in `stack_example.c`, the AI failed to note that `dump_frame`'s stack frame is destroyed before the recursive call to `walk_stack(depth + 1, max_depth)` happens.
* **Why It Was Wrong:**
  1. In `aliasing_example.c`, `a` and `b` are aliases pointing to the **same** single heap allocation. `free(a)` deallocates the underlying heap block itself, not just `a`'s access to it—so `b` immediately becomes a dangling pointer, and using `b[2]` or `b[3]` is a use-after-free bug.
  2. In `stack_example.c`, `dump_frame("enter", depth)` returns **before** `walk_stack` recurses, meaning `dump_frame`'s variables do not stay on the stack during deeper recursive calls.
* **Correction Applied:**
  Updated the memory maps to explicitly track that `a` and `b` share the exact same heap address (`0x55c341aa16b0`), documented `b` as a dangling pointer immediately after `free(a)`, and clarified that `dump_frame` frames are popped before each recursive `walk_stack` call.
