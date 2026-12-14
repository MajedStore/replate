#ifndef FILEMANAGER_CPP
#define FILEMANAGER_CPP

#include <fstream>
#include "Models.cpp"
#include "FoodMatching.cpp"

string folder = "data/";

const int FILE_COUNT = 5;
const string FILE_NAMES[FILE_COUNT] = {"locations.txt", "roads.txt", "donations.txt", "requests.txt", "distributions.txt"};

int split(string line, string f[]) {
    int n = 0;
    f[0] = "";
    for (int i = 0; i < (int)line.length(); i++) {
        if (line[i] == '|') {
            n++;
            if (n >= 11) {
                return 0;
            }
            f[n] = "";
        } else if (line[i] != '\r') {
            f[n] = f[n] + line[i];
        }
    }
    return n + 1;
}

long long toNumber(string s) {
    if (s.length() == 0 || s.length() > 18) {
        return -1;
    }
    long long value = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return -1;
        }
        value = value * 10 + (s[i] - '0');
    }
    return value;
}

bool isEmptyLine(string line) {
    return line == "" || line == "\r";
}

bool anyFileExists() {
    for (int i = 0; i < FILE_COUNT; i++) {
        ifstream file((folder + FILE_NAMES[i]).c_str());
        if (file.good()) {
            return true;
        }
    }
    return false;
}

bool anyDataExists() {
    for (int i = 0; i < FILE_COUNT; i++) {
        ifstream file((folder + FILE_NAMES[i]).c_str());
        string line;
        while (getline(file, line)) {
            if (!isEmptyLine(line)) {
                return true;
            }
        }
    }
    return false;
}

string backupFiles() {
    string prefix = folder + "backup_" + to_string(time(0)) + "_";
    for (int i = 0; i < FILE_COUNT; i++) {
        ifstream in((folder + FILE_NAMES[i]).c_str());
        if (in.good()) {
            ofstream out((prefix + FILE_NAMES[i]).c_str());
            string line;
            while (getline(in, line)) {
                out << line << "\n";
            }
        }
    }
    return prefix;
}

bool requestExists(Replate& app, int id) {
    RequestNode* p = app.requests.getFront();
    while (p != NULL) {
        if (p->data.id == id) {
            return true;
        }
        p = p->next;
    }
    p = app.history.getFront();
    while (p != NULL) {
        if (p->data.id == id) {
            return true;
        }
        p = p->next;
    }
    return false;
}

