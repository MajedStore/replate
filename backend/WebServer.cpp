#ifndef WEBSERVER_CPP
#define WEBSERVER_CPP

#include <mutex>
#include <cstdio>
#include "libraries/httplib.h"
#include "libraries/json.hpp"

#include "Models.cpp"
#include "FoodMatching.cpp"
#include "FileManager.cpp"

using nlohmann::json;

Replate* app = NULL;
mutex appLock;
string notice = "";

string formatTime(long long seconds) {
    time_t raw = (time_t)seconds;
    char text[32];
    strftime(text, sizeof(text), "%Y-%m-%d %H:%M", localtime(&raw));
    return string(text);
}

bool parseTime(string text, long long& result) {
    tm parts;
    if (sscanf(text.c_str(), "%d-%d-%dT%d:%d", &parts.tm_year, &parts.tm_mon, &parts.tm_mday, &parts.tm_hour, &parts.tm_min) != 5) {
        return false;
    }
    parts.tm_year = parts.tm_year - 1900;
    parts.tm_mon = parts.tm_mon - 1;
    parts.tm_sec = 0;
    parts.tm_isdst = -1;
    result = (long long)mktime(&parts);
    return result > 0;
}

bool isSafeText(string text) {
    if (text.length() == 0 || text.length() > 60) {
        return false;
    }
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == '|' || text[i] == '\n' || text[i] == '\r') {
            return false;
        }
    }
    return true;
}

void sendOk(httplib::Response& res, json body) {
    body["ok"] = true;
    res.set_content(body.dump(), "application/json; charset=utf-8");
}

void sendError(httplib::Response& res, string message, int status) {
    json body;
    body["ok"] = false;
    body["error"] = message;
    res.status = status;
    res.set_content(body.dump(), "application/json; charset=utf-8");
}

bool startRequest(const httplib::Request& req, httplib::Response& res, json& body) {
    if (removeExpired(*app) > 0) {
        saveData(*app);
    }
    body = json::object();
    if (req.body.length() > 0) {
        body = json::parse(req.body, NULL, false);
    }
    if (!body.is_object()) {
        sendError(res, "Geçersiz istek verisi.", 400);
        return false;
    }
    return true;
}

int readInt(json& body, string name) {
    if (body.contains(name) && body[name].is_number_integer()) {
        return body[name].get<int>();
    }
    return -1;
}

string readText(json& body, string name) {
    if (body.contains(name) && body[name].is_string()) {
        return body[name].get<string>();
    }
    return "";
}

string placeType(int id) {
    if (!app->graph.isValidVertex(id)) {
        return "";
    }
    return app->graph.getLocation(id).type;
}

string placeName(int id) {
    if (!app->graph.isValidVertex(id)) {
        return "?";
    }
    return app->graph.getLocation(id).name;
}

json donationToJson(Donation& d) {
    json item;
    item["id"] = d.id;
    item["donorName"] = d.donor;
    item["foodName"] = d.food;
    item["category"] = d.category;
    item["quantity"] = d.quantity;
    item["initialQuantity"] = d.initial;
    item["locationId"] = d.location;
    item["locationName"] = placeName(d.location);
    item["deadline"] = formatTime(d.deadline);
    item["minutesLeft"] = (d.deadline - time(0)) / 60;
    item["storage"] = d.storage;
    item["status"] = d.status;
    item["hasDistributions"] = d.quantity < d.initial;
    int reserved = reservedPortions(*app, d.id);
    item["reserved"] = reserved;
    item["requestable"] = 0;
    if ((d.status == "Available" || d.status == "Partial") && d.quantity > reserved) {
        item["requestable"] = d.quantity - reserved;
    }
    return item;
}

json donationList(LinkedList& list) {
    json items = json::array();
    DonationNode* p = list.getHead();
    while (p != NULL) {
        items.push_back(donationToJson(p->data));
        p = p->next;
    }
    return items;
}

