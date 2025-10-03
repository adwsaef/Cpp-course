# Binder (Copy-on-Write Notebook)

This project implements a `cxx::binder<K, V>` template — a copy-on-write (COW) container that models a *notebook* (binder) storing notes indexed by unique tabs (keys). It is designed to be efficient for sharing between students and to provide the required API, complexity guarantees, and strong exception safety.

---

## Overview

`cxx::binder<K, V>` stores pairs `(K, V)` in a sequence (the binder order matters).  
- `K` (tab/key) is a value-semantics type: default constructible, copyable, movable, assignable, destructible, and supports a total order (comparison operators).  
- `V` (note content) supports copy construction and destruction.

The container implements **copy-on-write** semantics: copying a binder is `O(1)` and shares internal storage; a modifying operation first makes an owned copy of the internal storage when needed. Copying the entire storage (when a write occurs) has cost `O(n log n)` where `n` is the number of notes.

All modifying operations provide **strong exception safety**: on failure the binder remains in its original observable state and iterators remain valid if no write was performed (i.e., reads and iteration are not invalidated by non-mutating operations). Where sensible (move constructor, destructor), functions are `noexcept`.

The binder stores exactly one copy of each inserted key and of each stored value.

---

## Semantics and details

### Order & uniqueness
- The binder preserves insertion order.  
- Keys are **unique** within a binder. Attempting to insert a key that already exists throws `std::invalid_argument`.

### Insertion
- `insert_front(k, v)` inserts a new `(k, v)` pair at the **beginning** of the sequence. Complexity `O(log n)`. If `k` already exists -> throw `std::invalid_argument`.
- `insert_after(prev_k, k, v)` inserts new `(k, v)` directly **after** the element with key `prev_k`. Complexity `O(log n)`. If `prev_k` not found or `k` already exists -> throw `std::invalid_argument`.

### Removal
- `remove()` removes the first element. Throws `std::invalid_argument` if the binder is empty. Complexity `O(log n)`.
- `remove(k)` removes the element with key `k`. Throws `std::invalid_argument` if `k` not found. Complexity `O(log n)`.

### Read
- `read(k)` returns a reference to the value `V` for key `k`. Throws `std::invalid_argument` if not found. Complexity `O(log n)`. The non-const reference can be used to modify the `V` object — modifications are allowed, but if the binder is shared, such modification must trigger copy-on-write semantics (i.e., modifications that change stored data should ensure the modifying binder has unique ownership first).

### size and clear
- `size()` returns current number of notes in `O(1)`.
- `clear()` removes all notes in `O(n)`.

### Iteration
- `const_iterator` is a lightweight forward iterator (read-only) that traverses notes in their sequence order.
- Iterators remain valid as long as no modifying operation performed *on the same logical binder instance that causes copy-on-write or structural modification*. If no copy-on-write occurred (pure reads or moves that didn't reallocate), iterators remain valid.
- All iterator operations are `O(1)`.

---