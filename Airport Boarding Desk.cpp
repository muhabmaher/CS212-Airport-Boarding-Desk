#include <iostream>
#include <string>
// beginning of stack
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
// end of stack
// beginning of queue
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
// end of queue
// beginning of linked list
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


void insertFlight(int id, string flightNo, string destination, string gate, int slot) {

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
// end of linked list
// beginning of binary search tree
struct PassNode {
    int id = 0;
    string passengerName;
    string flightNo;
    string seat;
    bool boarded = false;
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
// end of binary search tree
// beginning of sorting and searching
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
// end of sorting and searching
// beginning of input validation
bool lineIsEmpty() {
    while (cin.peek() == ' ' || cin.peek() == '\t')
        cin.get();
    return cin.peek() == '\n' || cin.eof();
}

int readNumber() {
    int x;
    while (true) {
        cin >> x;
        if (cin.fail() && cin.eof())
            return 0;
        if (!cin.fail() && lineIsEmpty())
            return x;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, enter a number: ";
    }
}

bool readWord(string& s) {
    cin >> s;
    if (lineIsEmpty())
        return true;
    cin.ignore(1000, '\n');
    cout << "Please enter one word only" << endl;
    return false;
}

string fixName(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (i == 0 && s[i] >= 'a' && s[i] <= 'z')
            s[i] -= 32;
        else if (i > 0 && s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 32;
    }
    return s;
}

string upperCase(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] -= 32;
    }
    return s;
}

bool validSeat(string seat) {
    int n = seat.length();
    if (n < 2 || n > 3)
        return false;
    for (int i = 0; i < n - 1; i++) {
        if (seat[i] < '0' || seat[i] > '9')
            return false;
    }
    return seat[n - 1] >= 'A' && seat[n - 1] <= 'F';
}

bool seatTaken(PassNode* r, string flightNo, string seat) {
    if (r == nullptr)
        return false;
    if (r->flightNo == flightNo && r->seat == seat)
        return true;
    return seatTaken(r->left, flightNo, seat) || seatTaken(r->right, flightNo, seat);
}

bool flightHasPasses(PassNode* r, string flightNo) {
    if (r == nullptr)
        return false;
    if (r->flightNo == flightNo)
        return true;
    return flightHasPasses(r->left, flightNo) || flightHasPasses(r->right, flightNo);
}

int countBoarded(PassNode* r) {
    if (r == nullptr)
        return 0;
    return (r->boarded ? 1 : 0) + countBoarded(r->left) + countBoarded(r->right);
}

Correction makeCorrection(int type, PassNode* p) {
    Correction c;
    c.type = type;
    c.passId = p->id;
    c.passengerName = p->passengerName;
    c.flightNo = p->flightNo;
    c.seat = p->seat;
    return c;
}

void addPass() {
    int id;
    string name, flightNo, seat;
    cout << "Enter boarding pass ID: ";
    id = readNumber();
    if (id <= 0) {
        cout << "ID must be positive" << endl;
        return;
    }
    if (searchPass(passRoot, id) != nullptr) {
        cout << "This ID already exists" << endl;
        return;
    }
    cout << "Enter passenger name: ";
    if (!readWord(name))
        return;
    cout << "Enter flight number: ";
    if (!readWord(flightNo))
        return;
    flightNo = upperCase(flightNo);
    if (searchByFlightNo(flightNo) == nullptr) {
        cout << "Flight not found" << endl;
        return;
    }
    cout << "Enter seat (like 12A): ";
    if (!readWord(seat))
        return;
    seat = upperCase(seat);
    if (!validSeat(seat)) {
        cout << "Seat must be a row number and a letter A-F" << endl;
        return;
    }
    if (seatTaken(passRoot, flightNo, seat)) {
        cout << "This seat is taken on this flight" << endl;
        return;
    }
    passRoot = insertPass(passRoot, id, fixName(name), flightNo, seat);
    cout << "Boarding pass added" << endl;
}

void findPass() {
    cout << "Enter boarding pass ID: ";
    int id = readNumber();
    PassNode* p = searchPass(passRoot, id);
    if (p == nullptr) {
        cout << "Boarding pass not found" << endl;
        return;
    }
    printPass(p);
    Flight* f = searchByFlightNo(p->flightNo);
    if (f != nullptr)
        printFlight(f);
}

