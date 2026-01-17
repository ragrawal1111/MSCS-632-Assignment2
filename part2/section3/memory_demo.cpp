// C++: Manual Memory Management Demonstration
#include <iostream>
#include <cstring>
#include <memory>
#include <vector>
using namespace std;

class MemoryDemo
{
private:
    int id;
    char *data;
    size_t size;
    static int objectCount;

public:
    // Constructor - allocates memory
    MemoryDemo(size_t bytes)
    {
        id = ++objectCount;
        size = bytes;
        data = new char[bytes]; // Manual heap allocation
        memset(data, 0, bytes);
        cout << "Created object " << id << " with " << bytes << " bytes" << endl;
    }

    // Destructor - deallocates memory
    ~MemoryDemo()
    {
        delete[] data; // Manual deallocation - MUST match new[]
        cout << "Destroyed object " << id << " (freed " << size << " bytes)" << endl;
    }

    // Copy constructor (Rule of Three/Five)
    MemoryDemo(const MemoryDemo &other)
    {
        id = ++objectCount;
        size = other.size;
        data = new char[size];          // Allocate new memory
        memcpy(data, other.data, size); // Deep copy
        cout << "Copy constructed object " << id << " from object " << other.id << endl;
    }

    // Copy assignment operator
    MemoryDemo &operator=(const MemoryDemo &other)
    {
        if (this != &other)
        {
            delete[] data; // Free existing memory
            size = other.size;
            data = new char[size];
            memcpy(data, other.data, size);
            cout << "Copy assigned to object " << id << " from object " << other.id << endl;
        }
        return *this;
    }

    // Move constructor (C++11)
    MemoryDemo(MemoryDemo &&other) noexcept
    {
        id = ++objectCount;
        size = other.size;
        data = other.data;    // Steal the pointer
        other.data = nullptr; // Prevent double deletion
        other.size = 0;
        cout << "Move constructed object " << id << endl;
    }

    void printInfo() const
    {
        cout << "Object " << id << ": " << size << " bytes at address " << static_cast<void *>(data) << endl;
    }

    int getId() const { return id; }
};

int MemoryDemo::objectCount = 0;

// Demonstrates stack vs heap allocation
void demonstrateStackVsHeap()
{
    cout << "\n--- Stack vs Heap Memory ---" << endl;

    // Stack allocation (automatic)
    int stackArray[5] = {1, 2, 3, 4, 5};
    cout << "Stack array at: " << stackArray << endl;

    // Heap allocation (manual)
    int *heapArray = new int[5];
    for (int i = 0; i < 5; i++)
    {
        heapArray[i] = (i + 1) * 10;
    }
    cout << "Heap array at: " << heapArray << endl;
    cout << "Heap values: ";
    for (int i = 0; i < 5; i++)
    {
        cout << heapArray[i] << " ";
    }
    cout << endl;

    delete[] heapArray; // MUST free heap memory
    cout << "Heap array freed" << endl;
    // Stack array automatically freed when function returns
}

// Demonstrates memory leak
void demonstrateMemoryLeak()
{
    cout << "\n--- Memory Leak Example ---" << endl;

    int *leakyPointer = new int[100];
    cout << "Allocated 100 integers at: " << leakyPointer << endl;
    cout << "WARNING: Intentionally NOT freeing this memory (memory leak!)" << endl;
    // delete[] leakyPointer;  // Commented out - THIS IS A MEMORY LEAK!
}

// Demonstrates dangling pointer
void demonstrateDanglingPointer()
{
    cout << "\n--- Dangling Pointer Example ---" << endl;

    int *ptr = new int(42);
    cout << "Allocated: " << *ptr << " at " << ptr << endl;

    delete ptr;
    cout << "Memory freed - ptr is now a DANGLING POINTER" << endl;
    // cout << *ptr << endl;  // DANGEROUS: Undefined behavior!

    ptr = nullptr; // Good practice: nullify after delete
    cout << "Set to nullptr for safety" << endl;
}