json requestToJson(FoodRequest& r, int position) {
    json item;
    item["id"] = r.id;
    item["beneficiaryName"] = r.name;
    item["beneficiaryType"] = r.type;
    item["category"] = r.category;
    item["requestedQuantity"] = r.requested;
    item["remainingQuantity"] = r.remaining;
    item["locationId"] = r.location;
    item["locationName"] = placeName(r.location);
    item["createdAt"] = formatTime(r.created);
    item["hasRefrigeration"] = r.fridge;
    item["status"] = r.status;
    item["queuePosition"] = position;
    item["donationId"] = r.donationId;
    item["foodName"] = "";
    item["donorName"] = "";
    item["donorLocationId"] = -1;
    Donation* d = app->donations.findDonation(r.donationId);
    if (d != NULL) {
        item["foodName"] = d->food;
        item["donorName"] = d->donor;
        item["donorLocationId"] = d->location;
    }
    return item;
}

json requestList(Queue& queue, bool numbered) {
    json items = json::array();
    int position = 1;
    RequestNode* p = queue.getFront();
    while (p != NULL) {
        if (numbered) {
            items.push_back(requestToJson(p->data, position));
        } else {
            items.push_back(requestToJson(p->data, 0));
        }
        position++;
        p = p->next;
    }
    return items;
}

json distributionToJson(Distribution& d) {
    json item;
    item["id"] = d.id;
    item["donationId"] = d.donationId;
    item["requestId"] = d.requestId;
    item["donorName"] = d.donor;
    item["beneficiaryName"] = d.receiver;
    item["foodName"] = app->donations.findDonation(d.donationId)->food;
    item["quantity"] = d.quantity;
    item["distance"] = d.distance;
    item["route"] = d.route;
    item["status"] = d.status;
    item["createdAt"] = formatTime(d.created);
    return item;
}

string readDonationForm(json& body, Donation& d) {
    d.donor = readText(body, "donorName");
    d.food = readText(body, "foodName");
    d.category = readText(body, "category");
    d.storage = readText(body, "storage");
    d.quantity = readInt(body, "quantity");
    d.location = readInt(body, "locationId");

    if (!isSafeText(d.donor) || !isSafeText(d.food)) {
        return "Bağışçı ve gıda adı boş olamaz, en fazla 60 karakter olabilir ve '|' içeremez.";
    }
    if (!isValidCategory(d.category)) {
        return "Geçersiz gıda kategorisi.";
    }
    if (d.storage != "Normal" && d.storage != "Soğuk") {
        return "Geçersiz saklama koşulu.";
    }
    if (d.quantity <= 0 || d.quantity > 10000) {
        return "Miktar 1 ile 10000 porsiyon arasında olmalıdır.";
    }
    if (!isDonorPlace(placeType(d.location))) {
        return "Bağış konumu bir restoran, market veya fırın olmalıdır.";
    }
    if (!parseTime(readText(body, "deadline"), d.deadline)) {
        return "Son tüketim zamanı geçersiz.";
    }
    if (d.deadline <= time(0)) {
        return "Son tüketim zamanı gelecekte olmalıdır.";
    }
    return "";
}

void saveUndo(int type, Donation d, string text, json& result) {
    Action a;
    a.type = type;
    a.donation = d;
    a.text = text + d.food;
    result["undoSaved"] = app->undo.push(a);
}

string loadApp(bool reset) {
    delete app;
    app = new Replate();
    string message = "";
    if (reset && anyFileExists()) {
        message = "Önceki kayıtlar yedeklendi: " + backupFiles() + "*.txt";
    }
    if (reset) {
        writeDemoData();
    }
    int rejected = loadData(*app);
    if (rejected > 0) {
        message = to_string(rejected) + " hatalı kayıt yüklenmedi. Dosyaların ilk hali yedeklendi: " + backupFiles() + "*.txt";
    }
    removeExpired(*app);
    saveData(*app);
    if (message == "" && !anyDataExists()) {
        message = "Kayıtlı veri yok. Demo verisi için sunucuyu kapatıp generate_data.bat dosyasını çalıştırın veya Veri Yapıları bölümündeki Demo Verisini Sıfırla düğmesini kullanın.";
    }
    return message;
}

void handleGetDonations(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    json result;
    result["donations"] = donationList(app->donations);
    result["canUndo"] = !app->undo.isEmpty();
    result["undoLocation"] = -1;
    Action top;
    if (app->undo.peek(top)) {
        result["undoLocation"] = top.donation.location;
    }
    sendOk(res, result);
}

void handleSearchDonations(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    LinkedList found;
    app->donations.search(readText(body, "text"), readText(body, "category"), readText(body, "status"), found);
    json result;
    result["donations"] = donationList(found);
    result["total"] = app->donations.getSize();
    sendOk(res, result);
}

