
#include "Storage.h"
#include <fstream>
#include <sstream>

// ================= USER STORAGE =================


bool saveUsers(const vector<User>& users) {
    ofstream file("../data/users.csv");

    if (!file.is_open())
        return false;

    file << "userID,name,email,role,location,passwordHash\n";

    for (const auto& u : users) {
        file << u.userID << ","
             << u.name << ","
             << u.email << ","
             << u.role << ","
             << u.location << ","
             << u.passwordHash << "\n";
    }

    return true;
}

bool loadUsers(vector<User>& users) {
    ifstream file("../data/users.csv");

    if (!file.is_open())
        return false;

    users.clear();

    string line;
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string value;
        User u;

        getline(ss, value, ',');
        u.userID = stoi(value);

        getline(ss, u.name, ',');
        getline(ss, u.email, ',');
        getline(ss, u.role, ',');
        getline(ss, u.location, ',');
        getline(ss, u.passwordHash, ',');

        users.push_back(u);
    }

    return true;
}


// ================= FOOD STORAGE =================

bool saveFoods(const vector<Food>& foods) {
    ofstream file("../data/food.csv");

    if (!file.is_open())
        return false;

    file << "foodID,foodName,category,quantity,unit,donorID,location,preparedTime,consumeBefore,status\n";

    for (const auto& f : foods) {
        file << f.foodID << ","
             << f.foodName << ","
             << f.category << ","
             << f.quantity << ","
             << f.unit << ","
             << f.donorID << ","
             << f.location << ","
             << f.preparedTime << ","
             << f.consumeBefore << ","
             << f.status << "\n";
    }

    return true;
}

bool loadFoods(vector<Food>& foods) {
    ifstream file("../data/food.csv");

    if (!file.is_open())
        return false;

    foods.clear();

    string line;
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string value;
        Food f;

        getline(ss, value, ',');
        f.foodID = stoi(value);

        getline(ss, f.foodName, ',');
        getline(ss, f.category, ',');

        getline(ss, value, ',');
        f.quantity = stoi(value);

        getline(ss, f.unit, ',');

        getline(ss, value, ',');
        f.donorID = stoi(value);

        getline(ss, f.location, ',');
        getline(ss, f.preparedTime, ',');
        getline(ss, f.consumeBefore, ',');
        getline(ss, f.status, ',');

        foods.push_back(f);
    }

    return true;
}

// ================= RECIPIENT REQUEST STORAGE =================

bool saveRecipientNeeds(const vector<RecipientNeed>& needs) {
    ofstream file("../data/requests.csv");

    if (!file.is_open())
        return false;

    file << "recipientID,requiredCategory,requiredQuantity,location,urgency\n";

    for (const auto& need : needs) {
        file << need.recipientID << ","
             << need.requiredCategory << ","
             << need.requiredQuantity << ","
             << need.location << ","
             << need.urgency << "\n";
    }

    return true;
}

bool loadRecipientNeeds(vector<RecipientNeed>& needs) {
    ifstream file("../data/requests.csv");

    if (!file.is_open())
        return false;

    needs.clear();

    string line;
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string value;
        RecipientNeed need;

        getline(ss, value, ',');
        need.recipientID = stoi(value);

        getline(ss, need.requiredCategory, ',');

        getline(ss, value, ',');
        need.requiredQuantity = stoi(value);

        getline(ss, need.location, ',');
        getline(ss, need.urgency, ',');

        needs.push_back(need);
    }

    return true;
}

// Food request storage
bool saveRequests(const vector<Request>& requests) {
    ofstream file("../data/history.csv");

    if (!file.is_open()) {
        return false;
    }

    file << "requestID,foodID,recipientID,requestedQuantity,status\n";

    for (const auto& request : requests) {
        file << request.requestID << ","
             << request.foodID << ","
             << request.recipientID << ","
             << request.requestedQuantity << ","
             << request.status << "\n";
    }

    return true;
}

bool loadRequests(vector<Request>& requests) {
    ifstream file("../data/history.csv");

    if (!file.is_open()) {
        return false;
    }

    requests.clear();

    string line;
    getline(file, line); // Skip header

    while (getline(file, line)) {
        stringstream ss(line);
        string value;
        Request request;

        getline(ss, value, ',');
        request.requestID = stoi(value);

        getline(ss, value, ',');
        request.foodID = stoi(value);

        getline(ss, value, ',');
        request.recipientID = stoi(value);

        getline(ss, value, ',');
        request.requestedQuantity = stoi(value);

        getline(ss, request.status);

        requests.push_back(request);
    }

    return true;
}