void updatePass() {
    cout << "Enter boarding pass ID: ";
    int id = readNumber();
    PassNode* p = searchPass(passRoot, id);
    if (p == nullptr) {
        cout << "Boarding pass not found" << endl;
        return;
    }
    string name, seat;
    cout << "Enter new name: ";
    if (!readWord(name))
        return;
    cout << "Enter new seat: ";
    if (!readWord(seat))
        return;
    seat = upperCase(seat);
    if (!validSeat(seat)) {
        cout << "Seat must be a row number and a letter A-F" << endl;
        return;
    }
    if (seat != p->seat && seatTaken(passRoot, p->flightNo, seat)) {
        cout << "This seat is taken on this flight" << endl;
        return;
    }
    p->passengerName = fixName(name);
    p->seat = seat;
    for (int i = 0; i <= corrTop; i++) {
        if (corrArr[i].passId == id) {
            corrArr[i].passengerName = p->passengerName;
            corrArr[i].seat = p->seat;
        }
    }
    cout << "Boarding pass updated" << endl;
}

void removePass() {
    cout << "Enter boarding pass ID: ";
    int id = readNumber();
    PassNode* p = searchPass(passRoot, id);
    if (p == nullptr) {
        cout << "Boarding pass not found" << endl;
        return;
    }
    if (p->boarded) {
        cout << "Passenger already boarded, cancel boarding first" << endl;
        return;
    }
    if (inQueue(id)) {
        cout << "Passenger is waiting in the queue, cannot delete" << endl;
        return;
    }
    passRoot = deletePass(passRoot, id);
    removeFromCorrections(id);
    cout << "Boarding pass deleted" << endl;
}

void displayPasses() {
    if (passRoot == nullptr) {
        cout << "No boarding passes" << endl;
        return;
    }
    cout << "Inorder:" << endl;
    inorderPass(passRoot);
    cout << "Preorder:" << endl;
    preorderPass(passRoot);
    cout << "Postorder:" << endl;
    postorderPass(passRoot);
    cout << "Total boarding passes: " << passCount << endl;
}

void addFlight() {
    if (flightCount == maxFlights) {
        cout << "Flight list is full (" << maxFlights << " flights)" << endl;
        return;
    }
    int id, slot;
    string flightNo, destination, gate;
    cout << "Enter record ID: ";
    id = readNumber();
    if (id <= 0 || searchFlight(id) != nullptr) {
        cout << "Wrong or used record ID" << endl;
        return;
    }
    cout << "Enter flight number: ";
    if (!readWord(flightNo))
        return;
    flightNo = upperCase(flightNo);
    if (searchByFlightNo(flightNo) != nullptr) {
        cout << "This flight number already exists" << endl;
        return;
    }
    cout << "Enter destination: ";
    if (!readWord(destination))
        return;
    destination = fixName(destination);
    cout << "Enter gate (like A3): ";
    if (!readWord(gate))
        return;
    gate = upperCase(gate);
    cout << "Enter departure slot (hour 0-23): ";
    slot = readNumber();
    if (slot < 0 || slot > 23) {
        cout << "Slot must be from 0 to 23" << endl;
        return;
    }
    if (gateSlotTaken(gate, slot)) {
        cout << "This gate is taken at this slot" << endl;
        return;
    }
    insertFlight(id, flightNo, destination, gate, slot);
    cout << "Flight added" << endl;
}

void removeFlight() {
    cout << "Enter record ID: ";
    int id = readNumber();
    Flight* f = searchFlight(id);
    if (f == nullptr) {
        cout << "Flight not found" << endl;
        return;
    }
    if (flightHasPasses(passRoot, f->flightNo)) {
        cout << "Boarding passes exist for this flight, delete them first" << endl;
        return;
    }
    deleteFlight(id);
    cout << "Flight deleted" << endl;
}

void findFlight() {
    cout << "Enter record ID: ";
    int id = readNumber();
    Flight* f = searchFlight(id);
    if (f == nullptr)
        cout << "Flight not found" << endl;
    else
        printFlight(f);
}

void passengerArrived() {
    cout << "Enter boarding pass ID: ";
    int id = readNumber();
    PassNode* p = searchPass(passRoot, id);
    if (p == nullptr) {
        cout << "Boarding pass not found" << endl;
        return;
    }
    if (p->boarded) {
        cout << "Passenger already boarded" << endl;
        return;
    }
    if (inQueue(id)) {
        cout << "Passenger is already waiting" << endl;
        return;
    }
    if (isQueueFull()) {
        cout << "Queue is Full" << endl;
        return;
    }
    enqueue(id);
    cout << "Passenger added to the queue" << endl;
}