void handleAddDonation(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    Donation d;
    string error = readDonationForm(body, d);
    if (error != "") {
        sendError(res, error, 400);
        return;
    }
    d.id = app->nextDonationId;
    app->nextDonationId++;
    d.initial = d.quantity;
    d.status = "Available";
    app->donations.addDonation(d);
    app->priority.enqueue(d.id, d.deadline);

    json result;
    saveUndo(ACTION_ADD, d, "Bağış eklendi: ", result);
    saveData(*app);
    result["donation"] = donationToJson(d);
    sendOk(res, result);
}

void handleEditDonation(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    Donation* old = app->donations.findDonation(readInt(body, "id"));
    if (old == NULL) {
        sendError(res, "Bağış bulunamadı.", 404);
        return;
    }
    if (old->status != "Available") {
        sendError(res, "Dağıtıma girmiş veya süresi dolmuş bağışlar düzenlenemez.", 409);
        return;
    }
    if (reservedPortions(*app, old->id) > 0) {
        sendError(res, "Bu bağış için bekleyen talepler var; talepler sonuçlanmadan düzenlenemez.", 409);
        return;
    }
    Donation d;
    string error = readDonationForm(body, d);
    if (error != "") {
        sendError(res, error, 400);
        return;
    }
    d.id = old->id;
    d.initial = d.quantity;
    d.status = "Available";

    json result;
    saveUndo(ACTION_EDIT, *old, "Bağış düzenlendi: ", result);
    app->donations.updateDonation(d);
    app->priority.removeById(d.id);
    app->priority.enqueue(d.id, d.deadline);
    saveData(*app);
    result["donation"] = donationToJson(d);
    sendOk(res, result);
}

void handleDeleteDonation(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    Donation* old = app->donations.findDonation(readInt(body, "id"));
    if (old == NULL) {
        sendError(res, "Bağış bulunamadı.", 404);
        return;
    }
    if (old->quantity < old->initial) {
        sendError(res, "Dağıtım kaydı olan bağışlar silinemez.", 409);
        return;
    }
    if (reservedPortions(*app, old->id) > 0) {
        sendError(res, "Bu bağış için bekleyen talepler var; talepler sonuçlanmadan silinemez.", 409);
        return;
    }
    int id = old->id;
    json result;
    saveUndo(ACTION_DELETE, *old, "Bağış silindi: ", result);
    app->priority.removeById(id);
    app->donations.deleteDonation(id);
    saveData(*app);
    sendOk(res, result);
}

void handleUndo(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    int location = readInt(body, "locationId");
    Action a;
    if (!app->undo.peek(a) || (location != -1 && a.donation.location != location)) {
        sendError(res, "Geri alınacak bağış işlemi yok.", 409);
        return;
    }
    if (reservedPortions(*app, a.donation.id) > 0) {
        sendError(res, "Bu bağış için bekleyen talepler olduğundan işlem geri alınamaz.", 409);
        return;
    }
    app->undo.pop(a);
    Donation d = a.donation;
    app->priority.removeById(d.id);
    if (a.type == ACTION_ADD) {
        app->donations.deleteDonation(d.id);
    } else {
        if (d.deadline <= time(0)) {
            d.status = "Expired";
        } else {
            app->priority.enqueue(d.id, d.deadline);
        }
        if (a.type == ACTION_EDIT) {
            app->donations.updateDonation(d);
        } else {
            app->donations.addDonation(d);
        }
    }
    saveData(*app);
    json result;
    result["undone"] = a.text;
    sendOk(res, result);
}

void handleGetRequests(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    json result;
    result["queue"] = requestList(app->requests, true);
    result["history"] = requestList(app->history, false);
    sendOk(res, result);
}

