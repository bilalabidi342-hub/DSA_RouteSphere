
#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

class ArrayStack {

private:

    static const int SIZE = 64;

    int arr[SIZE];
    int topIndex;

public:

    ArrayStack() {
        topIndex = -1;
    }

    bool push(int value) {

        if (topIndex == SIZE - 1) {
            return false;
        }

        topIndex++;

        arr[topIndex] = value;

        return true;
    }

    int pop() {

        if (topIndex == -1) {
            return -1;
        }

        int value = arr[topIndex];

        topIndex--;

        return value;
    }

    int peek() const {

        if (topIndex == -1) {
            return -1;
        }

        return arr[topIndex];
    }

    bool isEmpty() const {
        return topIndex == -1;
    }

    bool isFull() const {
        return topIndex == SIZE - 1;
    }

    int size() const {
        return topIndex + 1;
    }
};

#endif
