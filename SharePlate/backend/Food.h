#ifndef FOOD_H
#define FOOD_H

#include "Models.h"
#include <vector>
#include <string>

bool addFood(
    const Food& newFood,
    vector<Food>& foods,
    string& message
);

bool updateFood(
    int foodID,
    int donorID,
    const Food& updatedFood,
    vector<Food>& foods,
    string& message
);

bool cancelFood(
    int foodID,
    int donorID,
    vector<Food>& foods,
    string& message
);

vector<Food> getAvailableFood(
    const vector<Food>& foods
);

#endif