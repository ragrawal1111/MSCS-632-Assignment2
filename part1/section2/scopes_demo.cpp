// C++: Scopes and Closures Demonstration
#include <iostream>
#include <functional>
#include <string>
#include <vector>
using namespace std;

// Global scope
string globalVar = "I'm global";

// Lambda (C++11 closure equivalent)
function<void()> outerFunction()
{
    string outerVar = "I'm in outer";

    // Lambda capturing outerVar by value
    auto innerFunction = [outerVar]()
    {
        string innerVar = "I'm in inner";
        cout << "Inner: " << innerVar << endl;
        cout << "Outer (captured by value): " << outerVar << endl;
        cout << "Global: " << globalVar << endl;
    };

    return innerFunction;
}

// Counter using lambda with mutable capture
function<int()> createCounter()
{
    int count = 0;

    // Capture by value with mutable to allow modification
    return [count]() mutable
    {
        return ++count;
    };
}

// Demonstrate different capture modes
void demonstrateCapturesModes()
{
    cout << "\n--- Lambda Capture Modes ---" << endl;

    int x = 10;
    int y = 20;

    // Capture by value [=]
    auto captureByValue = [=]()
    {
        cout << "Captured by value: x=" << x << ", y=" << y << endl;
        // x = 5;  // Error: cannot modify
    };

    // Capture by reference [&]
    auto captureByRef = [&]()
    {
        x = 100;
        y = 200;
        cout << "Modified by reference: x=" << x << ", y=" << y << endl;
    };

    // Mixed capture
    auto mixedCapture = [x, &y]()
    {
        // x is by value (read-only)
        // y is by reference (modifiable)
        y = 300;
        cout << "Mixed capture: x=" << x << " (value), y=" << y << " (ref)" << endl;
    };

    cout << "Original: x=" << x << ", y=" << y << endl;
    captureByValue();
    cout << "After captureByValue: x=" << x << ", y=" << y << endl;
    captureByRef();
    cout << "After captureByRef: x=" << x << ", y=" << y << endl;
    mixedCapture();
    cout << "After mixedCapture: x=" << x << ", y=" << y << endl;
}

// Block scope demonstration
void demonstrateBlockScope()
{
    cout << "\n--- Block Scope ---" << endl;

    int outer = 1;
    cout << "Outer scope: outer=" << outer << endl;

    {
        int inner = 2;
        int outer = 10; // Shadows outer variable
        cout << "Inner block: inner=" << inner << ", outer=" << outer << " (shadowed)" << endl;
    }
    // inner is no longer accessible here
    cout << "Back to outer scope: outer=" << outer << endl;

    // Loop scope
    for (int i = 0; i < 3; i++)
    {
        int loopVar = i * 10;
        cout << "Loop iteration " << i << ": loopVar=" << loopVar << endl;
    }
    // i and loopVar are no longer accessible here
}

// Static local variables
void demonstrateStaticLocal()
{
    cout << "\n--- Static Local Variables ---" << endl;

    auto counter = []()
    {
        static int count = 0; // Persists across calls
        return ++count;
    };

    cout << "Static counter: " << counter() << endl; // 1
    cout << "Static counter: " << counter() << endl; // 2
    cout << "Static counter: " << counter() << endl; // 3
}

// Namespace scope
namespace MyNamespace
{
    int value = 42;

    void printValue()
    {
        cout << "Namespace value: " << value << endl;
    }
}

int main()
{
    cout << "=== C++ Scopes and Closures ===\n"
         << endl;

    // Basic closure with lambda
    cout << "--- Basic Closure ---" << endl;
    auto closure = outerFunction();
    closure();

    // Counter demonstration
    cout << "\n--- Counter with Closure ---" << endl;
    auto myCounter = createCounter();
    cout << "Counter: " << myCounter() << endl; // 1
    cout << "Counter: " << myCounter() << endl; // 2
    cout << "Counter: " << myCounter() << endl; // 3

    // Different capture modes
    demonstrateCapturesModes();

    // Block scope
    demonstrateBlockScope();

    // Static local
    demonstrateStaticLocal();

    // Namespace
    cout << "\n--- Namespace Scope ---" << endl;
    MyNamespace::printValue();
    cout << "Direct access: " << MyNamespace::value << endl;

    // Loop closure with vector of lambdas
    cout << "\n--- Loop Closure (Correct with capture by value) ---" << endl;
    vector<function<void()>> funcs;
    for (int i = 0; i < 3; i++)
    {
        funcs.push_back([i]() { // Capture i by value
            cout << "Lambda " << i << endl;
        });
    }
    for (auto &f : funcs)
    {
        f();
    }

    cout << "\nC++ has block scope and uses lambdas for closures (C++11+)!" << endl;

    return 0;
}
