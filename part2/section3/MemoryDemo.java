// Java: Garbage Collection Demonstration

import java.lang.ref.WeakReference;
import java.util.ArrayList;
import java.util.List;

public class MemoryDemo {
    private static int objectCount = 0;
    private int id;
    private byte[] data;
    
    public MemoryDemo(int size) {
        this.id = ++objectCount;
        this.data = new byte[size];
        System.out.println("Created object " + id + " with " + size + " bytes");
    }
    
    @Override
    protected void finalize() {
        System.out.println("Object " + id + " is being garbage collected");
    }
    
    public int getId() {
        return id;
    }
    
    public static void main(String[] args) throws InterruptedException {
        System.out.println("=== Java Garbage Collection ===\n");
        
        Runtime runtime = Runtime.getRuntime();
        
        // 1. Initial memory state
        System.out.println("--- Initial Memory State ---");
        printMemoryInfo(runtime);
        
        // 2. Create objects
        System.out.println("\n--- Creating Objects ---");
        MemoryDemo obj1 = new MemoryDemo(1024 * 100);  // 100 KB
        MemoryDemo obj2 = new MemoryDemo(1024 * 200);  // 200 KB
        MemoryDemo obj3 = new MemoryDemo(1024 * 300);  // 300 KB
        
        System.out.println("\n--- Memory After Object Creation ---");
        printMemoryInfo(runtime);
        
        // 3. Objects are strongly referenced - won't be collected
        System.out.println("\n--- Requesting GC (objects still referenced) ---");
        System.gc();
        Thread.sleep(500);
        printMemoryInfo(runtime);
        
        // 4. Remove references (make eligible for GC)
        System.out.println("\n--- Removing References to obj1 and obj2 ---");
        obj1 = null;
        obj2 = null;
        
        // 5. Request garbage collection
        System.out.println("\n--- Requesting Garbage Collection ---");
        System.gc();
        Thread.sleep(1000);  // Give GC time to run
        
        System.out.println("\n--- Memory After GC ---");
        printMemoryInfo(runtime);
        
        // 6. Weak references demonstration
        System.out.println("\n--- Weak References ---");
        MemoryDemo strongRef = new MemoryDemo(1024 * 50);
        WeakReference<MemoryDemo> weakRef = new WeakReference<>(strongRef);
        
        System.out.println("Before nulling strong ref: weakRef.get() = " + 
                          (weakRef.get() != null ? "Object " + weakRef.get().getId() : "null"));
        
        strongRef = null;  // Remove strong reference
        System.gc();
        Thread.sleep(500);
        
        System.out.println("After GC: weakRef.get() = " + 
                          (weakRef.get() != null ? "Object " + weakRef.get().getId() : "null (collected)"));
        
        // 7. Create many objects to trigger GC
        System.out.println("\n--- Creating Many Objects (Stress Test) ---");
        long startMem = runtime.totalMemory() - runtime.freeMemory();
        
        for (int i = 0; i < 100; i++) {
            @SuppressWarnings("unused")
            byte[] temp = new byte[1024 * 100];  // 100 KB each, immediately eligible for GC
        }
        
        System.out.println("\n--- Memory After Creating 100 Objects ---");
        printMemoryInfo(runtime);
        
        System.gc();
        Thread.sleep(500);
        
        System.out.println("\n--- Memory After GC ---");
        printMemoryInfo(runtime);
        
        // 8. ArrayList memory management
        System.out.println("\n--- ArrayList Memory Management ---");
        List<MemoryDemo> list = new ArrayList<>();
        for (int i = 0; i < 5; i++) {
            list.add(new MemoryDemo(1024 * 10));
        }
        printMemoryInfo(runtime);
        
        list.clear();  // Remove references
        System.out.println("\nAfter list.clear():");
        System.gc();
        Thread.sleep(500);
        printMemoryInfo(runtime);
        
        // 9. Memory pool information
        System.out.println("\n--- JVM Memory Pools ---");
        System.out.println("Max Memory: " + runtime.maxMemory() / 1024 / 1024 + " MB");
        System.out.println("Total Memory: " + runtime.totalMemory() / 1024 / 1024 + " MB");
        System.out.println("Free Memory: " + runtime.freeMemory() / 1024 / 1024 + " MB");
        
        System.out.println("\n=== Java automatically manages memory via Garbage Collection! ===");
        System.out.println("Key points:");
        System.out.println("- Objects are allocated on the heap");
        System.out.println("- GC runs automatically when needed");
        System.out.println("- System.gc() is just a suggestion, not a command");
        System.out.println("- Weak references allow GC even when referenced");
        System.out.println("- No manual deallocation needed (no delete/free)");
    }
    
    private static void printMemoryInfo(Runtime runtime) {
        long total = runtime.totalMemory();
        long free = runtime.freeMemory();
        long used = total - free;
        
        System.out.println("Total Memory: " + total / 1024 + " KB");
        System.out.println("Free Memory:  " + free / 1024 + " KB");
        System.out.println("Used Memory:  " + used / 1024 + " KB");
    }
}
