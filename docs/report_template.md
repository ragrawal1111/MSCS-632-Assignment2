# Assignment 2: Syntax, Semantics, and Memory Management
## Report Outline Template

---

**Student Name:** [Your Name]  
**Course:** MSCS-632-A01 - Advanced Programming Languages  
**Date:** January 18, 2026  
**GitHub Repository:** https://github.com/[YOUR-USERNAME]/MSCS-632-Assignment2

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

This report presents an analysis of syntax and semantics across Python, JavaScript, and C++, as well as a comparison of memory management approaches in Rust, Java, and C++. The objectives are to:

1. Understand how different programming languages handle syntax errors
2. Compare semantic features, specifically scopes and closures
3. Analyze different memory management paradigms

---

## 2. Part 1: Analyzing Syntax and Semantics

### Section 1: Syntax Error Analysis

#### 2.1.1 Python Syntax Error

**Code with Intentional Error:**
```python
def calculate_sum(arr):
    total = o  # ERROR: letter 'o' instead of zero
    for num in arr:
        total += num
    return total
```

**Error Message:**
```
[Paste your actual error message here]
```

**Analysis:**
- Python is an interpreted language that detects this error at runtime
- The error `NameError: name 'o' is not defined` indicates Python interpreted 'o' as a variable name
- Error detection occurs during execution, not before
- Python provides clear error messages with line numbers and variable names

#### 2.1.2 JavaScript Syntax Error

**Code with Intentional Error:**
```javascript
function calculateSum(arr) {
    let total = o;  // ERROR: letter 'o' instead of zero
    ...
}
let result = calculate Sum(numbers);  // ERROR: space in function name
```

**Error Message:**
```
[Paste your actual error message here]
```

**Analysis:**
- JavaScript is also interpreted but runs through a parsing phase first
- The space in `calculate Sum` causes a `SyntaxError` during parsing
- The undefined variable `o` causes a `ReferenceError` at runtime
- Node.js provides stack traces to help locate errors

#### 2.1.3 C++ Syntax Error

**Code with Intentional Error:**
```cpp
int calculateSum(int arr[], int size) {
    int total = o;  // ERROR: letter 'o' instead of zero
    ...
}
```

**Error Message:**
```
[Paste your actual compiler error message here]
```

**Analysis:**
- C++ is a compiled language that catches errors at compile time
- Multiple errors are reported at once (all uses of 'o')
- Error messages include file name, line number, and column
- The program cannot run until all compilation errors are fixed

#### 2.1.4 Comparison Summary

| Aspect | Python | JavaScript | C++ |
|--------|--------|------------|-----|
| Error Detection | Runtime | Parse-time/Runtime | Compile-time |
| Error Type | NameError | SyntaxError/ReferenceError | Compilation error |
| Stops Execution | At error line | At parsing or error line | Before execution |
| Error Message Clarity | High | Medium-High | High (verbose) |

---

### Section 2: Semantic Feature Analysis

**Chosen Feature:** Scopes and Closures

#### 2.2.1 Python Implementation

Python uses **function-level scope** and supports closures through nested functions.

**Key Features Demonstrated:**
- LEGB rule (Local, Enclosing, Global, Built-in)
- `nonlocal` keyword for modifying enclosing scope variables
- `global` keyword for modifying global variables
- No block scope (variables in `if`/`for` blocks escape to function)

**Screenshot:** [Insert python_scopes_output.png]

#### 2.2.2 JavaScript Implementation

JavaScript has **block scope** (with `let`/`const`) and **function scope** (with `var`).

**Key Features Demonstrated:**
- `var` hoisting behavior
- Block scope with `let` and `const`
- Temporal Dead Zone (TDZ)
- Loop closure problem and solution
- IIFE pattern for encapsulation

**Screenshot:** [Insert javascript_scopes_output.png]

#### 2.2.3 C++ Implementation

C++ uses **strict block scope** and lambdas for closures (C++11+).

**Key Features Demonstrated:**
- Block scope rules
- Lambda capture modes: `[=]`, `[&]`, `[x, &y]`
- `mutable` keyword for modifying captured values
- Static local variables
- Namespace scope

**Screenshot:** [Insert cpp_scopes_output.png]

#### 2.2.4 Three Key Semantic Differences

**Difference 1: Variable Scoping Model**

| Language | Scoping Model |
|----------|---------------|
| Python | Function scope only; no block scope |
| JavaScript | Block scope (let/const) + Function scope (var) |
| C++ | Strict block scope |

- **Impact on Behavior:** In Python, variables declared inside `if` or `for` blocks are accessible outside. JavaScript `var` is hoisted; `let`/`const` are block-scoped. C++ variables are strictly confined to their declaration block.
- **Impact on Performance:** Block scoping allows compilers/interpreters to optimize memory usage by freeing variables sooner. Python's function scope may keep variables alive longer.

**Difference 2: Closure Variable Capture**

| Language | Capture Mechanism |
|----------|-------------------|
| Python | Implicit capture by reference |
| JavaScript | Implicit capture by reference |
| C++ | Explicit capture (by value `[=]` or reference `[&]`) |

- **Impact on Behavior:** Python and JavaScript implicitly capture variables, which can lead to unexpected behavior in loops. C++ requires explicit specification, making intent clear.
- **Impact on Performance:** C++ capture by value copies data; capture by reference shares it. Python/JavaScript always reference, potentially creating longer-lived objects.

**Difference 3: Variable Declaration and Hoisting**

