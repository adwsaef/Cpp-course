# Counters Management System

This project demonstrates usage of **C++20 modules**, requires modern compiler and uses experimental features.

---

## Counter Definition

A counter is a digital system that counts incoming pulses.  
It has a prescaler `<P>`, meaning that after each counted pulse, it skips the next `<P>` pulses.

- Counter values and `<P>` are integers in the range `[0, UINT64_MAX]`.
- Counters can raise **events** when specific conditions are met.

### Types of Counters

1. **Modulo Counter**
   - Counts from `0` to maximum `<M>` and then restarts from `0`.
   - Raises an **overflow event** when value changes from `<M>` to `0`.
   - If `<M> = 0`, value is always `0` and overflow occurs at every counted pulse.

2. **Fibonacci Counter**
   - Counts from `0` up to `UINT64_MAX`, then stops.
   - Raises an **event** when its value reaches a Fibonacci number (`1, 2, 3, 5, 8, ...`).

3. **Geometric-Decimal Counter**
   - Cycles through increasing ranges: `0–9`, `0–99`, `0–999`, ..., up to `0–999999999999`.
   - After reaching the largest range, it cycles back to `0–9`.
   - Raises an **overflow event** when value changes from maximum in range to `0`.

---

## Program Commands

The program reads commands from **standard input**.  
Valid input lines have one of the following formats:

```
M <C> <P> <M>
```
- Create a **Modulo Counter** with ID `<C>`, prescaler `<P>`, and maximum value `<M>`.

```
F <C> <P>
```
- Create a **Fibonacci Counter** with ID `<C>` and prescaler `<P>`.

```
G <C> <P>
```
- Create a **Geometric-Decimal Counter** with ID `<C>` and prescaler `<P>`.

```
D <C>
```
- Delete the counter with ID `<C>`.

```
P <C>
```
- Print: `C <ID> <value>` – current value of counter `<C>`.

```
A <T>
```
- Send `<T>` pulses to all counters.
- Print all **events** raised since the last `A` command (or since program start).  
- Each event is printed as:  
  ```
  E <C> <delta>
  ```
  where `<C>` = counter ID, `<delta>` = number of pulses since last `A` command.  
- Events are printed in **chronological order**; if simultaneous, sort by counter ID.  

---

## Error Handling

For each invalid line, the program prints to **stderr**: