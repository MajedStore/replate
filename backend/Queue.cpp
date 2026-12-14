#ifndef QUEUE_CPP
#define QUEUE_CPP

#include "Models.cpp"

struct RequestNode {
    FoodRequest data;
    RequestNode* next;
};

class Queue {
private:
    RequestNode* front;
    RequestNode* rear;
    int count;

public:
    Queue() {
        front = NULL;
        rear = NULL;
        count = 0;
    }

    ~Queue() {
        clear();
    }

    void enqueue(FoodRequest r) {
        RequestNode* node = new RequestNode;
        node->data = r;
        node->next = NULL;

        if (rear == NULL) {
            front = node;
            rear = node;
        } else {
            rear->next = node;
            rear = node;
        }
        count++;
    }

    bool dequeue(FoodRequest& r) {
        if (front == NULL) {
            return false;
        }

        RequestNode* temp = front;
        r = temp->data;
        front = front->next;
        if (front == NULL) {
            rear = NULL;
        }
        delete temp;
        count--;
        return true;
    }

    FoodRequest* peek() {
        if (front == NULL) {
            return NULL;
        }
        return &front->data;
    }

    bool isEmpty() {
        return front == NULL;
    }

    int getSize() {
        return count;
    }

    bool removeById(int id, FoodRequest& removed) {
        bool found = false;
        int n = count;
        FoodRequest r;
        for (int i = 0; i < n; i++) {
            dequeue(r);
            if (r.id == id) {
                removed = r;
                found = true;
            } else {
                enqueue(r);
            }
        }
        return found;
    }

    RequestNode* getFront() {
        return front;
    }

    void clear() {
        FoodRequest r;
        while (dequeue(r)) {
        }
    }
};

#endif
