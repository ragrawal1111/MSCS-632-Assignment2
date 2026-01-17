# Assignment 2: Syntax, Semantics, and Memory Management

---

**Student Name:** Rajiv Agrawal  
**Course:** MSCS-632-A01 - Advanced Programming Languages  
**Date:** January 18, 2026  
**GitHub Repository:** https://github.com/rajivagrawal/MSCS-632-Assignment2

---

## Table of Contents
1. [Introduction](#1-introduction)
2. [Part 1: Analyzing Syntax and Semantics](#2-part-1-analyzing-syntax-and-semantics)
   - [Section 1: Syntax Error Analysis](#section-1-syntax-error-analysis)
   - [Section 2: Semantic Feature Analysis](#section-2-semantic-feature-analysis)
3. [Part 2: Memory Management](#3-part-2-memory-management)
   - [Section 3: Memory Management Comparison](#section-3-memory-management-comparison)
4. [Conclusion](#4-conclusion)
5. [References](#5-references)

---

## 1. Introduction

This report presents a comprehensive analysis of syntax and semantics across Python, JavaScript, and C++, as well as a comparison of memory management approaches in Rust, Java, and C++. The objectives of this assignment are to:

1. Understand how different programming languages handle syntax errors differently
2. Compare semantic features, specifically scopes and closures, across multiple languages
3. Analyze different memory management paradigms and their trade-offs

All source code for this assignment is available in the GitHub repository linked above. The analysis includes intentionally introduced syntax errors to study error detection mechanisms, original programs demonstrating scoping behavior, and memory management programs highlighting ownership, garbage collection, and manual memory control.

---

## 2. Part 1: Analyzing Syntax and Semantics

### Section 1: Syntax Error Analysis

The code files with intentional syntax errors are located in the repository at `part1/section1/`. Each file contains the same logic (calculating the sum of an array) with the letter 'o' used instead of the number zero to introduce errors.

#### 2.1.1 Python Syntax Error

**Source Code:** `part1/section1/calculate_sum.py`

**Error Message Produced:**
```
Traceback (most recent call last):
  File "calculate_sum.py", line 9, in <module>
    result = calculate_sum(numbers)
  File "calculate_sum.py", line 3, in calculate_sum
    total = o  # ERROR: letter 'o' instead of zero
            ^
NameError: name 'o' is not defined
```

**Analysis:**
- Python is an **interpreted language** that detects this error at **runtime**, not before execution begins
- The error `NameError: name 'o' is not defined` indicates Python interpreted the letter 'o' as an undefined variable name rather than catching it as a syntax issue
- The error only occurs when the `calculate_sum` function is actually called, demonstrating Python's dynamic nature
- Python provides clear, readable error messages with full traceback, exact line numbers, a caret pointing to the error position, and descriptive error type

---

#### 2.1.2 JavaScript Syntax Error

**Source Code:** `part1/section1/calculate_sum.js`

**Error Message Produced:**
```
calculate_sum.js:11
let result = calculate Sum(numbers);  // ERROR: space in function name
                       ^^^

SyntaxError: Unexpected identifier 'Sum'
    at wrapSafe (node:internal/modules/cjs/loader:1638:18)
    at Module._compile (node:internal/modules/cjs/loader:1680:20)
    ...
Node.js v22.20.0
```

**Analysis:**
- JavaScript runs through a **parsing phase** before execution, which caught the syntax error immediately
- The space in `calculate Sum` causes a `SyntaxError: Unexpected identifier 'Sum'` during parsing
- The syntax error on line 11 was detected **before** the undefined variable `o` on line 3 because the parser validates syntax structure first
- This demonstrates JavaScript's **two-phase error detection**: parse-time syntax errors vs. runtime reference errors

---

#### 2.1.3 C++ Syntax Error

**Source Code:** `part1/section1/calculate_sum.cpp`

**Compiler Error Messages:**
```
calculate_sum.cpp:17:26: error: missing terminating " character
calculate_sum.cpp:6:17: error: 'o' was not declared in this scope
calculate_sum.cpp:15:49: error: 'o' was not declared in this scope
calculate_sum.cpp:17:25: error: expected ';' before 'return'
```

**Analysis:**
- C++ is a **compiled language** that catches **all errors at compile time**, before any code executes
- The compiler detected **multiple errors simultaneously**, including undeclared identifier errors and string literal issues
- Key characteristics: no partial execution allowed, comprehensive error reporting, precise location information, and cascading error detection
- The program cannot run until all errors are fixed

---

#### 2.1.4 Comparison Summary

| Aspect | Python | JavaScript | C++ |
|--------|--------|------------|-----|
| **Language Type** | Interpreted | Interpreted (with parsing) | Compiled |
| **Error Detection Time** | Runtime | Parse-time / Runtime | Compile-time |
| **Error Type Detected** | `NameError` | `SyntaxError` | Compilation errors |
| **When Execution Stops** | At error line during execution | Before execution (parsing) | Before execution begins |
| **Multiple Errors** | One at a time | One at a time | All at once |

**Key Insight:** The fundamental difference lies in **when** errors are detected. C++ catches errors earliest (compile-time), JavaScript has parse-time syntax checking, and Python defers most checks to runtime.

---

### Section 2: Semantic Feature Analysis

**Chosen Feature:** Scopes and Closures

The demonstration programs are located in `part1/section2/` in the repository.

#### 2.2.1 Python Implementation

**Source Code:** `part1/section2/scopes_demo.py`

Python uses **function-level scope** (LEGB rule) and supports closures through nested functions.

**Key Features Demonstrated:**
- **LEGB Rule**: Local → Enclosing → Global → Built-in lookup order
- **`nonlocal` keyword**: Required to modify variables in enclosing scope
- **`global` keyword**: Required to modify global variables from within functions
- **No block scope**: Variables declared inside `if`/`for` blocks are accessible outside

---

#### 2.2.2 JavaScript Implementation

**Source Code:** `part1/section2/scopes_demo.js`

JavaScript has **block scope** (with `let`/`const`) and **function scope** (with `var`).

**Key Features Demonstrated:**
- **`var` hoisting**: Variables declared with `var` are hoisted and initialized to `undefined`
- **Block scope with `let`/`const`**: Variables are confined to their block
- **Temporal Dead Zone (TDZ)**: `let`/`const` cannot be accessed before declaration
- **Loop closure problem and solution**: Classic bug with `var` resolved by using `let`
- **IIFE pattern**: Immediately Invoked Function Expression for encapsulation

---

#### 2.2.3 C++ Implementation

**Source Code:** `part1/section2/scopes_demo.cpp`

C++ uses **strict block scope** and lambdas for closures (C++11+).

**Key Features Demonstrated:**
- **Strict block scope**: Variables are confined to their declaration block
- **Lambda capture modes**: `[=]` capture by value, `[&]` capture by reference, mixed capture
- **`mutable` keyword**: Allows modification of value-captured variables
- **Variable shadowing**: Inner blocks can shadow outer variables
- **Static local variables** and **namespace scope**

---

#### 2.2.4 Three Key Semantic Differences

**Difference 1: Variable Scoping Model**

| Language | Scoping Model |
|----------|---------------|
| Python | Function scope only; no block scope |
| JavaScript | Block scope (`let`/`const`) + Function scope (`var`) |
| C++ | Strict block scope |

- **Impact on Behavior:** Python variables in `if`/`for` blocks are accessible outside. JavaScript's `var` is hoisted; `let`/`const` are block-scoped. C++ variables are strictly confined to their block.
- **Impact on Performance:** Block scoping enables memory optimization by freeing variables sooner. Python's function scope may keep variables alive longer.

---

**Difference 2: Closure Variable Capture Mechanism**

| Language | Capture Mechanism |
|----------|-------------------|
| Python | Implicit capture by reference (late binding) |
| JavaScript | Implicit capture by reference |
| C++ | **Explicit** capture (by value `[=]` or reference `[&]`) |

- **Impact on Behavior:** Python and JavaScript implicitly capture variables, leading to the "loop closure problem." C++ requires explicit specification, making programmer intent clear.
- **Impact on Performance:** C++ capture by value copies data; capture by reference shares it. Python/JavaScript always reference, potentially creating longer-lived objects.

---

**Difference 3: Variable Declaration and Hoisting**

| Language | Hoisting Behavior |
|----------|-------------------|
| Python | No hoisting; must declare/assign before use |
| JavaScript | `var` hoisted (initialized to `undefined`); `let`/`const` in TDZ |
| C++ | No hoisting; strict declaration order enforced |

- **Impact on Behavior:** JavaScript's `var` hoisting can cause subtle bugs. Python and C++ fail immediately on undeclared variable use.
- **Impact on Performance:** Hoisting requires additional parsing passes. Languages without hoisting can optimize code generation more directly.

---

## 3. Part 2: Memory Management

### Section 3: Memory Management Comparison

The memory management demonstration programs are located in `part2/section3/` in the repository.

#### 3.1 Rust: Ownership and Borrowing

**Source Code:** `part2/section3/memory_demo.rs`

**Approach:** Compile-time memory safety through ownership rules.

**Key Concepts Demonstrated:**
1. **Ownership:** Each value has exactly one owner; when owner goes out of scope, memory is freed
2. **Move Semantics:** Assignment transfers ownership
3. **Borrowing:** References (`&`) allow temporary access without ownership transfer
4. **Mutable Borrowing:** Only one mutable reference (`&mut`) allowed at a time
5. **Lifetimes:** Compiler tracks how long references are valid
6. **Reference Counting (`Rc`):** Shared ownership when needed

**Analysis:**
- **Zero runtime overhead**: All safety checks happen at compile time
- **Memory safety guaranteed**: Prevents use-after-free, double-free, and data races
- **No garbage collector**: Deterministic memory deallocation
- **Steep learning curve**: Borrow checker requires new mental model

---

#### 3.2 Java: Garbage Collection

**Source Code:** `part2/section3/MemoryDemo.java`

**Approach:** Automatic runtime memory management via garbage collection.

**Key Concepts Demonstrated:**
1. **Automatic Allocation:** Objects created with `new` are allocated on the heap
2. **Reference Tracking:** JVM tracks all object references
3. **Garbage Collection:** Unreferenced objects are automatically freed
4. **Weak References:** Allow GC to collect objects even when weakly referenced
5. **`System.gc()`:** Suggests (but doesn't guarantee) garbage collection

**Analysis:**
- **No manual deallocation**: Developers don't call `delete` or `free`
- **GC pauses possible**: "Stop-the-world" pauses can affect latency-sensitive applications
- **Memory overhead**: GC bookkeeping requires additional memory
- **Memory leaks still possible**: Forgotten references prevent collection

---

#### 3.3 C++: Manual Memory Management

**Source Code:** `part2/section3/memory_demo.cpp`

**Approach:** Full programmer control over memory allocation and deallocation.

**Key Concepts Demonstrated:**
1. **Stack vs Heap:** Automatic (stack) vs manual (heap) allocation
2. **`new`/`delete`:** Manual heap allocation and deallocation
3. **Memory Leaks:** Forgetting to `delete` causes leaks (demonstrated intentionally)
4. **Dangling Pointers:** Using pointers after `delete` is undefined behavior
5. **Smart Pointers:** `unique_ptr`, `shared_ptr`, `weak_ptr` for safer memory management
6. **RAII:** Resource Acquisition Is Initialization pattern

**Analysis:**
- **Maximum performance potential**: No GC overhead, direct memory control
- **Common errors**: Memory leaks, dangling pointers, double delete, buffer overflows
- **Smart pointers mitigate issues**: Modern C++ best practices reduce manual management
- **Requires disciplined programming**: Developers must track all allocations

---

#### 3.4 Memory Management Comparison Summary

| Feature | Rust | Java | C++ |
|---------|------|------|-----|
| **Management Type** | Ownership (compile-time) | Garbage Collection (runtime) | Manual (programmer) |
| **Safety Level** | Compile-time guaranteed | Runtime managed | Programmer responsibility |
| **Performance** | Excellent (zero overhead) | Good (GC pauses possible) | Excellent (if correct) |
| **Memory Leaks** | Prevented by design | Possible (forgotten refs) | Common if careless |
| **Dangling Pointers** | Prevented by borrow checker | Not possible (no pointers) | Common bug source |
| **Learning Curve** | Steep (borrow checker) | Moderate | Steep (manual management) |
| **Best Use Cases** | Systems, embedded, WebAssembly | Enterprise, Android, web services | Games, OS, embedded |

---

## 4. Conclusion

This assignment demonstrated significant differences in how programming languages handle syntax errors, implement scoping/closure semantics, and manage memory:

### Key Findings:

1. **Syntax Error Handling:**
   - **C++** (compiled) catches all errors before execution, preventing any faulty code from running
   - **JavaScript** has a parsing phase that catches syntax errors before runtime
   - **Python** (interpreted) defers most checks to runtime, detecting errors only when problematic code executes

2. **Scoping and Closures:**
   - **Python** uses function scope exclusively, with no block scope
   - **JavaScript** offers both function scope (`var`) and block scope (`let`/`const`), with hoisting behavior
   - **C++** enforces strict block scope with explicit lambda capture modes

3. **Memory Management:**
   - **Rust** provides compile-time memory safety through ownership, with zero runtime overhead
   - **Java** automates memory management via garbage collection, trading some performance for safety
   - **C++** offers maximum control but requires careful manual management to avoid errors

### Practical Implications:

Understanding these differences is crucial for:
- **Choosing the right language** for a project based on safety, performance, and development speed requirements
- **Writing correct code** by understanding each language's semantic rules
- **Debugging effectively** by knowing where and when errors will be detected
- **Optimizing performance** by leveraging language-specific memory management features

---

## 5. References

Klabnik, S., & Nichols, C. (2023). *The Rust programming language* (2nd ed.). No Starch Press.

Mozilla Developer Network. (2024). *Closures*. MDN Web Docs. https://developer.mozilla.org/en-US/docs/Web/JavaScript/Closures

Mozilla Developer Network. (2024). *JavaScript reference: Statements and declarations*. MDN Web Docs. https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Statements

Oracle. (2024). *Java garbage collection basics*. Oracle Java Documentation. https://www.oracle.com/java/technologies/javase/gc-tuning.html

Python Software Foundation. (2024). *Python language reference: Execution model*. Python Documentation. https://docs.python.org/3/reference/executionmodel.html

Stroustrup, B. (2013). *The C++ programming language* (4th ed.). Addison-Wesley Professional.

Van Rossum, G., & Drake, F. L. (2024). *Python language reference*. Python Software Foundation. https://docs.python.org/3/reference/

---

## Appendix A: GitHub Repository

**Repository URL:** https://github.com/rajivagrawal/MSCS-632-Assignment2

### Repository Structure:
```
MSCS-632-Assignment2/
├── part1/
│   ├── section1/           # Syntax error examples
│   │   ├── calculate_sum.py
│   │   ├── calculate_sum.js
│   │   ├── calculate_sum.cpp
│   │   ├── python_error.txt
│   │   ├── javascript_error.txt
│   │   └── cpp_error.txt
│   └── section2/           # Scopes and closures demos
│       ├── scopes_demo.py
│       ├── scopes_demo.js
│       └── scopes_demo.cpp
├── part2/
│   └── section3/           # Memory management programs
│       ├── memory_demo.rs
│       ├── MemoryDemo.java
│       └── memory_demo.cpp
├── screenshots/            # Program output screenshots
├── docs/                   # Report and documentation
└── README.md
```

All source code is available in the repository with instructions for compilation and execution.
