#include "Models.cpp"
#include "LinkedList.cpp"
#include "Queue.cpp"
#include "PriorityQueue.cpp"
#include "Stack.cpp"
#include "Graph.cpp"
#include "FoodMatching.cpp"
#include "FileManager.cpp"
#include <cstdio>

int passed = 0;
int failed = 0;

void check(bool ok, string name) {
    if (ok) {
        passed++;
    } else {
        failed++;
        cout << "  FAILED: " << name << endl;
    }
}

Donation makeDonation(int id, string category, int quantity, long long deadline) {
    Donation d;
    d.id = id;
    d.donor = "Donor " + to_string(id);
    d.food = "Food " + to_string(id);
    d.category = category;
    d.quantity = quantity;
    d.initial = quantity;
    d.location = 0;
    d.deadline = deadline;
    d.storage = "Normal";
    d.status = "Available";
    return d;
}

FoodRequest makeRequest(int id, int donationId, int quantity, int location) {
    FoodRequest r;
    r.id = id;
    r.donationId = donationId;
    r.name = "Receiver " + to_string(id);
    r.type = "Dernek";
    r.category = "Hazır Yemek";
    r.requested = quantity;
    r.remaining = quantity;
    r.location = location;
    r.created = time(0);
    r.fridge = false;
    r.status = "Pending";
    return r;
}

FoodRequest* findRequest(Queue& q, int id) {
    RequestNode* p = q.getFront();
    while (p != NULL) {
        if (p->data.id == id) {
            return &p->data;
        }
        p = p->next;
    }
    return NULL;
}

int prioritySize(PriorityQueue& pq) {
    int n = 0;
    PriorityNode* p = pq.getFront();
    while (p != NULL) {
        n++;
        p = p->next;
    }
    return n;
}

string queueOrder(Queue& q) {
    string text = "";
    RequestNode* p = q.getFront();
    while (p != NULL) {
        text = text + to_string(p->data.id) + " ";
        p = p->next;
    }
    return text;
}

void testLinkedList() {
    LinkedList list;
    long long later = time(0) + 3600;
    check(list.getSize() == 0 && list.getHead() == NULL, "empty list");
    check(!list.deleteDonation(1), "delete from empty list");
    check(list.findDonation(1) == NULL, "find in empty list");

    for (int i = 1; i <= 5; i++) {
        list.addDonation(makeDonation(i, "Hazır Yemek", 10, later));
    }
    check(list.getSize() == 5, "size after 5 inserts");
    check(list.getHead()->data.id == 1, "first added is head");

    check(list.deleteDonation(1) && list.getHead()->data.id == 2, "delete first node");
    check(list.deleteDonation(5) && list.findDonation(5) == NULL, "delete last node");
    check(list.deleteDonation(3) && list.getHead()->next->data.id == 4, "delete middle node");
    check(!list.deleteDonation(42), "delete missing id");
    check(list.getSize() == 2, "size after deletes");

    Donation changed = makeDonation(2, "Unlu Mamul", 99, later);
    check(list.updateDonation(changed) && list.findDonation(2)->quantity == 99, "update donation");

    list.addDonation(makeDonation(6, "Hazır Yemek", 1, later));
    check(list.getHead()->next->next->data.id == 6, "add after deletes goes to the end");
    list.clear();
    check(list.getSize() == 0 && list.getHead() == NULL, "clear");
}

void testQueue() {
    Queue q;
    FoodRequest r;
    check(q.isEmpty() && !q.dequeue(r) && q.peek() == NULL, "empty queue");
    for (int i = 1; i <= 4; i++) {
        q.enqueue(makeRequest(i, 1, 5, 0));
    }
    check(q.peek()->id == 1, "front is first added");
    FoodRequest removed;
    check(q.removeById(3, removed) && removed.id == 3 && q.getSize() == 3, "remove from middle");
    check(q.removeById(4, removed), "remove rear");
    q.enqueue(makeRequest(5, 1, 5, 0));
    q.dequeue(r);
    check(r.id == 1, "dequeue returns oldest");
    q.dequeue(r);
    check(r.id == 2, "FIFO order kept");
    q.dequeue(r);
    check(r.id == 5 && q.isEmpty(), "rear correct after removeById");
    check(!q.removeById(9, removed), "remove from empty queue");
}

