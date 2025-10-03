# Polynomial Ring (Multi-variable)

This project implements a template class for handling **multivariate polynomial rings**.

---

## Class Template

```cpp
template <typename T, std::size_t N = 0>
class poly;
```

A `poly<T, N>` object represents a polynomial in one variable:

```
a0 + a1*x + a2*x^2 + … + a_{N-1}*x^{N-1}
```

The type `T` must form a **ring**, meaning it supports binary operations `+`, `-`, `*`, a unary `-`, and the default constructor should produce the additive identity (`0`).

To represent polynomials of multiple variables, `T` itself can be another `poly`.  

---

## Constructors

- **Default constructor** → creates the zero polynomial.  
- **Copy/Move constructor** → allows conversion from `poly<U, M>` when `M <= N` and `U` is convertible to `T`.  
- **Converting constructor** → accepts a type convertible to `T`, creates a polynomial of size 1.  
- **Variadic constructor** → accepts two or more arguments, builds a polynomial with coefficients from the arguments (using perfect forwarding). Argument count ≤ `N`.  

Additionally:  
- Function `const_poly(p)` creates a constant polynomial of size 1 with coefficient `p`.  
- Deduction guides are provided to allow object creation without explicit template parameters.

---

## Arithmetic Operators

Implemented operators:

- `+=`, `-=`, `*=`  
- Binary `+`, `-`, `*`  
- Unary `-`  

Operands can be:  
- Polynomials (`poly<U, M>` with `M <= N`)  
- Constants (types convertible to `T`)  

The **result type** uses `std::common_type_t` of coefficient types.  
- For addition/subtraction → result size = max sizes.  
- For multiplication → result size = `N + M - 1` (or 0 if one operand is empty).  

A specialization of `std::common_type` is provided for compatibility.

---


## Method `at(...)`

Evaluates the polynomial as a function of its variables.
- Extra arguments are ignored, there can be provided less arguments than variables (poly is returned in that case).
- Works with both scalars and polynomials as evaluation arguments.

---

## Function `cross`

```cpp
cross(p, q)(x1, …, xn, y1, …, ym) = p(x1, …, xn) * q(y1, …, ym)
```

- If `p` is a polynomial in `n` variables, and `q` in `m` variables,  
- The result is a polynomial in `n + m` variables.

---