int loadData(Replate& app) {
    string line;
    string f[11];
    long long now = time(0);
    int rejected = 0;

    ifstream locations((folder + "locations.txt").c_str());
    while (getline(locations, line)) {
        if (isEmptyLine(line)) {
            continue;
        }
        Location l;
        bool ok = split(line, f) == 5;
        if (ok) {
            l.id = toNumber(f[0]);
            l.name = f[1];
            l.type = f[2];
            l.x = toNumber(f[3]);
            l.y = toNumber(f[4]);
            ok = l.name != "" && l.x >= 0 && l.y >= 0;
            ok = ok && (isDonorPlace(l.type) || isReceiverPlace(l.type) || l.type == "intersection");
        }
        if (!ok || !app.graph.addVertex(l)) {
            rejected++;
        }
    }

    ifstream roads((folder + "roads.txt").c_str());
    while (getline(roads, line)) {
        if (isEmptyLine(line)) {
            continue;
        }
        bool ok = split(line, f) == 3;
        if (!ok || !app.graph.addEdge(toNumber(f[0]), toNumber(f[1]), toNumber(f[2]))) {
            rejected++;
        }
    }

    ifstream donations((folder + "donations.txt").c_str());
    while (getline(donations, line)) {
        if (isEmptyLine(line)) {
            continue;
        }
        Donation d;
        bool ok = split(line, f) == 10;
        if (ok) {
            d.id = toNumber(f[0]);
            d.donor = f[1];
            d.food = f[2];
            d.category = f[3];
            d.quantity = toNumber(f[4]);
            d.initial = toNumber(f[5]);
            d.location = toNumber(f[6]);
            d.deadline = toNumber(f[7]);
            d.storage = f[8];
            d.status = f[9];
            ok = d.id > 0 && app.donations.findDonation(d.id) == NULL;
            ok = ok && d.donor != "" && d.food != "" && isValidCategory(d.category);
            ok = ok && d.initial > 0 && d.quantity >= 0 && d.quantity <= d.initial;
            ok = ok && app.graph.isValidVertex(d.location) && d.deadline > 0;
            ok = ok && (d.storage == "Normal" || d.storage == "Soğuk");
            ok = ok && (d.status == "Available" || d.status == "Partial" || d.status == "Distributed" || d.status == "Expired");
        }
        if (!ok) {
            rejected++;
            continue;
        }

        if (d.status == "Available" || d.status == "Partial") {
            if (d.quantity == 0) {
                d.status = "Distributed";
            } else if (d.deadline <= now) {
                d.status = "Expired";
            } else {
                app.priority.enqueue(d.id, d.deadline);
            }
        }
        app.donations.addDonation(d);
        if (d.id >= app.nextDonationId) {
            app.nextDonationId = d.id + 1;
        }
    }

    ifstream requests((folder + "requests.txt").c_str());
    while (getline(requests, line)) {
        if (isEmptyLine(line)) {
            continue;
        }
        FoodRequest r;
        int fields = split(line, f);
        bool ok = fields == 10 || fields == 11;
        if (ok) {
            r.id = toNumber(f[0]);
            r.name = f[1];
            r.type = f[2];
            r.category = f[3];
            r.requested = toNumber(f[4]);
            r.remaining = toNumber(f[5]);
            r.location = toNumber(f[6]);
            r.created = toNumber(f[7]);
            r.fridge = f[8] == "1";
            r.status = f[9];
            r.donationId = -1;
            if (fields == 11) {
                r.donationId = toNumber(f[10]);
            }
            ok = r.id > 0 && !requestExists(app, r.id) && r.name != "";
            ok = ok && (r.type == "Dernek" || r.type == "Gıda Bankası" || r.type == "Bireysel");
            ok = ok && isValidCategory(r.category) && r.requested > 0;
            ok = ok && r.remaining >= 0 && r.remaining <= r.requested;
            ok = ok && app.graph.isValidVertex(r.location) && r.created > 0 && (f[8] == "0" || f[8] == "1");
            bool waiting = r.status == "Pending" || r.status == "Partial";
            ok = ok && (r.donationId == -1 || app.donations.findDonation(r.donationId) != NULL);
            ok = ok && (waiting || r.status == "Completed" || r.status == "Cancelled" || r.status == "Expired" || r.status == "Failed");
            ok = ok && (!waiting || r.remaining > 0);
        }
        if (!ok) {
            rejected++;
            continue;
        }

        Donation* target = app.donations.findDonation(r.donationId);
        if ((r.status == "Pending" || r.status == "Partial") && target != NULL && target->status == "Expired") {
            r.status = "Expired";
        }
        if (r.status == "Pending" || r.status == "Partial") {
            app.requests.enqueue(r);
        } else {
            app.history.enqueue(r);
        }
        if (r.id >= app.nextRequestId) {
            app.nextRequestId = r.id + 1;
        }
    }

    ifstream distributions((folder + "distributions.txt").c_str());
    while (getline(distributions, line)) {
        if (isEmptyLine(line)) {
            continue;
        }
        Distribution d;
        bool ok = split(line, f) == 10 && app.distributionCount < MAX_DISTRIBUTIONS;
        if (ok) {
            d.id = toNumber(f[0]);
            d.donationId = toNumber(f[1]);
            d.requestId = toNumber(f[2]);
            d.donor = f[3];
            d.receiver = f[4];
            d.quantity = toNumber(f[5]);
            d.distance = toNumber(f[6]);
            d.route = f[7];
            d.status = f[8];
            d.created = toNumber(f[9]);
            ok = d.id == app.distributionCount + 1 && app.donations.findDonation(d.donationId) != NULL;
            ok = ok && requestExists(app, d.requestId) && d.quantity > 0 && d.distance >= 0 && d.created > 0;
            ok = ok && (d.status == "Assigned" || d.status == "Delivered" || d.status == "Expired");
        }
        if (!ok) {
            rejected++;
            continue;
        }
        app.distributions[app.distributionCount] = d;
        app.distributionCount++;
    }
    return rejected;
}

