# Functional Lists (flist)

This project implements functional-style lists in C++20, 
where lists store a sequence of elements `[x0, …, xn−1]`.

## Core Interface

For a list type `L`, the only required operation is:

```cpp
template <typename F, typename A> 
A operator()(F f, A a);
```

The type `F` must provide:

```cpp
template <typename X> 
A operator()(X x, A a);
```

The semantics ensure that for list `l`, function `f`, accumulator `a`, and elements `x0, …, xn−1`:

```
l(f, a) = f(x0, f(x1, …, f(xn−1, a)…))
```

This defines lists entirely through functional application.

## Operations

All operations are constant objects with overloaded `operator()` templates, so they can be passed as arguments.

- `auto empty`: constant representing an empty list  
- `auto cons(auto x, auto l)`: returns list `l` with element `x` added at the front  
- `auto create(auto...)`: creates a list from given arguments  
- `auto of_range(auto r)`: creates a list from range `r` (supports `std::ranges::bidirectional_range` or `std::reference_wrapper`)  
- `auto concat(auto l, auto k)`: concatenates lists `l` and `k`  
- `auto rev(auto l)`: reverses list `l`  
- `auto map(auto m, auto l)`: applies mapping function `m` to each element of list `l`  
- `auto filter(auto p, auto l)`: filters list `l` keeping only elements satisfying predicate `p(x)`  
- `auto flatten(auto l)`: flattens a list of lists into a single list  
- `std::string as_string(const auto& l)`: converts list `l` into a string using `operator<<` for its elements  
