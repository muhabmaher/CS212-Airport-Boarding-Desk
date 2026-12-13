#pragma once
#include <iostream>
#include <string>
using namespace std;

struct PassNode {
    int id = 0;
    string passengerName;
    string flightNo;
    string seat;
    bool boarded=false;
    PassNode* left = nullptr;
    PassNode* right = nullptr;
};

PassNode* passRoot = nullptr;
int passCount = 0;


PassNode* createPassNode(int id, string passengerName, string flightNo, string seat) {
    PassNode* n = new PassNode;
    n->id = id;
    n->passengerName = passengerName;
    n->flightNo = flightNo;
    n->seat = seat;
    n->boarded = false;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

PassNode* insertPass(PassNode* r, int id, string passengerName, string flightNo, string seat) {
    if (r == nullptr) {
        passCount++;

        return createPassNode(id, passengerName, flightNo, seat);
    }
    if (id < r->id)
        r->left = insertPass(r->left, id, passengerName, flightNo, seat);
    else if (id > r->id)
        r->right = insertPass(r->right, id, passengerName, flightNo, seat);

    else
        cout << "  Boarding pass ID " << id << " already exists.\n";
    return r;
}

PassNode* searchPass(PassNode* r, int id) {
    if (r == nullptr || r->id == id)
        return r;
    if (id < r->id)
        return searchPass(r->left, id);
    return searchPass(r->right, id);
}



PassNode* findMinPass(PassNode* r) {
    while (r->left != nullptr)
        r = r->left;
    return r;
}

PassNode* deletePass(PassNode* r, int id) {
    if (r == nullptr)

        return r;
    if (id < r->id)
        r->left = deletePass(r->left, id);
    else if (id > r->id)
        r->right = deletePass(r->right, id);
    else {
        if (r->left == nullptr) {
            PassNode* temp = r->right;
            delete r;
            passCount--;
            return temp;
        }

        if (r->right == nullptr) {
            PassNode* temp = r->left;


            delete r;
            passCount--;

            return temp;

        }
        
        PassNode* temp = findMinPass(r->right);

        r->id = temp->id;

        r->passengerName = temp->passengerName;

        r->flightNo = temp->flightNo;

        r->seat = temp->seat;

        passCount++;

        r->right = deletePass(r->right, temp->id);
    }
    return r;
}

void printPass(PassNode* p) {
    cout << "  ID: " << p->id << "  Passenger: " << p->passengerName
        << "  Flight: " << p->flightNo << "  Seat: " << p->seat << endl;
}

void inorderPass(PassNode* r) {
    if (r == nullptr) return;
    inorderPass(r->left);
    printPass(r);
    inorderPass(r->right);
}

void preorderPass(PassNode* r) {
    if (r == nullptr) return;
    printPass(r);
    preorderPass(r->left);
    preorderPass(r->right);
}

void postorderPass(PassNode* r) {
    if (r == nullptr) return;
    postorderPass(r->left);
    postorderPass(r->right);
    printPass(r);
}

void deletePassTree(PassNode* r) {
    if (r == nullptr) return;
    deletePassTree(r->left);
    deletePassTree(r->right);
    delete r;
}