void testPriorityQueue() {
    PriorityQueue pq;
    int id = -1;
    check(pq.isEmpty() && pq.peek() == -1 && !pq.dequeue(id), "empty priority queue");
    pq.enqueue(1, 500);
    pq.enqueue(2, 100);
    pq.enqueue(3, 300);
    pq.enqueue(4, 100);
    check(pq.peek() == 2, "earliest deadline at front");
    check(pq.removeById(3) && prioritySize(pq) == 3, "removeById");
    int order[3] = {2, 4, 1};
    bool ok = true;
    for (int i = 0; i < 3; i++) {
        pq.dequeue(id);
        if (id != order[i]) {
            ok = false;
        }
    }
    check(ok && pq.isEmpty(), "dequeue order by deadline, equal deadlines keep insertion order");
}

void testStack() {
    Stack s;
    Action a;
    check(s.isEmpty() && !s.isFull() && !s.pop(a), "empty stack");
    bool allPushed = true;
    for (int i = 0; i < MAX_ACTIONS; i++) {
        a.type = ACTION_ADD;
        a.donation.id = i;
        if (!s.push(a)) {
            allPushed = false;
        }
    }
    check(allPushed, "push 100 actions");
    check(s.isFull() && !s.push(a), "full stack refuses push");
    check(s.peek(a) && a.donation.id == MAX_ACTIONS - 1, "top is last pushed");
    Action first;
    Action second;
    s.pop(first);
    s.pop(second);
    check(first.donation.id == MAX_ACTIONS - 1 && second.donation.id == MAX_ACTIONS - 2, "LIFO order");
    check(s.getSize() == MAX_ACTIONS - 2, "size after pops");
}

void buildGraph(Graph& g) {
    for (int i = 0; i < 6; i++) {
        Location l;
        l.id = i;
        l.name = "L" + to_string(i);
        l.type = "intersection";
        l.x = 0;
        l.y = 0;
        g.addVertex(l);
    }
    g.addEdge(0, 1, 400);
    g.addEdge(1, 3, 100);
    g.addEdge(0, 2, 100);
    g.addEdge(3, 4, 100);
    g.addEdge(2, 4, 600);
}

void testGraph() {
    Graph g;
    buildGraph(g);
    check(g.getDistance(1, 0) == 400, "undirected edge stored both ways");
    check(!g.addEdge(0, 0, 5) && !g.addEdge(0, 1, -5) && !g.addEdge(0, 99, 5), "invalid edges rejected");

    int path[MAX_LOCATIONS];
    int length = 0;
    check(g.dijkstra(0, 4, path, length) == 600, "dijkstra distance 0->4");
    check(length == 4 && path[0] == 0 && path[1] == 1 && path[2] == 3 && path[3] == 4, "dijkstra path");
    check(g.dijkstra(0, 5, path, length) == -1 && length == 0, "unreachable vertex");
    check(g.dijkstra(2, 2, path, length) == 0 && length == 1, "start equals end");

    g.removeEdge(1, 3);
    check(g.dijkstra(0, 4, path, length) == 700, "route changes after removing a road");
}

void testMatching() {
    Replate* app = new Replate();
    buildGraph(app->graph);
    long long now = time(0);

    app->donations.addDonation(makeDonation(1, "Hazır Yemek", 30, now + 5 * 3600));
    app->donations.addDonation(makeDonation(2, "Hazır Yemek", 10, now - 60));
    Donation cold = makeDonation(3, "Süt Ürünleri", 10, now + 5 * 3600);
    cold.storage = "Soğuk";
    app->donations.addDonation(cold);
    app->donations.addDonation(makeDonation(4, "Unlu Mamul", 10, now + 5 * 3600));
    for (int id = 1; id <= 4; id++) {
        app->priority.enqueue(id, app->donations.findDonation(id)->deadline);
    }

    app->requests.enqueue(makeRequest(1, 1, 20, 4));
    app->requests.enqueue(makeRequest(2, 3, 5, 4));
    app->requests.enqueue(makeRequest(3, 1, 10, 2));
    app->requests.enqueue(makeRequest(4, 4, 5, 5));
    app->requests.enqueue(makeRequest(5, 2, 5, 4));
    check(reservedPortions(*app, 1) == 30 && reservedPortions(*app, 4) == 5, "pending requests reserve portions of their donation");

    int created = distribute(*app, -1);

    check(created == 2, "two distributions created");
    check(app->donations.findDonation(2)->status == "Expired", "expired donation marked");
    check(findRequest(app->history, 5)->status == "Expired", "request for expired food closed as Expired");
    check(prioritySize(app->priority) == 2, "expired and finished donations left the priority queue");
    check(app->donations.findDonation(1)->quantity == 0, "donation fully distributed");
    check(app->donations.findDonation(1)->status == "Distributed", "status Distributed");
    check(app->distributions[0].requestId == 1 && app->distributions[0].quantity == 20, "FIFO: first request served first");
    check(app->distributions[1].requestId == 3 && app->distributions[1].quantity == 10, "remaining food to next request");
    check(findRequest(app->history, 1)->status == "Completed", "completed request moved to history");
    check(findRequest(app->history, 2)->status == "Failed" && app->donations.findDonation(3)->quantity == 10, "cold food not given without refrigerator");
    check(findRequest(app->history, 4)->status == "Failed" && app->donations.findDonation(4)->quantity == 10, "unreachable request closed");
    check(app->requests.getSize() == 0 && reservedPortions(*app, 4) == 0, "closed requests release their reservation");

    check(distribute(*app, -1) == 0, "second run gives nothing new");
    delete app;
}

