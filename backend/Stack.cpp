#ifndef STACK_CPP
#define STACK_CPP

#include "Models.cpp"

const int MAX_ACTIONS = 100;
const int ACTION_ADD = 1;
const int ACTION_EDIT = 2;
const int ACTION_DELETE = 3;

struct Action {
    int type;
    Donation donation;
    string text;
};

class Stack {
private:
    Action items[MAX_ACTIONS];
    int top;

public:
    Stack() {
        top = -1;
    }

    bool push(Action a) {
        if (isFull()) {
            return false;
        }
        top++;
        items[top] = a;
        return true;
    }

    bool pop(Action& a) {
        if (isEmpty()) {
            return false;
        }
        a = items[top];
        top--;
        return true;
    }

    bool peek(Action& a) {
        if (isEmpty()) {
            return false;
        }
        a = items[top];
        return true;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == MAX_ACTIONS - 1;
    }

    int getSize() {
        return top + 1;
    }

    void clear() {
        top = -1;
    }
};

#endif
