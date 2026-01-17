// Rust: Ownership and Borrowing Demonstration

fn main() {
    println!("=== Rust Memory Management ===\n");
    
    // 1. Ownership
    println!("--- Ownership ---");
    let s1 = String::from("Hello");
    let s2 = s1;  // s1 is moved to s2, s1 is no longer valid
    // println!("{}", s1);  // Error: value borrowed after move
    println!("s2: {}", s2);
    
    // Clone to create a deep copy
    let s3 = s2.clone();
    println!("s2: {}, s3 (cloned): {}", s2, s3);
    
    // 2. Borrowing (immutable)
    println!("\n--- Immutable Borrowing ---");
    let s4 = String::from("World");
    let len = calculate_length(&s4);  // Borrow s4 immutably
    println!("Length of '{}' is {}", s4, len);  // s4 still valid
    
    // Multiple immutable borrows are allowed
    let r1 = &s4;
    let r2 = &s4;
    println!("Multiple immutable borrows: r1={}, r2={}", r1, r2);
    
    // 3. Mutable borrowing
    println!("\n--- Mutable Borrowing ---");
    let mut s5 = String::from("Hello");
    println!("Before change: {}", s5);
    change(&mut s5);
    println!("After change: {}", s5);
    
    // Only one mutable borrow at a time
    let r3 = &mut s5;
    // let r4 = &mut s5;  // Error: cannot borrow `s5` as mutable more than once
    r3.push_str("!!");
    println!("After r3 modification: {}", s5);
    
    // 4. Dynamic allocation with Box
    println!("\n--- Heap Allocation with Box ---");
    let b = Box::new(5);
    println!("Boxed value: {}", b);
    
    // Box for recursive types
    let list = create_list();
    println!("Linked list created successfully");
    print_list(&list);
    
    // 5. Vector (dynamic array)
    println!("\n--- Vector (Dynamic Array) ---");
    let mut vec: Vec<i32> = Vec::new();
    for i in 0..5 {
        vec.push(i * 10);
    }
    println!("Vector: {:?}", vec);
    println!("Capacity: {}, Length: {}", vec.capacity(), vec.len());
    
    // Iterate with borrowing
    print!("Elements: ");
    for item in &vec {
        print!("{} ", item);
    }
    println!();
    
    // 6. Lifetimes
    println!("\n--- Lifetimes ---");
    let string1 = String::from("long string is long");
    let result;
    {
        let string2 = String::from("xyz");
        result = longest(&string1, &string2);
        println!("Longest string: {}", result);
    }
    // result would be invalid here if it referenced string2
    
    // 7. Ownership with functions
    println!("\n--- Ownership with Functions ---");
    let s6 = String::from("ownership");
    takes_ownership(s6);
    // println!("{}", s6);  // Error: s6 was moved
    
    let x = 5;
    makes_copy(x);
    println!("x is still valid: {}", x);  // Works: i32 implements Copy
    
    // 8. Returning ownership
    let s7 = gives_ownership();
    println!("Received ownership: {}", s7);
    
    let s8 = String::from("hello");
    let s9 = takes_and_gives_back(s8);
    println!("Got it back: {}", s9);
    
    // 9. Reference counting (Rc)
    println!("\n--- Reference Counting (Rc) ---");
    use std::rc::Rc;
    let rc1 = Rc::new(String::from("shared data"));
    println!("Reference count: {}", Rc::strong_count(&rc1));
    {
        let rc2 = Rc::clone(&rc1);
        println!("Reference count after clone: {}", Rc::strong_count(&rc1));
        println!("rc2: {}", rc2);
    }
    println!("Reference count after rc2 dropped: {}", Rc::strong_count(&rc1));
    
    // All memory automatically freed when variables go out of scope
    println!("\n=== All memory automatically managed - no leaks! ===");
    println!("Rust ensures memory safety at compile time!");
}

fn calculate_length(s: &String) -> usize {
    s.len()
}

fn change(s: &mut String) {
    s.push_str(", World!");
}

// Linked list using Box for recursive type
enum List {
    Cons(i32, Box<List>),
    Nil,
}

fn create_list() -> List {
    use List::{Cons, Nil};
    Cons(1, Box::new(Cons(2, Box::new(Cons(3, Box::new(Nil))))))
}

fn print_list(list: &List) {
    use List::{Cons, Nil};
    print!("List: ");
    let mut current = list;
    loop {
        match current {
            Cons(value, next) => {
                print!("{} -> ", value);
                current = next;
            }
            Nil => {
                println!("Nil");
                break;
            }
        }
    }
}

// Lifetime annotation
fn longest<'a>(x: &'a str, y: &'a str) -> &'a str {
    if x.len() > y.len() {
        x
    } else {
        y
    }
}

fn takes_ownership(s: String) {
    println!("Took ownership of: {}", s);
} // s is dropped here

fn makes_copy(x: i32) {
    println!("Made copy of: {}", x);
} // x goes out of scope, but i32 is Copy so nothing special happens

fn gives_ownership() -> String {
    String::from("given")
}

fn takes_and_gives_back(s: String) -> String {
    s
}