void testFiles() {
    folder = "test_data/";
    writeDemoData();
    Replate* app = new Replate();
    loadData(*app);
    check(app->donations.getSize() == 12, "demo donations loaded");
    check(app->requests.getSize() == 9, "demo requests loaded");
    check(app->requests.peek()->donationId == 1, "demo request points to its donation");
    check(app->graph.getCount() == 12, "demo locations loaded");
    check(app->donations.findDonation(6)->status == "Expired", "expired demo donation");
    check(prioritySize(app->priority) == 11, "priority queue has the 11 valid donations");

    distribute(*app, -1);
    saveData(*app);

    Replate* again = new Replate();
    loadData(*again);
    check(again->distributionCount == app->distributionCount, "distributions survive restart");
    check(again->requests.getSize() == app->requests.getSize() && again->history.getSize() == app->history.getSize(), "queue and history survive restart");
    check(findRequest(again->history, 5)->donationId == 8, "request donation link survives restart");
    check(again->priority.peek() == app->priority.peek(), "priority order survives restart");
    delete app;
    delete again;
}

void testSearch() {
    LinkedList list;
    long long later = time(0) + 3600;
    Donation a = makeDonation(1, "Unlu Mamul", 5, later);
    a.food = "Susamlı Simit";
    a.donor = "Altın Başak Fırını";
    Donation b = makeDonation(2, "Hazır Yemek", 5, later);
    b.food = "Etli Pilav";
    b.status = "Expired";
    list.addDonation(a);
    list.addDonation(b);

    LinkedList r1;
    list.search("SİMİT", "", "", r1);
    check(r1.getSize() == 1 && r1.getHead()->data.id == 1, "search ignores Turkish upper and lower case");
    LinkedList r2;
    list.search("ALTIN", "", "", r2);
    check(r2.getSize() == 1, "search by donor name");
    LinkedList r3;
    list.search("", "Hazır Yemek", "Expired", r3);
    check(r3.getSize() == 1 && r3.getHead()->data.id == 2, "filter by category and status");
    LinkedList r4;
    list.search("", "", "", r4);
    check(r4.getSize() == 2 && r4.getHead()->next->data.id == 2, "empty search returns all in list order");
    LinkedList r5;
    list.search("çorba", "", "", r5);
    check(r5.getSize() == 0, "search without match");
}

void testQueueOrder() {
    Queue q;
    for (int i = 1; i <= 5; i++) {
        q.enqueue(makeRequest(i, 1, 5, 0));
    }
    FoodRequest removed;
    q.removeById(3, removed);
    check(queueOrder(q) == "1 2 4 5 ", "removeById keeps the order of the others");
    q.removeById(5, removed);
    q.enqueue(makeRequest(6, 1, 5, 0));
    check(queueOrder(q) == "1 2 4 6 ", "rear correct after removing the last request");
}

