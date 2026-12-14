
#ifndef MATCHING_H
#define MATCHING_H

#include <string>
#include "Models.h"

using namespace std;

// Function to compare food and recipient needs
bool checkCategoryMatch(
    string foodCategory,
    string requiredCategory
);

// Function to check available quantity
bool checkQuantity(
    int availableQuantity,
    int requestedQuantity
);
// Calculate urgency priority
int calculateUrgencyPriority(string urgency);

// Function to calculate matching score
int calculateScore(
    bool categoryMatch,
    bool quantityMatch,
    int urgencyPoints,
    bool distanceMatch
);

// Recipient food request management
void createRecipientRequest(RecipientNeed &need);

bool checkRecipientRequest(RecipientNeed need);

void displayRecipientRequest(RecipientNeed need);

// Donation status management
bool updateDonationStatus(Food &food, string newStatus);

void displayDonationStatus(Food food);

#endif

