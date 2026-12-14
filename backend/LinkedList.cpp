#ifndef LINKEDLIST_CPP
#define LINKEDLIST_CPP

#include "Models.cpp"

struct DonationNode {
    Donation data;
    DonationNode* next;
};

class LinkedList {
private:
    DonationNode* head;
    int count;

public:
    LinkedList() {
        head = NULL;
        count = 0;
    }

    ~LinkedList() {
        clear();
    }

    void addDonation(Donation d) {
        DonationNode* node = new DonationNode;
        node->data = d;
        node->next = NULL;

        if (head == NULL) {
            head = node;
        } else {
            DonationNode* p = head;
            while (p->next != NULL) {
                p = p->next;
            }
            p->next = node;
        }
        count++;
    }

    bool deleteDonation(int id) {
        if (head == NULL) {
            return false;
        }

        if (head->data.id == id) {
            DonationNode* temp = head;
            head = head->next;
            delete temp;
            count--;
            return true;
        }

        DonationNode* p = head;
        while (p->next != NULL && p->next->data.id != id) {
            p = p->next;
        }
        if (p->next == NULL) {
            return false;
        }

        DonationNode* temp = p->next;
        p->next = temp->next;
        delete temp;
        count--;
        return true;
    }

    Donation* findDonation(int id) {
        DonationNode* p = head;
        while (p != NULL) {
            if (p->data.id == id) {
                return &p->data;
            }
            p = p->next;
        }
        return NULL;
    }

    bool updateDonation(Donation d) {
        Donation* old = findDonation(d.id);
        if (old == NULL) {
            return false;
        }
        *old = d;
        return true;
    }

    void search(string text, string category, string status, LinkedList& result) {
        string word = lowerText(text);
        DonationNode* p = head;
        while (p != NULL) {
            Donation d = p->data;
            bool ok = containsText(lowerText(d.food + " " + d.donor), word);
            if (category != "" && d.category != category) {
                ok = false;
            }
            if (status != "" && d.status != status) {
                ok = false;
            }
            if (ok) {
                result.addDonation(d);
            }
            p = p->next;
        }
    }

    void displayDonations() {
        cout << "HEAD";
        DonationNode* p = head;
        while (p != NULL) {
            cout << " -> [" << p->data.id << " " << p->data.food << "]";
            p = p->next;
        }
        cout << " -> NULL" << endl;
    }

    int getSize() {
        return count;
    }

    DonationNode* getHead() {
        return head;
    }

    void clear() {
        while (head != NULL) {
            DonationNode* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }
};

#endif
