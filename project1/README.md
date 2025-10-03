# Medals

This program processes input lines, where each line can represent one of the following:

- A country receiving a medal  
- A country having a medal revoked  
- A query to display the medal table  

---

## Input Format

### 1. Country receiving a medal
```
<CountryName> <MedalType>
```
- `MedalType` values:
  - `1` → Gold  
  - `2` → Silver  
  - `3` → Bronze  
  - `0` → No medal  

### 2. Country losing a medal
```
-<CountryName> <MedalType>
```
Specifies that the given country has lost a medal of the specified type.

### 3. Medal table query
```
= <GoldWeight> <SilverWeight> <BronzeWeight>
```
- Each weight is an integer in the range **1...999999**  
- The program will print the current medal standings according to the specified weights.

---

## Error Handling

- Invalid input lines (wrong format, unknown commands, etc.)  
- Attempts to remove a medal that the country does not currently possess  

These cases will result in error messages being written to **stderr**.