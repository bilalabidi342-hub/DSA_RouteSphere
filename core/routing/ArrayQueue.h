
#ifndef ARRAY_QUEUE_H
#define ARRAY_QUEUE_H

class ArrayQueue {

private:

    static const int SIZE = 64;

    int arr[SIZE];
    int front;
    int rear;
    int count;

public:

    ArrayQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool enqueue(int value) {

        if (count == SIZE) {
            return false;
        }

        rear = (rear + 1) % SIZE;

        arr[rear] = value;

        count++;

        return true;
    }

    int dequeue() {

        if (count == 0) {
            return -1;
        }

        int value = arr[front];

        front = (front + 1) % SIZE;

        count--;

        return value;
    }

    int peek() const {

        if (count == 0) {
            return -1;
        }

        return arr[front];
    }

    bool isEmpty() const {
        return count == 0;
    }

    bool isFull() const {
        return count == SIZE;
    }

    int size() const {
        return count;
    }
};

#endif
