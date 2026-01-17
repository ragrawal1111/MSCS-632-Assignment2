// JavaScript: Scopes and Closures Demonstration

// Global scope
const globalVar = "I'm global";

console.log("=== JavaScript Scopes and Closures ===\n");

// Basic closure demonstration
function outerFunction() {
    let outerVar = "I'm in outer";

    function innerFunction() {
        let innerVar = "I'm in inner";
        console.log(`Inner: ${innerVar}`);
        console.log(`Outer (closure): ${outerVar}`);
        console.log(`Global: ${globalVar}`);
    }

    return innerFunction;
}

// Create closure
console.log("--- Basic Closure ---");
const closure = outerFunction();
closure();

// Demonstrate var vs let vs const
console.log("\n--- var vs let vs const ---");
function demonstrateHoisting() {
    console.log("var before declaration:", varVariable);  // undefined (hoisted)
    // console.log(letVariable);  // ReferenceError: Cannot access before initialization

    var varVariable = "I'm var";
    let letVariable = "I'm let";
    const constVariable = "I'm const";

    console.log("var after declaration:", varVariable);
    console.log("let after declaration:", letVariable);
    console.log("const after declaration:", constVariable);
}
demonstrateHoisting();

// Block scope demonstration
console.log("\n--- Block Scope (let/const) vs Function Scope (var) ---");
function demonstrateBlockScope() {
    if (true) {
        var varInBlock = "var survives outside block";
        let letInBlock = "let stays in block";
        const constInBlock = "const stays in block";
    }
    console.log("var outside block:", varInBlock);  // Works!
    // console.log(letInBlock);   // ReferenceError
    // console.log(constInBlock); // ReferenceError
}
demonstrateBlockScope();

// Loop closure problem with var
console.log("\n--- Loop Closure Problem (var) ---");
var funcsVar = [];
for (var i = 0; i < 3; i++) {
    funcsVar.push(function () {
        console.log("var i:", i);
    });
}
console.log("All functions print 3 (shared variable):");
funcsVar.forEach(f => f());

// Loop closure solution with let
console.log("\n--- Loop Closure Solution (let) ---");
var funcsLet = [];
for (let j = 0; j < 3; j++) {
    funcsLet.push(function () {
        console.log("let j:", j);
    });
}
console.log("Functions print 0, 1, 2 (block-scoped):");
funcsLet.forEach(f => f());

// Counter with closure
console.log("\n--- Counter with Closure ---");
function createCounter() {
    let count = 0;

    return {
        increment: function () {
            return ++count;
        },
        decrement: function () {
            return --count;
        },
        get: function () {
            return count;
        }
    };
}

const myCounter = createCounter();
console.log(`Counter: ${myCounter.increment()}`);  // 1
console.log(`Counter: ${myCounter.increment()}`);  // 2
console.log(`Counter: ${myCounter.decrement()}`);  // 1
console.log(`Get count: ${myCounter.get()}`);      // 1

// IIFE (Immediately Invoked Function Expression)
console.log("\n--- IIFE Pattern ---");
const module = (function () {
    let privateVar = "I'm private";

    return {
        getPrivate: function () {
            return privateVar;
        },
        setPrivate: function (value) {
            privateVar = value;
        }
    };
})();

console.log("Private via getter:", module.getPrivate());
module.setPrivate("Modified");
console.log("After modification:", module.getPrivate());

console.log("\nJavaScript has function scope (var) and block scope (let/const)!");
