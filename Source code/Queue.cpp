#pragma once
#include <iostream>
#include <string>
using namespace std;

int queueArr[5];
int front = -1, rear = -1;
int qn = 5;

bool isQueueEmpty() {
    return front == -1;
}

bool isQueueFull() {
    return (rear + 1) % qn == front;
}

int queueSize() {
    if (isQueueEmpty())
        return 0;
    if (rear >= front)
        return rear - front + 1;
    return qn - front + rear + 1;
}

void enqueue(int val) {
    if (isQueueFull()) {
        cout << "Queue is Full" << endl;
        return;
    }
    if (front == -1)
        front = 0;
    rear = (rear + 1) % qn;
    queueArr[rear] = val;
}

int dequeue() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty" << endl;
        return -1;
    }
    int val = queueArr[front];
    if (front == rear) {
        front = -1;
        rear = -1;
    }
    else {
        front = (front + 1) % qn;
    }
    return val;
}

int peek() {
    if (isQueueEmpty())
        return -1;
    return queueArr[front];
}

bool inQueue(int val) {
    int i = front;
    for (int k = 0; k < queueSize(); k++) {
        if (queueArr[i] == val)
            return true;
        i = (i + 1) % qn;
    }
    return false;
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty" << endl;
        return;
    }
    cout << "Front -> ";
    int i = front;
    for (int k = 0; k < queueSize(); k++) {
        cout << queueArr[i] << " ";
        i = (i + 1) % qn;
    }
    cout << "<- Rear" << endl;
    cout << "Waiting passengers: " << queueSize() << " of " << qn << endl;
}