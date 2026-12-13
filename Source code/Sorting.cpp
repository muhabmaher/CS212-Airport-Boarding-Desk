#pragma once
#include <iostream>
#include <string>
using namespace std;
#include "Linkedlist.cpp"

Flight* arr[100];
int arrSize = 0;

void copyList() {
    arrSize = 0;
    Flight* temp = flightHead;
    while (temp != nullptr && arrSize < 100) {
        arr[arrSize] = temp;
        arrSize++;
        temp = temp->next;
    }
}

void bubbleSort() {
    for (int i = 0; i < arrSize - 1; i++) {
        for (int j = 0; j < arrSize - i - 1; j++) {
            if (arr[j]->slot > arr[j + 1]->slot) {
                Flight* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int binarySearch(int slot) {
    int low = 0, high = arrSize - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid]->slot == slot)
            return mid;
        else if (arr[mid]->slot < slot)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

void displaySorted() {
    if (flightHead == nullptr) {
        cout << "No flights recorded" << endl;
        return;
    }
    copyList();
    bubbleSort();
    cout << "Flights sorted by slot:" << endl;
    for (int i = 0; i < arrSize; i++)
        printFlight(arr[i]);
}

void searchBySlot(int slot) {
    copyList();
    bubbleSort();
    int index = binarySearch(slot);
    if (index == -1) {
        cout << "No flight in slot " << slot << endl;
        return;
    }
    while (index > 0 && arr[index - 1]->slot == slot)
        index--;
    while (index < arrSize && arr[index]->slot == slot) {
        printFlight(arr[index]);
        index++;
    }
}