
#include "Matching.h"
#include<iostream>
using namespace std;

// Check food category
bool checkCategoryMatch(
    string foodCategory,
    string requiredCategory
) {
    return foodCategory == requiredCategory;
}

// Check food quantity
bool checkQuantity(
    int availableQuantity,
    int requestedQuantity
) {
    return availableQuantity >= requestedQuantity;
}

// Calculate urgency priority
int calculateUrgencyPriority(string urgency) {

    if (urgency == "Immediate")
        return 20;

    else if (urgency == "Within 2 hours")
        return 15;

    else if (urgency == "Tomorrow")
        return 5;

    else
        return 0;
}

// Calculate matching score
int calculateScore(
    bool categoryMatch,
    bool quantityMatch,
    int urgencyPoints,
    bool distanceMatch
) {
    int score = 0;

    if (categoryMatch)
        score += 40;

    if (quantityMatch)
        score += 30;

    score += urgencyPoints;

    if (distanceMatch)
        score += 10;

    return score;
}

// Check whether recipient request is valid
bool checkRecipientRequest(RecipientNeed need) {

    if (need.requiredCategory.empty())
        return false;

    if (need.requiredQuantity <= 0)
        return false;

    if (need.location.empty())
        return false;

    if (need.urgency.empty())
        return false;

    return true;
}

// Create recipient food request
void createRecipientRequest(RecipientNeed &need) {

    cout << "\n===== CREATE FOOD REQUEST =====" << endl;

    cout << "Enter Recipient ID: ";
    cin >> need.recipientID;

    cout << "Enter Required Food Category: ";
    getline(cin >> ws, need.requiredCategory);

    cout << "Enter Required Quantity: ";
    cin >> need.requiredQuantity;

    cout << "Enter Location: ";
    getline(cin >> ws, need.location);

    cout << "Enter Urgency (Immediate / Within 2 hours / Tomorrow): ";
    getline(cin >> ws, need.urgency);
}

// Display recipient food request
void displayRecipientRequest(RecipientNeed need) {

    cout << "\n===== RECIPIENT FOOD REQUEST =====" << endl;

    cout << "Recipient ID: " << need.recipientID << endl;
    cout << "Food Category: " << need.requiredCategory << endl;
    cout << "Required Quantity: " << need.requiredQuantity << endl;
    cout << "Location: " << need.location << endl;
    cout << "Urgency: " << need.urgency << endl;

    if (checkRecipientRequest(need))
        cout << "Request Status: Valid" << endl;
    else
        cout << "Request Status: Invalid" << endl;
}

// Update donation status
bool updateDonationStatus(Food &food, string newStatus) {

    if (food.status == "Available" &&
        newStatus == "Matched") {

        food.status = newStatus;
        return true;
    }

    else if (food.status == "Matched" &&
             newStatus == "Picked Up") {

        food.status = newStatus;
        return true;
    }

    else if (food.status == "Picked Up" &&
             newStatus == "Completed") {

        food.status = newStatus;
        return true;
    }

    return false;
}

// Display donation status
void displayDonationStatus(Food food) {

    cout << "\n===== DONATION STATUS =====" << endl;

    cout << "Food ID: " << food.foodID << endl;
    cout << "Food Name: " << food.foodName << endl;
    cout << "Current Status: " << food.status << endl;
}