// Demonstrates double delete
void demonstrateDoubleDelete()
{
    cout << "\n--- Double Delete Prevention ---" << endl;

    int *ptr = new int(100);
    cout << "Allocated: " << *ptr << endl;

    delete ptr;
    ptr = nullptr; // Prevents double delete

    // Safe because deleting nullptr is a no-op
    delete ptr; // This is safe (deleting nullptr)
    cout << "Second delete on nullptr is safe" << endl;
}

// Demonstrates smart pointers (modern C++)
void demonstrateSmartPointers()
{
    cout << "\n--- Smart Pointers (Modern C++) ---" << endl;

    // unique_ptr - single ownership
    cout << "\nunique_ptr:" << endl;
    {
        unique_ptr<MemoryDemo> uptr = make_unique<MemoryDemo>(256);
        uptr->printInfo();
        // Memory automatically freed when uptr goes out of scope
    }
    cout << "unique_ptr went out of scope - memory freed" << endl;

    // shared_ptr - shared ownership with reference counting
    cout << "\nshared_ptr:" << endl;
    shared_ptr<MemoryDemo> sptr1 = make_shared<MemoryDemo>(512);
    cout << "Reference count: " << sptr1.use_count() << endl;
    {
        shared_ptr<MemoryDemo> sptr2 = sptr1; // Share ownership
        cout << "Reference count after sharing: " << sptr1.use_count() << endl;
    }
    cout << "Reference count after sptr2 destroyed: " << sptr1.use_count() << endl;
    // Memory freed when last shared_ptr is destroyed

    // weak_ptr - non-owning reference
    cout << "\nweak_ptr:" << endl;
    weak_ptr<MemoryDemo> wptr = sptr1;
    cout << "weak_ptr expired? " << (wptr.expired() ? "yes" : "no") << endl;
    if (auto locked = wptr.lock())
    {
        locked->printInfo();
    }
}

// Demonstrates RAII (Resource Acquisition Is Initialization)
void demonstrateRAII()
{
    cout << "\n--- RAII Pattern ---" << endl;

    {
        cout << "Entering scope..." << endl;
        MemoryDemo obj(1024);
        obj.printInfo();
        cout << "Leaving scope..." << endl;
    } // Destructor automatically called here
    cout << "Object destroyed automatically (RAII)" << endl;
}

// Demonstrates array allocation pitfalls
void demonstrateArrayAllocation()
{
    cout << "\n--- Array Allocation ---" << endl;

    // Single object
    int *single = new int(5);
    delete single; // Use delete for single object

    // Array of objects
    int *array = new int[5];
    delete[] array; // MUST use delete[] for arrays

    cout << "Remember: new/delete for single, new[]/delete[] for arrays!" << endl;
}

int main()
{
    cout << "=== C++ Manual Memory Management ===\n"
         << endl;

    // Basic object lifecycle
    cout << "--- Object Lifecycle ---" << endl;
    {
        MemoryDemo obj1(1024);
        MemoryDemo obj2(2048);
        obj1.printInfo();
        obj2.printInfo();
    }
    cout << "Objects automatically destroyed (RAII)" << endl;

    demonstrateStackVsHeap();
    demonstrateMemoryLeak();
    demonstrateDanglingPointer();
    demonstrateDoubleDelete();
    demonstrateArrayAllocation();
    demonstrateSmartPointers();
    demonstrateRAII();

    cout << "\n=== Summary ===" << endl;
    cout << "C++ requires manual memory management!" << endl;
    cout << "Key rules:" << endl;
    cout << "1. Every 'new' needs a matching 'delete'" << endl;
    cout << "2. Every 'new[]' needs a matching 'delete[]'" << endl;
    cout << "3. Set pointers to nullptr after delete" << endl;
    cout << "4. Use smart pointers when possible (unique_ptr, shared_ptr)" << endl;
    cout << "5. Follow RAII principle for exception safety" << endl;
    cout << "6. Implement Rule of Three/Five for classes with resources" << endl;

    return 0;
}
