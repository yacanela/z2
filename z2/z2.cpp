#include <iostream>
#include <stdexcept>

using namespace std;

class CircularBuffer {
private:
    int* buffer;
    int capacity;
    int head;
    int tail;
    int count;

public:
    CircularBuffer(int size) : capacity(size), head(0), tail(0), count(0) {
        if (size <= 0) throw invalid_argument("Size must be greater than 0");
        buffer = new int[capacity];
    }

    ~CircularBuffer() {
        delete[] buffer;
    }

    // Add to the end (overflow exception)
    void push(int value) {
        if (count == capacity) throw overflow_error("Buffer overflow");
        buffer[tail] = value;
        tail = (tail + 1) % capacity;
        count++;
    }

    // Take from the beginning (underflow exception)
    int pop() {
        if (isEmpty()) throw underflow_error("Buffer is empty");
        int value = buffer[head];
        head = (head + 1) % capacity;
        count--;
        return value;
    }

    // Get from the beginning without removal
    int peek() const {
        if (isEmpty()) throw underflow_error("Buffer is empty");
        return buffer[head];
    }

    int size() const { return count; }

    bool isEmpty() const { return count == 0; }

    void makeEmpty() {
        head = 0;
        tail = 0;
        count = 0;
    }

    friend class BufferIterator;
};

class BufferIterator {
private:
    const CircularBuffer& target;
    int currentIndex;
    int stepsTaken;

public:
    BufferIterator(const CircularBuffer& buffer) : target(buffer) {
        start();
    }

    void start() {
        currentIndex = target.head;
        stepsTaken = 0;
    }

    void next() {
        if (!finish()) {
            currentIndex = (currentIndex + 1) % target.capacity;
            stepsTaken++;
        }
    }

    bool finish() const {
        return stepsTaken >= target.size();
    }

    int getValue() const {
        if (finish()) throw out_of_range("Iteration finished");
        return target.buffer[currentIndex];
    }
};

int main() {
    try {
        cout << "--- Initializing Buffer (size 3) ---" << endl;
        CircularBuffer cb(3);

        cout << "Adding 10, 20, 30..." << endl;
        cb.push(10);
        cb.push(20);
        cb.push(30);

        cout << "Current size: " << cb.size() << endl;
        cout << "Peek front: " << cb.peek() << endl;

        cout << "\n--- Testing Iterator ---" << endl;
        BufferIterator it(cb);
        for (it.start(); !it.finish(); it.next()) {
            cout << "Iteration value: " << it.getValue() << endl;
        }

        cout << "\n--- Testing Exceptions ---" << endl;
        try {
            cb.push(40); // Should fail
        }
        catch (const overflow_error& e) {
            cout << "Caught: " << e.what() << " (Expected)" << endl;
        }

        cout << "\n--- Testing Circular Logic ---" << endl;
        cout << "Popped: " << cb.pop() << endl; // Removes 10
        cout << "Adding 40..." << endl;
        cb.push(40); // 40 should now be at the end

        cout << "Buffer contents: ";
        for (it.start(); !it.finish(); it.next()) {
            cout << it.getValue() << " ";
        }
        cout << endl;

        cout << "\n--- Clearing Buffer ---" << endl;
        cb.makeEmpty();
        cout << "Is empty: " << (cb.isEmpty() ? "True" : "False") << endl;

    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