| Language | Hoisting Behavior |
|----------|-------------------|
| Python | No hoisting; must declare before use |
| JavaScript | `var` hoisted (initialized to undefined); `let`/`const` in TDZ |
| C++ | No hoisting; strict declaration order |

- **Impact on Behavior:** JavaScript's `var` hoisting can cause subtle bugs where variables are `undefined` rather than throwing errors. Python and C++ fail immediately on undeclared variable use.
- **Impact on Performance:** Hoisting requires additional parsing passes. Languages without hoisting can optimize code generation more directly.

---

## 3. Part 2: Memory Management

### Section 3: Memory Management Comparison

#### 3.1 Rust: Ownership and Borrowing

**Approach:** Compile-time memory safety through ownership rules.

**Key Concepts Demonstrated:**
1. **Ownership:** Each value has exactly one owner
2. **Move Semantics:** Assignment transfers ownership
3. **Borrowing:** References (`&`) allow temporary access without ownership transfer
4. **Mutable Borrowing:** Only one mutable reference at a time
5. **Lifetimes:** Compiler tracks reference validity

**Code Highlights:**
```rust
let s1 = String::from("Hello");
let s2 = s1;  // s1 is moved, no longer valid
let len = calculate_length(&s4);  // Borrowing
```

**Screenshot:** [Insert rust_memory_output.png]

**Analysis:**
- Zero runtime overhead
- Memory safety guaranteed at compile time
- No garbage collector needed
- Steep learning curve (borrow checker)

#### 3.2 Java: Garbage Collection

**Approach:** Automatic runtime memory management.

**Key Concepts Demonstrated:**
1. **Automatic Allocation:** Objects created with `new`
2. **Reference Tracking:** JVM tracks object references
3. **Garbage Collection:** Unreferenced objects automatically freed
4. **Weak References:** Allow GC even when referenced
5. **finalize():** Called before collection (deprecated)

**Code Highlights:**
```java
MemoryDemo obj1 = new MemoryDemo(1024);
obj1 = null;  // Object eligible for GC
System.gc();  // Request (not demand) garbage collection
```

**Screenshot:** [Insert java_memory_output.png]

**Analysis:**
- No manual deallocation
- Potential for GC pauses (stop-the-world)
- Memory overhead for GC bookkeeping
- Memory leaks still possible (forgotten references)

#### 3.3 C++: Manual Memory Management

**Approach:** Full programmer control over memory.

**Key Concepts Demonstrated:**
1. **Stack vs Heap:** Automatic vs manual allocation
2. **new/delete:** Manual heap management
3. **Rule of Three/Five:** Copy/move constructors, destructors
4. **Smart Pointers:** `unique_ptr`, `shared_ptr`, `weak_ptr`
5. **RAII:** Resource Acquisition Is Initialization

**Code Highlights:**
```cpp
int* ptr = new int(42);  // Allocate
delete ptr;              // Deallocate
ptr = nullptr;           // Prevent dangling pointer

unique_ptr<MemoryDemo> uptr = make_unique<MemoryDemo>(256);  // Modern C++
```

**Screenshot:** [Insert cpp_memory_output.png]

**Analysis:**
- Maximum performance potential
- Common errors: memory leaks, dangling pointers, double delete
- Smart pointers mitigate many issues
- Requires disciplined programming

#### 3.4 Comparison Summary

| Feature | Rust | Java | C++ |
|---------|------|------|-----|
| Management Type | Ownership | Garbage Collection | Manual |
| Safety Level | Compile-time guaranteed | Runtime managed | Programmer responsibility |
| Performance | Excellent | Good (GC pauses) | Excellent (if correct) |
| Memory Leaks | Prevented | Possible (rare) | Common if careless |
| Learning Curve | Steep | Moderate | Steep |
| Use Cases | Systems, embedded | Enterprise, Android | Games, systems, embedded |

---

## 4. Conclusion

This assignment demonstrated significant differences in how programming languages handle syntax errors, implement scoping/closure semantics, and manage memory:

1. **Syntax Error Handling:** Compiled languages (C++) catch errors before execution; interpreted languages (Python, JavaScript) may catch errors at parse-time or runtime.

2. **Scoping and Closures:** Each language has unique scoping rules—Python's function scope, JavaScript's mixed scope model, and C++'s strict block scope. Closure capture mechanisms also vary significantly.

3. **Memory Management:** The spectrum ranges from Rust's compile-time safety (ownership) to Java's runtime automation (GC) to C++'s manual control. Each approach has trade-offs between safety, performance, and developer experience.

Understanding these differences is crucial for:
- Choosing the right language for a project
- Writing correct and efficient code
- Debugging language-specific issues
- Designing robust software architectures

---

## 5. References

[Add your APA 7 formatted references here]

Klabnik, S., & Nichols, C. (2023). *The Rust programming language* (2nd ed.). No Starch Press.

Mozilla Developer Network. (2024). *Closures*. MDN Web Docs. https://developer.mozilla.org/en-US/docs/Web/JavaScript/Closures

Oracle. (2024). *Java garbage collection basics*. Oracle Java Documentation. https://www.oracle.com/java/technologies/javase/gc-tuning.html

Stroustrup, B. (2013). *The C++ programming language* (4th ed.). Addison-Wesley Professional.

Van Rossum, G., & Drake, F. L. (2024). *Python language reference*. Python Software Foundation. https://docs.python.org/3/reference/

---

## Appendix A: GitHub Repository

**Repository URL:** https://github.com/[YOUR-USERNAME]/MSCS-632-Assignment2

All source code, screenshots, and documentation are available in the repository.
