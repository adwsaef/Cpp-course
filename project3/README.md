# Knights

This project implements two classes: **Knight** and **Tournament**.

---

## Knight Class

Each knight has:
- A certain amount of **gold**
- A class of **weapon**
- A class of **defense**

The operator `+` is implemented as follows:
- `knight1 + knight2` produces a new knight with:
  - The **sum of their gold**
  - The **better weapon**
  - The **better defense**

---

## Tournament Class

The `Tournament` class manages a list of knights (contestants) who fight for the title.  
The order of the list represents the order of knights entering the battles.

### Tournament Rules

- The **first two contestants** always fight. They are removed from the tournament list before the fight.
- The fight is resolved by comparing the two contestants.
- The **winner**:
  - Takes the **gold** of the loser
  - Gains the **better weapon** and **better defense** from the loser
  - Is placed at the **end of the tournament list**
- The **loser** is placed in the **eliminated list**.
- In case of a **draw**:
  - Both knights keep their gold and equipment
  - Both are moved to the **eliminated list**
- The tournament **ends** when:
  - Only **one knight remains** in the tournament list → he is the winner  
  - **Zero knights remain** → there is no winner
- Knights added to the **eliminated list** are always inserted at the **front** of the list.
---