void handleAddRequest(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    FoodRequest r;
    r.donationId = readInt(body, "donationId");
    r.requested = readInt(body, "quantity");
    r.location = readInt(body, "locationId");
    r.fridge = body.contains("hasRefrigeration") && body["hasRefrigeration"] == true;
    Donation* d = app->donations.findDonation(r.donationId);

    if (!isReceiverPlace(placeType(r.location))) {
        sendError(res, "Talep sahibi bir dernek, gıda bankası veya bireysel alıcı olmalıdır.", 400);
        return;
    }
    if (r.requested <= 0) {
        sendError(res, "Miktar en az 1 porsiyon olmalıdır.", 400);
        return;
    }

    string error = "";
    int free = 0;
    if (d != NULL) {
        free = d->quantity - reservedPortions(*app, d->id);
    }
    if (d == NULL || (d->status != "Available" && d->status != "Partial")) {
        error = "Bu gıda artık mevcut değil. Mevcut Gıdalar listesinden başka bir gıda seçebilirsiniz.";
    } else if (free <= 0) {
        error = "Bu gıdanın tamamı başka talepler için ayrıldı.";
    } else if (r.requested > free) {
        error = "Bu gıdadan en fazla " + to_string(free) + " porsiyon talep edebilirsiniz.";
    } else if (d->storage == "Soğuk" && !r.fridge) {
        error = "Bu gıda soğuk saklama gerektiriyor; buzdolabı olmayan talep sahiplerine gönderilemez.";
    } else {
        RequestNode* p = app->requests.getFront();
        while (p != NULL && error == "") {
            if (p->data.donationId == d->id && p->data.location == r.location) {
                error = "Bu gıda için zaten bekleyen bir talebiniz var.";
            }
            p = p->next;
        }
    }
    if (error == "") {
        int path[MAX_LOCATIONS];
        int length = 0;
        int distance = app->graph.dijkstra(d->location, r.location, path, length);
        if (distance < 0) {
            error = "Bu bağışçıdan konumunuza ulaşım yolu yok.";
        } else if (time(0) + travelMinutes(distance) * 60 > d->deadline) {
            error = "Bu gıda son tüketim zamanından önce size ulaştırılamaz.";
        }
    }
    if (error != "") {
        sendError(res, error, 409);
        return;
    }

    string type = placeType(r.location);
    r.name = placeName(r.location);
    r.type = "Dernek";
    if (type == "foodbank") {
        r.type = "Gıda Bankası";
    } else if (type == "individual") {
        r.type = "Bireysel";
    }
    r.category = d->category;
    r.id = app->nextRequestId;
    app->nextRequestId++;
    r.remaining = r.requested;
    r.created = time(0);
    r.status = "Pending";
    app->requests.enqueue(r);
    saveData(*app);

    json result;
    result["request"] = requestToJson(r, app->requests.getSize());
    sendOk(res, result);
}

void handleCancelRequest(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    FoodRequest removed;
    if (!app->requests.removeById(readInt(body, "id"), removed)) {
        sendError(res, "Bekleyen talep bulunamadı.", 404);
        return;
    }
    removed.status = "Cancelled";
    app->history.enqueue(removed);
    saveData(*app);
    sendOk(res, json::object());
}

void handleGetGraph(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    int n = app->graph.getCount();
    json locations = json::array();
    json edges = json::array();
    json matrix = json::array();
    for (int i = 0; i < n; i++) {
        json row = json::array();
        for (int j = 0; j < n; j++) {
            int meters = app->graph.getDistance(i, j);
            row.push_back(meters);
            if (j > i && meters != NO_EDGE) {
                json edge;
                edge["from"] = i;
                edge["to"] = j;
                edge["distance"] = meters;
                edges.push_back(edge);
            }
        }
        matrix.push_back(row);
        if (app->graph.isValidVertex(i)) {
            Location l = app->graph.getLocation(i);
            json location;
            location["id"] = l.id;
            location["name"] = l.name;
            location["type"] = l.type;
            location["x"] = l.x;
            location["y"] = l.y;
            locations.push_back(location);
        }
    }
    json result;
    result["locations"] = locations;
    result["edges"] = edges;
    result["matrix"] = matrix;
    result["noEdge"] = NO_EDGE;
    sendOk(res, result);
}

void handleRoute(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    int from = readInt(body, "from");
    int to = readInt(body, "to");
    if (!app->graph.isValidVertex(from) || !app->graph.isValidVertex(to)) {
        sendError(res, "Geçersiz başlangıç veya varış noktası.", 400);
        return;
    }
    int path[MAX_LOCATIONS];
    int length = 0;
    int distance = app->graph.dijkstra(from, to, path, length);
    json pathList = json::array();
    for (int i = 0; i < length; i++) {
        pathList.push_back(path[i]);
    }
    json result;
    result["reachable"] = distance >= 0;
    result["distance"] = distance;
    result["path"] = pathList;
    result["minutes"] = travelMinutes(distance);
    sendOk(res, result);
}

