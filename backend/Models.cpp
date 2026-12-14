#ifndef MODELS_CPP
#define MODELS_CPP

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

const int MAX_LOCATIONS = 30;
const int MAX_DISTRIBUTIONS = 500;
const int MAX_RESULTS = 300;
const int NO_EDGE = -1;
const int METERS_PER_MINUTE = 333;
const int HANDLING_MINUTES = 10;

const int CATEGORY_COUNT = 5;
const string CATEGORIES[CATEGORY_COUNT] = {"Hazır Yemek", "Unlu Mamul", "Meyve-Sebze", "Süt Ürünleri", "Paketli Gıda"};

bool isValidCategory(string category) {
    for (int i = 0; i < CATEGORY_COUNT; i++) {
        if (CATEGORIES[i] == category) {
            return true;
        }
    }
    return false;
}

bool isDonorPlace(string type) {
    return type == "restaurant" || type == "store" || type == "bakery";
}

bool isReceiverPlace(string type) {
    return type == "charity" || type == "foodbank" || type == "individual";
}

const int LETTER_COUNT = 7;
const string UPPER_LETTERS[LETTER_COUNT] = {"Ç", "Ğ", "İ", "Ö", "Ş", "Ü", "I"};
const string LOWER_LETTERS[LETTER_COUNT] = {"ç", "ğ", "i", "ö", "ş", "ü", "ı"};

string lowerText(string s) {
    string result = "";
    int i = 0;
    while (i < (int)s.length()) {
        bool replaced = false;
        for (int k = 0; k < LETTER_COUNT && !replaced; k++) {
            int size = UPPER_LETTERS[k].length();
            if (s.substr(i, size) == UPPER_LETTERS[k]) {
                result = result + LOWER_LETTERS[k];
                i = i + size;
                replaced = true;
            }
        }
        if (!replaced) {
            char c = s[i];
            if (c >= 'A' && c <= 'Z') {
                c = c + 32;
            }
            result = result + c;
            i++;
        }
    }
    return result;
}

bool containsText(string text, string word) {
    for (int i = 0; i + (int)word.length() <= (int)text.length(); i++) {
        if (text.substr(i, word.length()) == word) {
            return true;
        }
    }
    return false;
}

struct Donation {
    int id;
    string donor;
    string food;
    string category;
    int quantity;
    int initial;
    int location;
    long long deadline;
    string storage;
    string status;
};

struct FoodRequest {
    int id;
    int donationId;
    string name;
    string type;
    string category;
    int requested;
    int remaining;
    int location;
    long long created;
    bool fridge;
    string status;
};

struct Location {
    int id;
    string name;
    string type;
    int x;
    int y;
};

struct Distribution {
    int id;
    int donationId;
    int requestId;
    string donor;
    string receiver;
    int quantity;
    int distance;
    string route;
    string status;
    long long created;
};

#endif
