# Python: Scopes and Closures Demonstration

# Global scope
global_var = "I'm global"

def outer_function():
    """Demonstrates closure by returning an inner function that captures outer_var"""
    outer_var = "I'm in outer"
    
    def inner_function():
        inner_var = "I'm in inner"
        print(f"Inner: {inner_var}")
        print(f"Outer (closure): {outer_var}")
        print(f"Global: {global_var}")
    
    return inner_function

# Create closure
print("=== Python Scopes and Closures ===\n")
print("--- Basic Closure ---")
closure = outer_function()
closure()

# Demonstrate nonlocal keyword
print("\n--- Counter with nonlocal ---")
def counter():
    """Creates a counter using closure and nonlocal keyword"""
    count = 0
    
    def increment():
        nonlocal count  # Required to modify outer variable
        count += 1
        return count
    
    return increment

my_counter = counter()
print(f"Counter: {my_counter()}")  # 1
print(f"Counter: {my_counter()}")  # 2
print(f"Counter: {my_counter()}")  # 3

# Demonstrate global keyword
print("\n--- Global Keyword ---")
global_counter = 0

def increment_global():
    global global_counter
    global_counter += 1
    return global_counter

print(f"Global counter: {increment_global()}")  # 1
print(f"Global counter: {increment_global()}")  # 2

# Demonstrate LEGB Rule (Local, Enclosing, Global, Built-in)
print("\n--- LEGB Rule ---")
x = "global"

def outer():
    x = "enclosing"
    
    def inner():
        x = "local"
        print(f"Local x: {x}")
    
    inner()
    print(f"Enclosing x: {x}")

outer()
print(f"Global x: {x}")

# Python scoping is function-based, not block-based
print("\n--- Function vs Block Scope ---")
if True:
    block_var = "I survive outside the if block"
print(f"Block variable: {block_var}")  # Works! Python doesn't have block scope

for i in range(3):
    loop_var = i
print(f"Loop variable after loop: {loop_var}")  # Works! i is still accessible

print("\nPython uses function scope, not block scope!")