void handleEdge(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    string action = readText(body, "action");
    int a = readInt(body, "from");
    int b = readInt(body, "to");
    int meters = readInt(body, "distance");
    if (!app->graph.isValidVertex(a) || !app->graph.isValidVertex(b) || a == b) {
        sendError(res, "İki farklı ve geçerli konum seçin.", 400);
        return;
    }
    if (action == "add" && (meters <= 0 || meters > 100000)) {
        sendError(res, "Mesafe 1 ile 100000 metre arasında olmalıdır.", 400);
        return;
    }
    if (action == "add") {
        app->graph.addEdge(a, b, meters);
    } else if (action == "remove" && !app->graph.removeEdge(a, b)) {
        sendError(res, "Bu iki konum arasında yol yok.", 404);
        return;
    } else if (action != "remove") {
        sendError(res, "Geçersiz işlem.", 400);
        return;
    }
    saveData(*app);
    sendOk(res, json::object());
}

void handleDistribute(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    int location = readInt(body, "locationId");
    if (location != -1 && (!app->graph.isValidVertex(location) || !isDonorPlace(app->graph.getLocation(location).type))) {
        sendError(res, "Geçerli bir bağışçı seçin.", 400);
        return;
    }
    int created = distribute(*app, location);
    if (created > 0) {
        app->undo.clear();
    }
    saveData(*app);

    json list = json::array();
    for (int i = 0; i < app->resultCount; i++) {
        MatchResult r = app->results[i];
        Donation* d = app->donations.findDonation(r.donationId);
        json item;
        item["success"] = r.success;
        item["reason"] = r.reason;
        item["donationId"] = r.donationId;
        item["requestId"] = r.requestId;
        item["foodName"] = d->food;
        item["donorName"] = d->donor;
        item["beneficiaryName"] = r.receiver;
        item["queuePosition"] = r.position;
        item["quantity"] = r.quantity;
        item["distance"] = r.distance;
        item["travelMinutes"] = travelMinutes(r.distance);
        item["donationLeft"] = r.donationLeft;
        item["requestLeft"] = r.requestLeft;
        item["route"] = r.route;
        list.push_back(item);
    }
    json result;
    result["created"] = created;
    result["results"] = list;
    result["lostResults"] = app->lostResults;
    sendOk(res, result);
}

void handleGetDistributions(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    json list = json::array();
    for (int i = app->distributionCount - 1; i >= 0; i--) {
        list.push_back(distributionToJson(app->distributions[i]));
    }
    json result;
    result["distributions"] = list;
    sendOk(res, result);
}

void handleDeliver(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    int id = readInt(body, "id");
    if (id < 1 || id > app->distributionCount) {
        sendError(res, "Dağıtım kaydı bulunamadı.", 404);
        return;
    }
    Distribution& d = app->distributions[id - 1];
    if (d.status == "Delivered") {
        sendError(res, "Bu dağıtım zaten teslim edildi.", 409);
        return;
    }
    if (d.status == "Expired") {
        sendError(res, "Gıdanın son tüketim zamanı geçtiği için teslim onayı verilemez.", 409);
        return;
    }
    d.status = "Delivered";
    saveData(*app);
    sendOk(res, json::object());
}

void handleStatistics(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }
    int availableCount = 0;
    int availablePortions = 0;
    json expiringSoon = json::array();
    PriorityNode* p = app->priority.getFront();
    while (p != NULL) {
        Donation* d = app->donations.findDonation(p->id);
        availableCount++;
        availablePortions = availablePortions + d->quantity;
        if (p->deadline - time(0) <= 3 * 3600) {
            expiringSoon.push_back(donationToJson(*d));
        }
        p = p->next;
    }

    int assigned = 0;
    int delivered = 0;
    int expired = 0;
    json recent = json::array();
    for (int i = app->distributionCount - 1; i >= 0; i--) {
        Distribution& d = app->distributions[i];
        if (d.status == "Delivered") {
            delivered = delivered + d.quantity;
            if (recent.size() < 5) {
                recent.push_back(distributionToJson(d));
            }
        } else if (d.status == "Assigned") {
            assigned = assigned + d.quantity;
        } else {
            expired = expired + d.quantity;
        }
    }

    int pendingPortions = 0;
    RequestNode* r = app->requests.getFront();
    while (r != NULL) {
        pendingPortions = pendingPortions + r->data.remaining;
        r = r->next;
    }

    json result;
    result["availableDonations"] = availableCount;
    result["availablePortions"] = availablePortions;
    result["pendingRequests"] = app->requests.getSize();
    result["pendingPortions"] = pendingPortions;
    result["assignedPortions"] = assigned;
    result["deliveredPortions"] = delivered;
    result["expiredPortions"] = expired;
    result["expiringSoon"] = expiringSoon;
    result["recentDeliveries"] = recent;
    result["notice"] = notice;
    sendOk(res, result);
}

