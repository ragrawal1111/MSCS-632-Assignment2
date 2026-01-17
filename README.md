# MSCS-632 Assignment 2: Syntax, Semantics, and Memory Management

## Student Information
- **Name:** [Your Name]
- **Course:** MSCS-632-A01 Advanced Programming Languages
- **Assignment:** Assignment 2
- **Due Date:** January 18, 2026

## Repository Structure
```
MSCS-632-Assignment2/
├── part1/
│   ├── section1/                    # Syntax error analysis
│   │   ├── calculate_sum.py         # Python with syntax errors
│   │   ├── calculate_sum.js         # JavaScript with syntax errors
│   │   └── calculate_sum.cpp        # C++ with syntax errors
│   └── section2/                    # Semantic feature analysis (Scopes & Closures)
│       ├── scopes_demo.py           # Python scopes demonstration
│       ├── scopes_demo.js           # JavaScript scopes demonstration
│       └── scopes_demo.cpp          # C++ scopes demonstration
├── part2/
│   └── section3/                    # Memory management
│       ├── memory_demo.rs           # Rust ownership/borrowing
│       ├── MemoryDemo.java          # Java garbage collection
│       └── memory_demo.cpp          # C++ manual management
├── screenshots/                     # Program output screenshots
├── docs/                            # Report and documentation
└── README.md
```

## Prerequisites

### Required Tools
- **Python 3.x**: `python --version`
- **Node.js**: `node --version`
- **G++ Compiler**: `g++ --version`
- **Rust**: `rustc --version`
- **Java JDK**: `java --version` and `javac --version`

### Installation (Windows)
```powershell
# Python: Download from https://python.org
# Node.js: Download from https://nodejs.org
# C++: Install MinGW or Visual Studio Build Tools
# Rust: Download from https://rustup.rs
# Java: Download JDK from https://adoptium.net
```

## How to Run

### Part 1, Section 1 - Syntax Errors (Expected to fail)
```bash
cd part1/section1

# Python (will show NameError)
python calculate_sum.py

# JavaScript (will show ReferenceError/SyntaxError)
node calculate_sum.js

# C++ (will show compilation errors)
g++ calculate_sum.cpp -o calculate_sum
```

### Part 1, Section 2 - Scopes and Closures
```bash
cd part1/section2

# Python
python scopes_demo.py

# JavaScript
node scopes_demo.js

# C++
g++ -std=c++11 scopes_demo.cpp -o scopes_demo
./scopes_demo        # Linux/Mac
scopes_demo.exe      # Windows
```

### Part 2, Section 3 - Memory Management
```bash
cd part2/section3

# Rust
rustc memory_demo.rs -o memory_demo
./memory_demo        # Linux/Mac
memory_demo.exe      # Windows

# Java
javac MemoryDemo.java
java MemoryDemo

# C++
g++ -std=c++11 memory_demo.cpp -o memory_demo_cpp
./memory_demo_cpp    # Linux/Mac
memory_demo_cpp.exe  # Windows
```

## Assignment Objectives

### Part 1: Syntax and Semantics
1. **Section 1**: Analyze syntax errors across Python, JavaScript, and C++
   - Understand how each language handles syntax errors differently
   - Compare error messages and detection timing (compile-time vs runtime)

2. **Section 2**: Compare scopes and closures
   - Demonstrate function scope vs block scope
   - Show closure implementation differences
   - Identify three key semantic differences

### Part 2: Memory Management
1. **Section 3**: Compare memory management approaches
   - **Rust**: Ownership and borrowing (compile-time safety)
   - **Java**: Garbage collection (automatic runtime management)
   - **C++**: Manual memory management (new/delete)

## Key Concepts Demonstrated

### Scopes and Closures
| Feature | Python | JavaScript | C++ |
|---------|--------|------------|-----|
| Scope Type | Function-based | Block (let/const), Function (var) | Block-based |
| Closure Support | Yes (nested functions) | Yes (first-class functions) | Yes (lambdas, C++11+) |
| Variable Hoisting | No | Yes (var only) | No |
| nonlocal/global | Yes (keywords) | N/A (closures) | Capture modes |

### Memory Management
| Feature | Rust | Java | C++ |
|---------|------|------|-----|
| Approach | Ownership | Garbage Collection | Manual |
| Safety | Compile-time | Runtime | Programmer's responsibility |
| Performance | Zero-cost abstractions | GC pauses | Best when correct |
| Memory Leaks | Prevented | Possible (rare) | Common if careless |
| Learning Curve | Steep | Moderate | Steep |

## Report
The complete analysis report is available in the `docs/` folder.

## License
This project is for educational purposes only - MSCS-632 Advanced Programming Languages.
