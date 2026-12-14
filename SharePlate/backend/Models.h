#ifndef MODELS_H
#define MODELS_H

#include <string>
using namespace std;

struct User {
    int userID;
    string name;
    string email;
    string role;
    string location;
    string passwordHash;
};

struct Food {
    int foodID;
    string foodName;
    string category;
    int quantity;
    string unit;
    int donorID;
    string location;
    string preparedTime;
    string consumeBefore;
    string status;     // AVAILABLE, RESERVED, CANCELLED, COMPLETED
};

struct Request {
    int requestID;
    int foodID;
    int recipientID;
    int requestedQuantity;
    string status;
};

struct Volunteer {
    int volunteerID;
    string name;
    string phone;
    string location;
    bool available;
};

struct Delivery {
    int deliveryID;
    int requestID;
    int volunteerID;
    string pickupStatus;
    string deliveryStatus;
};
struct RecipientNeed {
    int recipientID;
    string requiredCategory;
    int requiredQuantity;
    string location;
    string urgency;
};
#endif