void handleStructures(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    json body;
    if (!startRequest(req, res, body)) {
        return;
    }

    json linked = json::array();
    DonationNode* node = app->donations.getHead();
    while (node != NULL) {
        json item;
        item["id"] = node->data.id;
        item["foodName"] = node->data.food;
        item["status"] = node->data.status;
        item["next"] = nullptr;
        if (node->next != NULL) {
            item["next"] = node->next->data.id;
        }
        linked.push_back(item);
        node = node->next;
    }

    json priority = json::array();
    PriorityNode* p = app->priority.getFront();
    while (p != NULL) {
        json item;
        item["donationId"] = p->id;
        item["foodName"] = app->donations.findDonation(p->id)->food;
        item["deadline"] = formatTime(p->deadline);
        item["minutesLeft"] = (p->deadline - time(0)) / 60;
        priority.push_back(item);
        p = p->next;
    }

    json queue = json::array();
    RequestNode* r = app->requests.getFront();
    while (r != NULL) {
        json item;
        item["id"] = r->data.id;
        item["beneficiaryName"] = r->data.name;
        item["category"] = r->data.category;
        item["remaining"] = r->data.remaining;
        item["donationId"] = r->data.donationId;
        queue.push_back(item);
        r = r->next;
    }

    json stack = json::array();
    Stack temp;
    Action a;
    while (app->undo.pop(a)) {
        json item;
        item["type"] = a.type;
        item["description"] = a.text;
        stack.push_back(item);
        temp.push(a);
    }
    while (temp.pop(a)) {
        app->undo.push(a);
    }

    json result;
    result["linkedList"] = linked;
    result["priorityQueue"] = priority;
    result["queue"] = queue;
    result["stack"] = stack;
    result["stackCapacity"] = MAX_ACTIONS;
    result["maxLocations"] = MAX_LOCATIONS;
    sendOk(res, result);
}

void handleReset(const httplib::Request& req, httplib::Response& res) {
    lock_guard<mutex> guard(appLock);
    notice = "";
    json result;
    result["message"] = loadApp(true);
    sendOk(res, result);
}

int runWebServer(int port) {
    notice = loadApp(false);
    if (notice != "") {
        cout << notice << endl;
    }

    httplib::Server server;
    if (!server.set_mount_point("/", "./frontend")) {
        cout << "frontend klasörü bulunamadı. Programı Replate klasöründen başlatın." << endl;
        return 1;
    }

    server.Get("/api/donations", handleGetDonations);
    server.Post("/api/donations/search", handleSearchDonations);
    server.Post("/api/donations/add", handleAddDonation);
    server.Post("/api/donations/edit", handleEditDonation);
    server.Post("/api/donations/delete", handleDeleteDonation);
    server.Post("/api/undo", handleUndo);
    server.Get("/api/requests", handleGetRequests);
    server.Post("/api/requests/add", handleAddRequest);
    server.Post("/api/requests/cancel", handleCancelRequest);
    server.Get("/api/graph", handleGetGraph);
    server.Post("/api/graph/route", handleRoute);
    server.Post("/api/graph/edge", handleEdge);
    server.Post("/api/distribute", handleDistribute);
    server.Get("/api/distributions", handleGetDistributions);
    server.Post("/api/distributions/deliver", handleDeliver);
    server.Get("/api/statistics", handleStatistics);
    server.Get("/api/structures", handleStructures);
    server.Post("/api/reset", handleReset);

    cout << "Replate sunucusu çalışıyor. Tarayıcıda açın: http://127.0.0.1:" << port << " (durdurmak için Ctrl+C)" << endl;
    if (!server.listen("127.0.0.1", port)) {
        cout << port << " numaralı port kullanılamadı. Program zaten açık olabilir." << endl;
        return 1;
    }
    return 0;
}

#endif