void boardNext() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty" << endl;
        return;
    }
    int id = dequeue();
    PassNode* p = searchPass(passRoot, id);
    p->boarded = true;
    cout << "Now boarding:" << endl;
    printPass(p);
    Flight* f = searchByFlightNo(p->flightNo);
    if (f != nullptr)
        printFlight(f);
    pushCorrection(makeCorrection(1, p));
}

void cancelBoarding() {
    cout << "Enter boarding pass ID: ";
    int id = readNumber();
    PassNode* p = searchPass(passRoot, id);
    if (p == nullptr) {
        cout << "Boarding pass not found" << endl;
        return;
    }
    if (!p->boarded) {
        cout << "Passenger has not boarded" << endl;
        return;
    }
    p->boarded = false;
    pushCorrection(makeCorrection(2, p));
    cout << "Boarding cancelled" << endl;
}

void enqueueFront(int val) {
    if (isQueueEmpty()) {
        front = 0;
        rear = 0;
    }
    else {
        front = (front - 1 + qn) % qn;
    }
    queueArr[front] = val;
}

void undo() {
    if (isCorrEmpty()) {
        cout << "Nothing to undo" << endl;
        return;
    }
    Correction c = peekCorrection();
    PassNode* p = searchPass(passRoot, c.passId);
    bool done = false;
    if (c.type == 1) {
        if (p == nullptr || !p->boarded)
            cout << "Cannot undo, this passenger is not boarded now" << endl;
        else if (isQueueFull())
            cout << "Cannot undo, the queue is full" << endl;
        else {
            p->boarded = false;
            enqueueFront(c.passId);
            cout << c.passengerName << " is back at the front of the queue" << endl;
            done = true;
        }
    }
    else {

        if (p == nullptr || p->boarded || inQueue(c.passId))
            cout << "Cannot undo, the passenger state changed" << endl;
        else {
            p->boarded = true;
            cout << c.passengerName << " is boarded again" << endl;
            done = true;
        }
    }
    popCorrection();
    if (!done)
        cout << "This correction is removed from the history" << endl;
}

void summary() {
    cout << "Boarding passes: " << passCount << endl;
    cout << "Boarded: " << countBoarded(passRoot) << endl;
    cout << "Flights: " << flightCount << endl;
    cout << "Waiting: " << queueSize() << endl;
    cout << "Corrections in history: " << corrSize() << endl;
    if (!isQueueEmpty())
        cout << "Next passenger: " << peek() << endl;
}
// end of input validation
// beginning of main
int main() {
    int choice;
    do {
        cout << "\n\t===========> Airport Boarding Desk <===========\n";
        cout << "                                                   \n";
        cout << "Passengers  : 1-Add  2-Search  3-Update  4-Delete  5-Display\n";
        cout << "=========================================================== \n";
        cout << "Flights : 6-Add  7-Delete  8-Search  9-Display\n";
        cout << "          10-Sort by slot  11-Search by slot\n";
        cout << "=========================================================== \n";
        cout << "Queue   : 12-Passenger arrived  13-Board next  14-Display\n";
        cout << "          15-Cancel boarding\n";
        cout << "=========================================================== \n";
        cout << "History : 16-Undo  17-Display\n";
        cout << "18-Summary  0-Exit\n";
        cout << "=========================================================== \n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1: addPass(); break;
        case 2: findPass(); break;
        case 3: updatePass(); break;
        case 4: removePass(); break;
        case 5: displayPasses(); break;
        case 6: addFlight(); break;
        case 7: removeFlight(); break;
        case 8: findFlight(); break;
        case 9: displayFlights(); break;
        case 10: displaySorted(); break;
        case 11:
            cout << "Enter slot: ";
            searchBySlot(readNumber());
            break;
        case 12: passengerArrived(); break;
        case 13: boardNext(); break;
        case 14: displayQueue(); break;
        case 15: cancelBoarding(); break;
        case 16: undo(); break;
        case 17: displayCorrections(); break;
        case 18: summary(); break;
        case 0:
            deletePassTree(passRoot);
            passRoot = nullptr;
            deleteFlightList();
            cout << "Goodbye" << endl;
            break;
        default: cout << "Invalid Choice" << endl;
        }
    } while (choice != 0);

    return 0;
}
// end of main
