/************************************************************
 CMP2003 - Data Structures
 LAB 7 - Stacks and Queues

 Build:
 g++ -Wall --std=c++17 MainProgram.cpp -o main
************************************************************/

#include <iostream>
#include <string>
#include <cassert>

using namespace std;

// ==========================================================
// PART A - ARRAY STACK
// ==========================================================

template <class Type>
class stackType {
public:
    stackType(int stackSize = 100)
        : maxStackSize(stackSize > 0 ? stackSize : 100),
          stackTop(0),
          list(new Type[maxStackSize])
    {
    }

    ~stackType() {
        delete[] list;
    }

    stackType(const stackType&) = delete;
    stackType& operator=(const stackType&) = delete;

    void initializeStack() {
        stackTop = 0;
    }

    bool isEmptyStack() const {
        return stackTop == 0;
    }

    bool isFullStack() const {
        return stackTop == maxStackSize;
    }

    int size() const {
        return stackTop;
    }

    // Q1
    void push(const Type& newItem) {
        if (isFullStack()) {
            cerr << "Stack is full\n";
            return;
        }

        list[stackTop] = newItem;
        ++stackTop;
    }

    // Q2
    Type top() const {
        assert(!isEmptyStack());
        return list[stackTop - 1];
    }

    void pop() {
        if (isEmptyStack()) {
            cerr << "Stack is empty\n";
            return;
        }

        --stackTop;
    }

protected:
    int maxStackSize;
    int stackTop;
    Type* list;
};

// ==========================================================
// PART B - LINKED STACK
// ==========================================================

template <class Type>
struct nodeType {
    Type info;
    nodeType<Type>* link;
};

template <class Type>
class linkedStackType {
public:
    linkedStackType() : stackTop(nullptr) {
    }

    ~linkedStackType() {
        initializeStack();
    }

    linkedStackType(const linkedStackType&) = delete;
    linkedStackType& operator=(const linkedStackType&) = delete;

    void initializeStack() {
        while (stackTop != nullptr) {
            nodeType<Type>* temp = stackTop;
            stackTop = stackTop->link;
            delete temp;
        }
    }

    bool isEmptyStack() const {
        return stackTop == nullptr;
    }

    // Q3
    void push(const Type& newItem) {
        stackTop = new nodeType<Type>{newItem, stackTop};
    }

    Type top() const {
        assert(!isEmptyStack());
        return stackTop->info;
    }

    void pop() {
        if (isEmptyStack()) {
            cerr << "Stack is empty\n";
            return;
        }

        nodeType<Type>* temp = stackTop;
        stackTop = stackTop->link;
        delete temp;
    }

protected:
    nodeType<Type>* stackTop;
};

// ==========================================================
// PART C - CIRCULAR ARRAY QUEUE
// ==========================================================

template <class Type>
class queueType {
public:
    queueType(int queueSize = 100)
        : maxQueueSize(queueSize > 0 ? queueSize : 100)
    {
        list = new Type[maxQueueSize];
        initializeQueue();
    }

    ~queueType() {
        delete[] list;
    }

    queueType(const queueType&) = delete;
    queueType& operator=(const queueType&) = delete;

    void initializeQueue() {
        queueFront = 0;
        queueRear = maxQueueSize - 1;
        count = 0;
    }

    bool isEmptyQueue() const {
        return count == 0;
    }

    bool isFullQueue() const {
        return count == maxQueueSize;
    }

    int size() const {
        return count;
    }

    // Q4
    void addQueue(const Type& newItem) {
        if (isFullQueue()) {
            cerr << "Queue is full\n";
            return;
        }

        queueRear = (queueRear + 1) % maxQueueSize;
        list[queueRear] = newItem;
        ++count;
    }

    // Q5
    Type front() const {
        assert(!isEmptyQueue());
        return list[queueFront];
    }

    Type back() const {
        assert(!isEmptyQueue());
        return list[queueRear];
    }

    void deleteQueue() {
        if (isEmptyQueue()) {
            cerr << "Queue is empty\n";
            return;
        }

        queueFront = (queueFront + 1) % maxQueueSize;
        --count;
    }

protected:
    int maxQueueSize;
    int count;
    int queueFront;
    int queueRear;
    Type* list;
};

// ==========================================================
// PART D - LINKED QUEUE
// ==========================================================

template <class Type>
class linkedQueueType {
public:
    linkedQueueType()
        : queueFront(nullptr), queueRear(nullptr)
    {
    }

