# ft_printf — Unified Handler Architecture & Design Rationale

This project is a custom implementation of the C standard library `printf`.
Its objective was not merely functional replication, but the construction of a **uniform, extensible, and architecturally disciplined output engine**.

---

## 1. Universal Handler Interface (Absolute Functional Uniformity)

The defining architectural decision is the enforcement of a **single, identical function signature** for every component that writes to the output stream.

* **Total Polymorphism**
  Every handler — whether processing literal characters or conversion specifiers — follows the same function signature. Each receives a pointer to a shared context structure (`t_poly`).

* **Literal / Specifier Symmetry**
  Literal characters are treated with the same operational contract as complex specifiers. The dispatcher does not distinguish between “simple” and “complex” work — it executes handlers uniformly.

* **Architectural Motivation**
  By forcing every unit of output into the same interface, the main loop becomes a pure executor of homogeneous operations. This eliminates special-case branching and preserves structural symmetry.

---

## 2. Negative-First Flow (Guard-Driven Processing)

The parser follows a **Negative Path First** approach to minimize branching depth and reduce cognitive overhead.

* **Guard Clause Strategy**
  The processor first evaluates whether a sequence is *not* a valid specifier (e.g., literal text, trailing `%`, invalid flags).

* **Literal Path**
  If the guard condition is met, the character is immediately processed via the universal handler.

* **Dispatch Path**
  Only after clearing the negative conditions does the system proceed to specifier resolution.

This collapses multiple edge cases into a single decision branch and keeps the “happy path” flat.

---

## 3. Declarative Base Configuration (Compound Literals)

The implementation uses **compound literals with designated initializers** to configure numeric base mappings.

* **Localized Initialization**
  A `base_init` function constructs a `t_bases` structure using:

  ```c
  (t_bases){ .base = { ... } }
  ```

* **Declarative Mapping**
  Enums are mapped to base strings using designated initializers, such as:

  ```c
  [HEX_BASE_LO] = "0123456789abcdef"
  ```

* **Encapsulation & Safety**
  This avoids global variables while keeping configuration explicit, localized, and memory-safe.

---

## 4. Pointer Handling & Type Discipline

The `%p` specifier is implemented with portability and correctness as priorities.

* **Correct Integer Representation**
  Pointers are cast to `uintptr_t` or `unsigned long`, ensuring proper handling on 64-bit architectures (e.g., x86_64).

* **Isolation from libft**
  A dedicated `ft_numlen_ptr` utility was created instead of modifying core library functions, preserving separation of concerns.

* **NULL Handling**
  `NULL` is explicitly rendered as `"(nil)"`, matching standard system behavior and returning the correct output length.

---

## 5. Architectural Trade-offs: Efficiency vs Maintainability

Although lookup strategies could be optimized further, the design intentionally favors clarity.

* **Negligible Overhead**
  With a small, fixed set of specifiers, dispatcher overhead remains trivial.

* **Structural Extensibility**
  New specifiers or flags can be added without altering dispatcher logic, preserving architectural integrity.

---

## 6. Independent Test Infrastructure (not included)

A custom unit testing layer validates each handler in isolation prior to integration.

* **Output Capture**
  `pipe()` and `dup2()` are used to capture and compare output from `printf` and `ft_printf`.

* **Variadic Wrappers**
  Wrapper functions bridge the gap between variadic test utilities and handler-level testing.

* **Edge Case Coverage**
  Special attention is given to:

  * `NULL` strings
  * `NULL` pointers
  * Boundary integers (e.g., `INT_MIN`)

---

### Closing Note

The project’s core philosophy is **interface uniformity over conditional complexity**.
By treating every output operation identically, the engine becomes modular, predictable, and mechanically extensible — not just functionally correct.

