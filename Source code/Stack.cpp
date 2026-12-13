#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Correction {
    int type = 0;
    int passId = 0;
    string passengerName;
    string flightNo;
    string seat;
};

Correction corrArr[10];
int corrTop = -1;
int corrCap = 10;

bool isCorrEmpty() {
    return corrTop == -1;
}

bool isCorrFull() {
    return corrTop == corrCap - 1;
}

int corrSize() {
    return corrTop + 1;
}

void removeOldestCorrection() {
    if (isCorrEmpty())
        return;
    for (int i = 0; i < corrTop; i++)
        corrArr[i] = corrArr[i + 1];
    corrTop--;
    cout << "History is full, the oldest correction is removed" << endl;
}


void pushCorrection(Correction c) {
    if (isCorrFull())
        removeOldestCorrection();
    corrTop++;
    corrArr[corrTop] = c;
}

Correction popCorrection() {
    Correction c;
    if (isCorrEmpty()) {
        cout << "Stack Underflow" << endl;
        return c;
    }
    c = corrArr[corrTop];
    corrTop--;
    return c;
}

Correction peekCorrection() {
    Correction c;
    if (isCorrEmpty()) {
        cout << "Stack is Empty" << endl;
        return c;
    }
    return corrArr[corrTop];
}


void removeFromCorrections(int passId) {
    int k = 0;
    for (int i = 0; i <= corrTop; i++) {
        if (corrArr[i].passId != passId) {
            corrArr[k] = corrArr[i];
            k++;
        }
    }
    corrTop = k - 1;
}

void displayCorrections() {
    if (isCorrEmpty()) {
        cout << "History is empty" << endl;
        return;
    }
    for (int i = corrTop; i >= 0; i--) {
        if (corrArr[i].type == 1)
            cout << "  Board  ";
        else
            cout << "  Cancel ";
        cout << "pass " << corrArr[i].passId << " (" << corrArr[i].passengerName
            << ", flight " << corrArr[i].flightNo << ", seat " << corrArr[i].seat << ")" << endl;
    }
    cout << "Corrections: " << corrSize() << " of " << corrCap << endl;
}