    ~linkedQueueType() {
        initializeQueue();
    }

    linkedQueueType(const linkedQueueType&) = delete;
    linkedQueueType& operator=(const linkedQueueType&) = delete;

    void initializeQueue() {
        while (queueFront != nullptr) {
            nodeType<Type>* temp = queueFront;
            queueFront = queueFront->link;
            delete temp;
        }

        queueRear = nullptr;
    }

    bool isEmptyQueue() const {
        return queueFront == nullptr;
    }

    Type front() const {
        assert(queueFront != nullptr);
        return queueFront->info;
    }

    Type back() const {
        assert(queueRear != nullptr);
        return queueRear->info;
    }

    // Q6
    void addQueue(const Type& newItem) {
        nodeType<Type>* newNode =
            new nodeType<Type>{newItem, nullptr};

        if (isEmptyQueue()) {
            queueFront = newNode;
        } else {
            queueRear->link = newNode;
        }

        queueRear = newNode;
    }

    void deleteQueue() {
        if (isEmptyQueue()) {
            cerr << "Queue is empty\n";
            return;
        }

        nodeType<Type>* temp = queueFront;
        queueFront = queueFront->link;

        if (queueFront == nullptr) {
            queueRear = nullptr;
        }

        delete temp;
    }

protected:
    nodeType<Type>* queueFront;
    nodeType<Type>* queueRear;
};

// ==========================================================
// PART E - APPLICATION
// ==========================================================

// Q7
bool isBalanced(const string& text) {
    linkedStackType<char> brackets;

    for (char ch : text) {
        if (ch == '(' || ch == '[' || ch == '{') {
            brackets.push(ch);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (brackets.isEmptyStack()) {
                return false;
            }

            char opening = brackets.top();

            if ((ch == ')' && opening != '(') ||
                (ch == ']' && opening != '[') ||
                (ch == '}' && opening != '{')) {
                return false;
            }

            brackets.pop();
        }
    }

    return brackets.isEmptyStack();
}

// ==========================================================
// EXAMPLE MAIN
// ==========================================================

#ifndef AUTOGRADING
int main() {
    cout << "=== Q1-Q2: array stack ===" << endl;

    stackType<int> s(5);
    s.push(10);
    s.push(20);
    s.push(30);

    cout << "pushed 10 20 30, size = "
         << s.size() << endl;

    cout << "top = " << s.top() << endl;

    s.pop();

    cout << "after pop, top = "
         << s.top() << endl;

    cout << "\n=== Q3: linked stack ===" << endl;

    linkedStackType<string> ls;
    ls.push("a");
    ls.push("b");
    ls.push("c");

    cout << "pop order (LIFO): ";

    while (!ls.isEmptyStack()) {
        cout << ls.top() << " ";
        ls.pop();
    }

    cout << endl;

    cout << "\n=== Q4-Q5: circular queue ===" << endl;

    queueType<int> q(3);
    q.addQueue(1);
    q.addQueue(2);
    q.addQueue(3);

    cout << "front / back = "
         << q.front() << " / " << q.back() << endl;

    q.deleteQueue();
    q.addQueue(4);

    cout << "after delete + add 4: front / back = "
         << q.front() << " / " << q.back() << endl;

    cout << "dequeue order (FIFO): ";

    while (!q.isEmptyQueue()) {
        cout << q.front() << " ";
        q.deleteQueue();
    }

    cout << endl;

    cout << "\n=== Q6: linked queue ===" << endl;

    linkedQueueType<int> lq;
    lq.addQueue(5);
    lq.addQueue(6);
    lq.addQueue(7);

    cout << "dequeue order (FIFO): ";

    while (!lq.isEmptyQueue()) {
        cout << lq.front() << " ";
        lq.deleteQueue();
    }

    cout << endl;

    lq.addQueue(8);

    cout << "after emptying + add 8: front / back = "
         << lq.front() << " / " << lq.back() << endl;

    cout << "\n=== Q7: isBalanced ===" << endl;

    string examples[] = {
        "{[()()]}",
        "if (a[i]) { x(); }",
        "([)]",
        "(()",
        "())"
    };

    for (const string& text : examples) {
        cout << (isBalanced(text) ? "true" : "false")
             << "  " << text << endl;
    }

    cout << "\n=== DONE ===" << endl;

    return 0;
}
#endif