void saveRequest(ofstream& file, FoodRequest r) {
    file << r.id << "|" << r.name << "|" << r.type << "|" << r.category << "|" << r.requested << "|"
         << r.remaining << "|" << r.location << "|" << r.created << "|" << r.fridge << "|" << r.status << "|" << r.donationId << "\n";
}

void saveData(Replate& app) {
    ofstream locations((folder + "locations.txt").c_str());
    for (int i = 0; i < app.graph.getCount(); i++) {
        if (app.graph.isValidVertex(i)) {
            Location l = app.graph.getLocation(i);
            locations << l.id << "|" << l.name << "|" << l.type << "|" << l.x << "|" << l.y << "\n";
        }
    }

    ofstream roads((folder + "roads.txt").c_str());
    for (int a = 0; a < app.graph.getCount(); a++) {
        for (int b = a + 1; b < app.graph.getCount(); b++) {
            if (app.graph.getDistance(a, b) != NO_EDGE) {
                roads << a << "|" << b << "|" << app.graph.getDistance(a, b) << "\n";
            }
        }
    }

    ofstream donations((folder + "donations.txt").c_str());
    DonationNode* p = app.donations.getHead();
    while (p != NULL) {
        Donation d = p->data;
        donations << d.id << "|" << d.donor << "|" << d.food << "|" << d.category << "|" << d.quantity << "|"
                  << d.initial << "|" << d.location << "|" << d.deadline << "|" << d.storage << "|" << d.status << "\n";
        p = p->next;
    }

    ofstream requests((folder + "requests.txt").c_str());
    RequestNode* q = app.requests.getFront();
    while (q != NULL) {
        saveRequest(requests, q->data);
        q = q->next;
    }
    q = app.history.getFront();
    while (q != NULL) {
        saveRequest(requests, q->data);
        q = q->next;
    }

    ofstream distributions((folder + "distributions.txt").c_str());
    for (int i = 0; i < app.distributionCount; i++) {
        Distribution d = app.distributions[i];
        distributions << d.id << "|" << d.donationId << "|" << d.requestId << "|" << d.donor << "|" << d.receiver << "|"
                      << d.quantity << "|" << d.distance << "|" << d.route << "|" << d.status << "|" << d.created << "\n";
    }
}

