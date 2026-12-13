#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Flight {
    int id = 0;
    string flightNo;
    string destination;
    string gate;
    int slot = 0;
    Flight* next = nullptr;
};

Flight* flightHead = nullptr;
int flightCount = 0;
int maxFlights = 100;


void insertFlight(int id, string flightNo, string destination, string gate, int slot){

    Flight* newNode = new Flight;
    newNode->id = id;
    newNode->flightNo = flightNo;
    newNode->destination = destination;
    newNode->gate = gate;
    newNode->slot = slot;
    newNode->next = nullptr;

    if (flightHead == nullptr) {
        flightHead = newNode;
    }
    else {
        Flight* temp = flightHead;
        while (temp->next != nullptr)
            temp = temp->next;
        temp->next = newNode;
    }
    flightCount++;
}

Flight* searchFlight(int id) {
    Flight* temp = flightHead;
    while (temp != nullptr) {
        if (temp->id == id)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

Flight* searchByFlightNo(string flightNo) {
    Flight* temp = flightHead;
    while (temp != nullptr) {
        if (temp->flightNo == flightNo)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

bool gateSlotTaken(string gate, int slot) {
    Flight* temp = flightHead;
    while (temp != nullptr) {
        if (temp->gate == gate && temp->slot == slot)
            return true;
        temp = temp->next;
    }
    return false;
}

bool deleteFlight(int id) {
    if (flightHead == nullptr)
        return false;

    if (flightHead->id == id) {
        Flight* temp = flightHead;
        flightHead = flightHead->next;
        delete temp;
        flightCount--;
        return true;
    }


    Flight* prev = flightHead;
    Flight* cur = flightHead->next;
    while (cur != nullptr) {
        if (cur->id == id) {
            prev->next = cur->next;
            delete cur;
            flightCount--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}


void printFlight(Flight* f) {
    cout << "  Record: " << f->id << "  Flight: " << f->flightNo
        << "  To: " << f->destination << "  Gate: " << f->gate
        << "  Slot: " << f->slot << endl;
}


void displayFlights() {
    if (flightHead == nullptr) {
        cout << "No flights recorded" << endl;
        return;
    }
    Flight* temp = flightHead;
    while (temp != nullptr) {
        printFlight(temp);
        temp = temp->next;
    }
    cout << "Total flights: " << flightCount << endl;
}

void deleteFlightList() {
    while (flightHead != nullptr) {
        Flight* temp = flightHead;
        flightHead = flightHead->next;
        delete temp;
    }
    flightCount = 0;
}
