#ifndef FOODMATCHING_CPP
#define FOODMATCHING_CPP

#include "Models.cpp"
#include "LinkedList.cpp"
#include "Queue.cpp"
#include "PriorityQueue.cpp"
#include "Stack.cpp"
#include "Graph.cpp"

struct MatchResult {
    bool success;
    int donationId;
    int requestId;
    string receiver;
    int position;
    int quantity;
    int distance;
    int donationLeft;
    int requestLeft;
    string route;
    string reason;

    MatchResult() {
        success = false;
        donationId = -1;
        requestId = -1;
        position = 0;
        quantity = 0;
        distance = 0;
        donationLeft = 0;
        requestLeft = 0;
    }
};

struct Replate {
    LinkedList donations;
    PriorityQueue priority;
    Queue requests;
    Queue history;
    Stack undo;
    Graph graph;

    Distribution distributions[MAX_DISTRIBUTIONS];
    int distributionCount;
    int nextDonationId;
    int nextRequestId;

    MatchResult results[MAX_RESULTS];
    int resultCount;
    int lostResults;

    Replate() {
        distributionCount = 0;
        nextDonationId = 1;
        nextRequestId = 1;
        resultCount = 0;
        lostResults = 0;
    }
};

int travelMinutes(int distance) {
    return HANDLING_MINUTES + (distance + METERS_PER_MINUTE - 1) / METERS_PER_MINUTE;
}

void addResult(Replate& app, MatchResult r) {
    if (app.resultCount < MAX_RESULTS) {
        app.results[app.resultCount] = r;
        app.resultCount++;
    } else {
        app.lostResults++;
    }
}

int reservedPortions(Replate& app, int donationId) {
    int total = 0;
    RequestNode* p = app.requests.getFront();
    while (p != NULL) {
        if (p->data.donationId == donationId) {
            total = total + p->data.remaining;
        }
        p = p->next;
    }
    return total;
}

void closeRequest(Replate& app, int requestId, string status) {
    FoodRequest r;
    if (app.requests.removeById(requestId, r)) {
        r.status = status;
        app.history.enqueue(r);
        return;
    }
    RequestNode* p = app.history.getFront();
    while (p != NULL && p->data.id != requestId) {
        p = p->next;
    }
    if (p != NULL && p->data.status != "Cancelled") {
        p->data.status = status;
    }
}

void closeRequestsFor(Replate& app, int donationId, string status) {
    int n = app.requests.getSize();
    for (int i = 0; i < n; i++) {
        FoodRequest r;
        if (!app.requests.dequeue(r)) {
            return;
        }
        if (r.donationId == donationId) {
            r.status = status;
            app.history.enqueue(r);
        } else {
            app.requests.enqueue(r);
        }
    }
}

int removeExpired(Replate& app) {
    long long now = time(0);
    int changed = 0;

    while (!app.priority.isEmpty() && app.priority.getFront()->deadline <= now) {
        int id;
        app.priority.dequeue(id);
        app.donations.findDonation(id)->status = "Expired";
        closeRequestsFor(app, id, "Expired");
        changed++;
    }

    for (int i = 0; i < app.distributionCount; i++) {
        Distribution& record = app.distributions[i];
        if (record.status == "Assigned" && app.donations.findDonation(record.donationId)->deadline <= now) {
            record.status = "Expired";
            closeRequest(app, record.requestId, "Expired");
            changed++;
        }
    }
    return changed;
}

bool serve(Replate& app, Donation* d, FoodRequest& r, int position, long long now) {
    MatchResult m;
    m.donationId = d->id;
    m.requestId = r.id;
    m.receiver = r.name;
    m.position = position;

    if (d->storage == "Soğuk" && !r.fridge) {
        m.reason = "NO_REFRIGERATION";
        r.status = "Failed";
        addResult(app, m);
        return false;
    }

    int path[MAX_LOCATIONS];
    int length = 0;
    m.distance = app.graph.dijkstra(d->location, r.location, path, length);

    if (m.distance < 0) {
        m.reason = "UNREACHABLE";
        r.status = "Failed";
    } else if (now + travelMinutes(m.distance) * 60 > d->deadline) {
        m.reason = "TOO_LATE";
        r.status = "Failed";
    } else if (app.distributionCount >= MAX_DISTRIBUTIONS) {
        m.reason = "HISTORY_FULL";
    } else {
        int amount = r.remaining;
        if (d->quantity < amount) {
            amount = d->quantity;
        }
        d->quantity = d->quantity - amount;
        r.remaining = r.remaining - amount;
        r.status = "Partial";

        for (int i = 0; i < length; i++) {
            if (i > 0) {
                m.route = m.route + "-";
            }
            m.route = m.route + to_string(path[i]);
        }

        Distribution& record = app.distributions[app.distributionCount];
        record.id = app.distributionCount + 1;
        record.donationId = d->id;
        record.requestId = r.id;
        record.donor = d->donor;
        record.receiver = r.name;
        record.quantity = amount;
        record.distance = m.distance;
        record.route = m.route;
        record.status = "Assigned";
        record.created = now;
        app.distributionCount++;

        m.success = true;
        m.reason = "MATCHED";
        m.quantity = amount;
        m.donationLeft = d->quantity;
        m.requestLeft = r.remaining;
    }
    addResult(app, m);
    return m.success;
}

int distribute(Replate& app, int location) {
    removeExpired(app);
    app.resultCount = 0;
    app.lostResults = 0;
    int created = 0;
    long long now = time(0);

    PriorityNode* node = app.priority.getFront();
    while (node != NULL) {
        PriorityNode* next = node->next;
        Donation* d = app.donations.findDonation(node->id);
        if (location != -1 && d->location != location) {
            node = next;
            continue;
        }
        bool hasRequest = false;

        int n = app.requests.getSize();
        for (int position = 1; position <= n; position++) {
            FoodRequest r;
            app.requests.dequeue(r);

            if (d->quantity > 0 && r.donationId == d->id) {
                hasRequest = true;
                if (serve(app, d, r, position, now)) {
                    created++;
                }
            }

            if (r.remaining == 0) {
                r.status = "Completed";
                app.history.enqueue(r);
            } else if (r.status == "Failed") {
                app.history.enqueue(r);
            } else {
                app.requests.enqueue(r);
            }
        }

        if (d->quantity == 0) {
            d->status = "Distributed";
            app.priority.removeById(d->id);
        } else if (d->quantity < d->initial) {
            d->status = "Partial";
        }

        if (!hasRequest) {
            MatchResult m;
            m.donationId = d->id;
            m.reason = "NO_REQUEST";
            addResult(app, m);
        }

        node = next;
    }
    return created;
}

#endif
