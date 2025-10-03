# Strings Queue

This program implements the **strqueue** module, compatible with both **C** and **C++**.

---

## Implemented Operations

The `strqueue` module provides the following functions:

### `unsigned long strqueue_new();`
Creates a new, empty string queue and returns its identifier.

### `void strqueue_delete(unsigned long id);`
If a string queue with the given `id` exists, deletes it. Otherwise, does nothing.

### `size_t strqueue_size(unsigned long id);`
If a string queue with the given `id` exists, returns the number of elements. Otherwise, returns `0`.

### `void strqueue_insert_at(unsigned long id, size_t position, const char* str);`
If a string queue with the given `id` exists and `str != NULL`, inserts the string before the given `position`.  
If `position` is greater than or equal to the current size, the string is appended at the end.  
If the queue does not exist or `str == NULL`, nothing happens.  
Positions are **zero-indexed**.

### `void strqueue_remove_at(unsigned long id, size_t position);`
If a string queue with the given `id` exists and `position` is valid, removes the string at that position.  
Otherwise, nothing happens.

### `const char* strqueue_get_at(unsigned long id, size_t position);`
If a string queue with the given `id` exists and `position` is valid, returns a pointer to the string at that position.  
Otherwise, returns `NULL`.

### `void strqueue_clear(unsigned long id);`
If a string queue with the given `id` exists, removes all strings from it.  
Otherwise, nothing happens.

### `int strqueue_comp(unsigned long id1, unsigned long id2);`
Lexicographically compares the queues identified by `id1` and `id2`.  
Returns:
- `-1` if `queue(id1) < queue(id2)`  
- `0` if `queue(id1) == queue(id2)`  
- `1` if `queue(id1) > queue(id2)`  

If either queue does not exist, it is treated as empty.

---

## Debug Prints

The library prints debug information about actions.  
Compiling with `-DNDEBUG` disables debug output.

---

## Example Compilation

```bash
g++ -c -Wall -Wextra -O2 -std=c++17 strqueue.cpp -o strqueue_dbg.o
g++ -c -Wall -Wextra -O2 -std=c++17 -DNDEBUG strqueue.cpp -o strqueue_nodbg.o

gcc -c -Wall -Wextra -O2 -std=c17 strqueue_test_1.c -o strqueue_test_1.o
g++ -c -Wall -Wextra -O2 -std=c++17 strqueue_test_2.cpp -o strqueue_test_2.o

g++ strqueue_test_1.o strqueue_dbg.o -o strqueue_test_1_dbg
g++ strqueue_test_1.o strqueue_nodbg.o -o strqueue_test_1_nodbg
g++ strqueue_test_2.o strqueue_dbg.o -o strqueue_test_2_dbg_a
g++ strqueue_dbg.o strqueue_test_2.o -o strqueue_test_2_dbg_b
g++ strqueue_test_2.o strqueue_nodbg.o -o strqueue_test_2_nodbg
```
