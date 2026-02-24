# ft_printf - Architectural Documentation

This project is a custom implementation of the C standard library printf function. The primary goal was to move beyond simple conditional logic to create a robust, extensible, and high-performance architecture.

## 1. The Strategy Pattern

Instead of a monolithic switch-case or nested if-else chain, this implementation utilizes a Strategy Pattern via a Handler Map.

* Specifier Mapping: Conversion specifiers (c, s, p, d, i, u, x, X, %) are mapped to specific handler functions.
* Encapsulation: Each handler is responsible for its own logic and data extraction, keeping the main loop clean.
* Functional Dispatch: A strategy map pairs specifier characters with handler functions, allowing for clear and modular execution.

## 2. NOR Logic and Guard Clauses

The context processor follows a "Negative Path First" philosophy. This reduces cognitive load and keeps the "happy path" flat.

* Guard Condition: The processor evaluates if a sequence is NOT a valid specifier (e.g., literal text, trailing percent, or invalid codes).
* Literal Path: If the guard condition is met, the character is treated as a literal and printed.
* Dispatch Path: Only when the negative path is cleared does the code proceed to the handler dispatch. This collapses multiple edge cases into a single logical branch.

## 3. Compound Literals and Designated Initializers

A key architectural feature is the use of Compound Literals for data configuration.

* base_init Function: This function utilizes a compound literal (t_bases) { .base = { ... } } to initialize a base mapping structure on the fly.
* Declarative Data: By using Designated Initializers (e.g., [HEX_BASE_LO] = "0123456789abcdef"), the code maps enums to strings in a declarative manner.
* Memory Safety: This approach avoids global variables by localizing the static data definition within a specific factory function, ensuring better encapsulation.

## 4. Pointer Handling and Type Safety

The implementation of the %p specifier prioritizes portability and adheres to architecture-specific requirements.

* unsigned long: The project uses these type to ensure pointers are treated as integers of the correct size (64-bit on x86_64 systems).
* Custom Utilities: A dedicated ft_numlen_ptr was implemented to handle pointer-specific types without altering the core libft, adhering to the principle of minimal impact on existing libraries.
* NULL Pointer Logic: The handler explicitly manages NULL cases by printing "(nil)" and returning the appropriate length, ensuring compliance with standard OS behavior.

## 5. Efficiency vs. Maintainability

While different lookup complexities exist, this project prioritizes a clean, maintainable structure.

* Rationale: For the small set of specifiers required, the overhead of a strategy map is negligible.
* Benefit: The chosen approach makes the code self-documenting and allows for effortless expansion to include new specifiers or flags.

## 6. Development of Test Suite

A custom unit test suite was developed to verify each handler in isolation before integration.

* Output capture: Uses pipe and dup2 to compare standard printf against ft_printf output.
* Wrappers: Bridges the gap between the variadic testing utility and the handler functions.
* Edge cases: Specific focus on NULL strings, NULL pointers, and boundary integer values (INT_MIN).