void writeDemoData() {
    long long now = time(0);
    long long m = 60;
    long long h = 3600;

    ofstream locations((folder + "locations.txt").c_str());
    locations << "0|Anadolu Sofrası Lokantası|restaurant|140|120\n";
    locations << "1|Bereket Market|store|450|80\n";
    locations << "2|Altın Başak Fırını|bakery|770|110\n";
    locations << "3|Yeşil Bahçe Manavı|store|910|330\n";
    locations << "4|Lezzet Durağı Restoran|restaurant|130|470\n";
    locations << "5|Merkez Kavşağı|intersection|450|300\n";
    locations << "6|Doğu Kavşağı|intersection|700|330\n";
    locations << "7|Umut Eli Derneği|charity|290|230\n";
    locations << "8|Kardeşlik Gıda Bankası|foodbank|560|490\n";
    locations << "9|Şefkat Evi|charity|860|520\n";
    locations << "10|Ayşe K.|individual|320|550\n";
    locations << "11|Kuzey Köy Dayanışma Evi|charity|1010|70\n";
    locations.close();

    ofstream roads((folder + "roads.txt").c_str());
    roads << "0|7|900\n0|1|1500\n1|7|1100\n1|5|1300\n1|2|1700\n2|6|1400\n2|3|1600\n3|6|1000\n3|9|1200\n";
    roads << "4|7|1500\n4|10|1100\n4|5|1900\n5|7|800\n5|6|1300\n5|8|1200\n6|8|1100\n6|9|1500\n8|10|1400\n";
    roads.close();

    ofstream donations((folder + "donations.txt").c_str());
    donations << "1|Anadolu Sofrası Lokantası|Etli Pilav|Hazır Yemek|40|40|0|" << now + 2 * h << "|Normal|Available\n";
    donations << "2|Bereket Market|Meyveli Yoğurt|Süt Ürünleri|20|20|1|" << now + 20 * h << "|Soğuk|Available\n";
    donations << "3|Altın Başak Fırını|Taze Ekmek|Unlu Mamul|30|30|2|" << now + 10 * h << "|Normal|Available\n";
    donations << "4|Yeşil Bahçe Manavı|Mevsim Sebzeleri|Meyve-Sebze|25|25|3|" << now + 30 * h << "|Normal|Available\n";
    donations << "5|Lezzet Durağı Restoran|Mercimek Çorbası|Hazır Yemek|25|25|4|" << now + 5 * h << "|Normal|Available\n";
    donations << "6|Anadolu Sofrası Lokantası|Sebzeli Makarna|Hazır Yemek|15|15|0|" << now - 1 * h << "|Normal|Available\n";
    donations << "7|Bereket Market|Paketli Bisküvi|Paketli Gıda|50|50|1|" << now + 72 * h << "|Normal|Available\n";
    donations << "8|Altın Başak Fırını|Susamlı Simit|Unlu Mamul|20|20|2|" << now + 25 * m << "|Normal|Available\n";
    donations << "9|Yeşil Bahçe Manavı|Amasya Elması|Meyve-Sebze|30|30|3|" << now + 48 * h << "|Normal|Available\n";
    donations << "10|Lezzet Durağı Restoran|Tavuk Sote|Hazır Yemek|20|20|4|" << now + 4 * h << "|Normal|Available\n";
    donations << "11|Bereket Market|Ayran|Süt Ürünleri|15|15|1|" << now + 24 * h << "|Soğuk|Available\n";
    donations << "12|Yeşil Bahçe Manavı|Dilimlenmiş Meyve Tabağı|Meyve-Sebze|10|10|3|" << now + 13 * m << "|Soğuk|Available\n";
    donations.close();

    ofstream requests((folder + "requests.txt").c_str());
    requests << "1|Umut Eli Derneği|Dernek|Hazır Yemek|15|15|7|" << now - 5 * h << "|0|Pending|1\n";
    requests << "2|Kardeşlik Gıda Bankası|Gıda Bankası|Süt Ürünleri|20|20|8|" << now - 4 * h << "|1|Pending|2\n";
    requests << "3|Kardeşlik Gıda Bankası|Gıda Bankası|Hazır Yemek|25|25|8|" << now - 4 * h + 5 * m << "|1|Pending|5\n";
    requests << "4|Şefkat Evi|Dernek|Meyve-Sebze|20|20|9|" << now - 3 * h << "|1|Pending|4\n";
    requests << "5|Ayşe K.|Bireysel|Unlu Mamul|5|5|10|" << now - 3 * h + 10 * m << "|0|Pending|8\n";
    requests << "6|Kuzey Köy Dayanışma Evi|Dernek|Paketli Gıda|20|20|11|" << now - 2 * h << "|0|Pending|7\n";
    requests << "7|Şefkat Evi|Dernek|Unlu Mamul|15|15|9|" << now - 2 * h + 15 * m << "|1|Pending|8\n";
    requests << "8|Umut Eli Derneği|Dernek|Süt Ürünleri|10|10|7|" << now - 1 * h << "|0|Pending|11\n";
    requests << "9|Şefkat Evi|Dernek|Meyve-Sebze|10|10|9|" << now - 1 * h + 10 * m << "|1|Pending|12\n";
    requests.close();

    ofstream distributions((folder + "distributions.txt").c_str());
    distributions.close();
}

int generateDemoData() {
    if (anyDataExists()) {
        cout << "data klasöründe zaten kayıt var. Hiçbir dosya değiştirilmedi." << endl;
        return 1;
    }
    writeDemoData();
    cout << "Demo verisi oluşturuldu: " << folder << endl;
    return 0;
}

#endif
