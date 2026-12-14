#ifndef PRIORITYQUEUE_CPP
#define PRIORITYQUEUE_CPP

#include "Models.cpp"

struct PriorityNode {
    int id;
    long long deadline;
    PriorityNode* next;
};

class PriorityQueue {
private:
    PriorityNode* front;

public:
    PriorityQueue() {
        front = NULL;
    }

    ~PriorityQueue() {
        clear();
    }

    void enqueue(int id, long long deadline) {
        PriorityNode* node = new PriorityNode;
        node->id = id;
        node->deadline = deadline;
        node->next = NULL;

        if (front == NULL || deadline < front->deadline) {
            node->next = front;
            front = node;
            return;
        }

        PriorityNode* p = front;
        while (p->next != NULL && p->next->deadline <= deadline) {
            p = p->next;
        }
        node->next = p->next;
        p->next = node;
    }

    bool dequeue(int& id) {
        if (front == NULL) {
            return false;
        }

        PriorityNode* temp = front;
        id = temp->id;
        front = front->next;
        delete temp;
        return true;
    }

    int peek() {
        if (front == NULL) {
            return -1;
        }
        return front->id;
    }

    bool removeById(int id) {
        if (front == NULL) {
            return false;
        }

        if (front->id == id) {
            int removed;
            return dequeue(removed);
        }

        PriorityNode* p = front;
        while (p->next != NULL && p->next->id != id) {
            p = p->next;
        }
        if (p->next == NULL) {
            return false;
        }

        PriorityNode* temp = p->next;
        p->next = temp->next;
        delete temp;
        return true;
    }

    bool isEmpty() {
        return front == NULL;
    }

    PriorityNode* getFront() {
        return front;
    }

    void clear() {
        int id;
        while (dequeue(id)) {
        }
    }
};

#endif
