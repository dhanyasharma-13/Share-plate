
#include <iostream>
#include "Models.h"
#include "Matching.h"

using namespace std;

int main() {

    cout << "===== SHAREPLATE MATCHING TEST =====" << endl;

    // Create food donation
    Food food;
    food.foodID = 101;
    food.foodName = "Rice Meals";
    food.category = "Cooked Food";
    food.quantity = 50;
    food.unit = "plates";
    food.donorID = 1;
    food.location = "Bengaluru";
    food.preparedTime = "10:00 AM";
    food.consumeBefore = "2:00 PM";
    food.status = "Available";

    // Create recipient request
    RecipientNeed need;
    need.recipientID = 201;
    need.requiredCategory = "Cooked Food";
    need.requiredQuantity = 30;
    need.location = "Bengaluru";
    need.urgency = "Immediate";

    // Display donation details
    cout << "\n--- DONATION DETAILS ---" << endl;
    cout << "Food: " << food.foodName << endl;
    cout << "Category: " << food.category << endl;
    cout << "Quantity: " << food.quantity << " " << food.unit << endl;

    // Display recipient details
    cout << "\n--- RECIPIENT REQUEST ---" << endl;
    cout << "Required Category: " << need.requiredCategory << endl;
    cout << "Required Quantity: " << need.requiredQuantity << endl;

    // Perform matching
    bool categoryMatch = checkCategoryMatch(
        food.category,
        need.requiredCategory
    );

    bool quantityMatch = checkQuantity(
        food.quantity,
        need.requiredQuantity
    );

    // Temporary test values for urgency and distance
    int urgencyPoints =
    calculateUrgencyPriority(need.urgency);
    bool distanceMatch = true;

    int score = calculateScore(
    categoryMatch,
    quantityMatch,
    urgencyPoints,
    distanceMatch
);

    // Display results
    cout << "\n--- MATCHING RESULTS ---" << endl;

    cout << "Category Match: "
         << (categoryMatch ? "Yes" : "No") << endl;

    cout << "Quantity Match: "
         << (quantityMatch ? "Yes" : "No") << endl;

    cout << "Urgency: " << need.urgency << endl;
    cout << "Urgency Points: " << urgencyPoints << endl;

    cout << "Distance Match: "
         << (distanceMatch ? "Yes" : "No") << endl;

    cout << "Matching Score: " << score << "/100" << endl;

    if (categoryMatch && quantityMatch) {
        cout << "\nRESULT: FOOD MATCH SUCCESSFUL!" << endl;
        cout << "Remaining Quantity: "
             << food.quantity - need.requiredQuantity
             << " " << food.unit << endl;
    }
    else {
        cout << "\nRESULT: NO SUITABLE MATCH FOUND." << endl;
    }

    // Test recipient food request feature
    RecipientNeed newRequest;

    createRecipientRequest(newRequest);

    if (checkRecipientRequest(newRequest)) {
        cout << "\nFood request submitted successfully!" << endl;
    }
    else {
        cout << "\nInvalid food request. Please try again." << endl;
    }

    displayRecipientRequest(newRequest);
    
    // Test donation status management

    cout << "\n===== TESTING DONATION STATUS =====" << endl;

    // Display initial status
    displayDonationStatus(food);

    // Update status to Matched
    if (updateDonationStatus(food, "Matched")) {
        cout << "\nDonation successfully matched!" << endl;
    } else {
        cout << "\nInvalid status update!" << endl;
    }

    displayDonationStatus(food);

    // Update status to Picked Up
    if (updateDonationStatus(food, "Picked Up")) {
        cout << "\nFood successfully picked up!" << endl;
    } else {
        cout << "\nInvalid status update!" << endl;
    }

    // Update status to Completed
    if (updateDonationStatus(food, "Completed")) {
        cout << "\nDonation successfully completed!" << endl;
    } else {
        cout << "\nInvalid status update!" << endl;
    }

    displayDonationStatus(food);

    return 0;
}