void testFifoMatching() {
    Replate* app = new Replate();
    buildGraph(app->graph);
    long long later = time(0) + 5 * 3600;
    app->donations.addDonation(makeDonation(1, "Hazır Yemek", 12, later));
    app->priority.enqueue(1, later);
    app->donations.addDonation(makeDonation(2, "Hazır Yemek", 20, later + 3600));
    app->priority.enqueue(2, later + 3600);
    app->requests.enqueue(makeRequest(1, 2, 5, 4));
    app->requests.enqueue(makeRequest(2, 1, 5, 4));
    app->requests.enqueue(makeRequest(3, 1, 7, 4));
    app->requests.enqueue(makeRequest(4, 2, 10, 4));

    distribute(*app, -1);
    check(app->distributions[0].requestId == 2 && app->distributions[1].requestId == 3, "earliest deadline first, its requests in arrival order");
    check(app->distributions[2].requestId == 1 && app->distributions[3].requestId == 4, "next donation serves its own requests in arrival order");
    check(app->donations.findDonation(1)->quantity == 0 && app->donations.findDonation(2)->quantity == 5, "each request gets only its own donation");
    check(app->requests.getSize() == 0 && app->history.getSize() == 4, "completed requests moved to history");

    Donation other = makeDonation(3, "Unlu Mamul", 5, later);
    other.location = 1;
    app->donations.addDonation(other);
    app->priority.enqueue(3, later);
    app->requests.enqueue(makeRequest(5, 3, 5, 4));
    distribute(*app, 0);
    check(app->donations.findDonation(3)->quantity == 5 && app->requests.getSize() == 1, "one donor's distribution leaves other donors' food alone");
    distribute(*app, 1);
    check(app->donations.findDonation(3)->quantity == 0, "the selected donor's food is distributed");
    delete app;
}

void testExpiredDelivery() {
    Replate* app = new Replate();
    buildGraph(app->graph);
    long long now = time(0);
    app->donations.addDonation(makeDonation(1, "Hazır Yemek", 14, now + 3600));
    app->priority.enqueue(1, now + 3600);
    app->donations.addDonation(makeDonation(2, "Hazır Yemek", 10, now + 7200));
    app->priority.enqueue(2, now + 7200);
    app->requests.enqueue(makeRequest(1, 1, 10, 4));
    app->requests.enqueue(makeRequest(2, 1, 4, 4));
    distribute(*app, -1);
    check(app->distributionCount == 2 && app->distributions[0].status == "Assigned", "new distribution is Assigned");

    app->donations.findDonation(1)->deadline = now - 1;
    removeExpired(*app);
    check(app->distributions[0].status == "Expired" && app->distributions[1].status == "Expired", "assigned food past its deadline becomes Expired");
    check(findRequest(app->history, 1)->status == "Expired" && app->requests.getSize() == 0, "request is closed as Expired, not reopened");
    check(app->donations.findDonation(2)->quantity == 10, "no other food is given instead");

    app->requests.enqueue(makeRequest(3, 2, 6, 4));
    app->donations.findDonation(2)->deadline = now - 1;
    app->priority.removeById(2);
    app->priority.enqueue(2, now - 1);
    removeExpired(*app);
    check(findRequest(app->history, 3)->status == "Expired" && reservedPortions(*app, 2) == 0, "pending request for expired food is closed");
    removeExpired(*app);
    check(app->history.getSize() == 3 && app->distributionCount == 2, "expiry is handled only once");
    delete app;
}

void testGraphVertices() {
    Graph g;
    Location l;
    l.name = "X";
    l.type = "charity";
    l.x = 0;
    l.y = 0;
    l.id = 2;
    check(g.addVertex(l), "vertex can be added out of order");
    l.id = 0;
    g.addVertex(l);
    check(!g.addVertex(l), "duplicate vertex rejected");
    l.id = MAX_LOCATIONS;
    check(!g.addVertex(l), "vertex id out of range rejected");
    check(g.getCount() == 3 && g.isValidVertex(2) && !g.isValidVertex(1), "missing id is not a vertex");
    check(!g.addEdge(0, 1, 100) && g.addEdge(0, 2, 100), "edges only between existing vertices");
}

void writeLines(string name, string text) {
    ofstream file((folder + name).c_str());
    file << text;
}

int countLines(string path) {
    ifstream file(path.c_str());
    string line;
    int n = 0;
    while (getline(file, line)) {
        n++;
    }
    return n;
}

