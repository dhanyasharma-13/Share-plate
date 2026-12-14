#include "Food.h"

bool addFood(
    const Food& newFood,
    vector<Food>& foods,
    string& message
) {
    if (newFood.foodName.empty() ||
        newFood.category.empty() ||
        newFood.quantity <= 0 ||
        newFood.donorID <= 0 ||
        newFood.location.empty()) {

        message = "Invalid food details.";
        return false;
    }

    Food food = newFood;
    food.status = "AVAILABLE";

    foods.push_back(food);

    message = "Food donation added successfully.";
    return true;
}

bool updateFood(
    int foodID,
    int donorID,
    const Food& updatedFood,
    vector<Food>& foods,
    string& message
) {
    for (auto& food : foods) {

        if (food.foodID == foodID &&
            food.donorID == donorID) {

            if (food.status != "AVAILABLE") {
                message = "Only available food can be updated.";
                return false;
            }

            if (updatedFood.quantity <= 0 ||
                updatedFood.foodName.empty()) {
                message = "Invalid updated food details.";
                return false;
            }

            food.foodName = updatedFood.foodName;
            food.category = updatedFood.category;
            food.quantity = updatedFood.quantity;
            food.unit = updatedFood.unit;
            food.location = updatedFood.location;
            food.preparedTime = updatedFood.preparedTime;
            food.consumeBefore = updatedFood.consumeBefore;

            message = "Food updated successfully.";
            return true;
        }
    }

    message = "Food not found or donor not authorised.";
    return false;
}

bool cancelFood(
    int foodID,
    int donorID,
    vector<Food>& foods,
    string& message
) {
    for (auto& food : foods) {

        if (food.foodID == foodID &&
            food.donorID == donorID) {

            if (food.status != "AVAILABLE") {
                message = "This donation cannot be cancelled.";
                return false;
            }

            food.status = "CANCELLED";

            message = "Food donation cancelled.";
            return true;
        }
    }

    message = "Food not found or donor not authorised.";
    return false;
}

vector<Food> getAvailableFood(
    const vector<Food>& foods
) {
    vector<Food> available;

    for (const auto& food : foods) {
        if (food.status == "AVAILABLE") {
            available.push_back(food);
        }
    }

    return available;
}