void testInvalidFiles() {
    folder = "test_data/";
    string t = to_string(time(0) + 3600);
    writeLines("locations.txt", "1|B|store|0|0\n0|A|restaurant|0|0\n0|Dup|store|0|0\n5|C|charity|1|1\nbad line\n");
    writeLines("roads.txt", "0|1|100\n1|5|abc\n0|7|100\n");
    writeLines("donations.txt", "1|A|Pilav|Hazır Yemek|10|10|0|" + t + "|Normal|Available\n" +
                                "1|A|Duplicate|Hazır Yemek|5|5|0|" + t + "|Normal|Available\n" +
                                "2|A|Negative|Hazır Yemek|-5|10|0|" + t + "|Normal|Available\n" +
                                "3|A|BadPlace|Hazır Yemek|5|5|99|" + t + "|Normal|Available\n" +
                                "4|A|Text|Hazır Yemek|abc|5|0|" + t + "|Normal|Available\n");
    writeLines("requests.txt", "1|R|Dernek|Hazır Yemek|5|5|5|100|0|Pending\n1|R|Dernek|Hazır Yemek|5|5|5|100|0|Pending\n");
    writeLines("distributions.txt", "");

    Replate* app = new Replate();
    check(loadData(*app) == 9, "all invalid records counted");
    check(app->graph.isValidVertex(1) && app->graph.isValidVertex(5) && app->graph.getDistance(0, 1) == 100, "out-of-order locations kept");
    check(app->donations.getSize() == 1 && app->donations.findDonation(1)->food == "Pilav", "only the valid donation loaded");
    check(app->requests.getSize() == 1, "duplicate request rejected");
    string prefix = backupFiles();
    check(countLines(prefix + "donations.txt") == 5 && countLines(prefix + "locations.txt") == 5, "backup keeps the original files");
    delete app;
}

void testExpiredWhileStopped() {
    folder = "test_data/";
    string past = to_string(time(0) - 60);
    string later = to_string(time(0) + 3600);
    writeLines("locations.txt", "0|A|restaurant|0|0\n1|B|charity|1|1\n");
    writeLines("roads.txt", "0|1|100\n");
    writeLines("donations.txt", "1|A|Pilav|Hazır Yemek|10|10|0|" + past + "|Normal|Available\n" +
                                "2|A|Corba|Hazır Yemek|10|10|0|" + later + "|Normal|Available\n");
    writeLines("requests.txt", "1|B|Dernek|Hazır Yemek|5|5|1|100|0|Pending|1\n2|B|Dernek|Hazır Yemek|5|5|1|100|0|Pending|2\n");
    writeLines("distributions.txt", "");
    Replate* app = new Replate();
    check(loadData(*app) == 0, "files with donation links load without errors");
    check(findRequest(app->history, 1)->status == "Expired", "request for food that expired while stopped is closed");
    check(findRequest(app->requests, 2) != NULL && reservedPortions(*app, 2) == 5, "request for valid food stays and reserves portions");
    delete app;
}

void testMissingFile() {
    folder = "test_data/";
    writeDemoData();
    remove((folder + "roads.txt").c_str());
    check(anyFileExists(), "other files still count as existing data");
    Replate* app = new Replate();
    check(loadData(*app) == 0 && app->graph.getDistance(0, 7) == NO_EDGE && app->requests.getSize() == 9, "missing file loads empty, other files kept");
    delete app;
    for (int i = 0; i < FILE_COUNT; i++) {
        remove((folder + FILE_NAMES[i]).c_str());
    }
    check(!anyFileExists(), "no data files at all");
    check(!anyDataExists(), "no data when files are missing");
    ofstream empty((folder + "locations.txt").c_str());
    empty << "\n";
    empty.close();
    check(!anyDataExists(), "empty files do not count as data");
    check(generateDemoData() == 0 && anyDataExists(), "demo data generated when there is no data");
    Replate* demo = new Replate();
    check(loadData(*demo) == 0 && demo->donations.getSize() == 12, "generated demo data loads");
    delete demo;
    check(generateDemoData() == 1, "existing data is never overwritten");
    for (int i = 0; i < FILE_COUNT; i++) {
        remove((folder + FILE_NAMES[i]).c_str());
    }
}

int main() {
    cout << "Replate tests" << endl;
    testLinkedList();
    testQueue();
    testPriorityQueue();
    testStack();
    testGraph();
    testMatching();
    testFiles();
    testSearch();
    testQueueOrder();
    testFifoMatching();
    testExpiredDelivery();
    testGraphVertices();
    testInvalidFiles();
    testExpiredWhileStopped();
    testMissingFile();
    cout << passed << " passed, " << failed << " failed" << endl;
    if (failed == 0) {
        return 0;
    }
    return 1;
}
