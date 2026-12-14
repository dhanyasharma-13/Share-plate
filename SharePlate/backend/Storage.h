
#ifndef STORAGE_H
#define STORAGE_H

#include "Models.h"
#include <vector>

// User storage
bool saveUsers(const vector<User>& users);
bool loadUsers(vector<User>& users);

// Food storage
bool saveFoods(const vector<Food>& foods);
bool loadFoods(vector<Food>& foods);

// Recipient request storage
bool saveRecipientNeeds(const vector<RecipientNeed>& needs);
bool loadRecipientNeeds(vector<RecipientNeed>& needs);
// Food request storage
bool saveRequests(const vector<Request>& requests);
bool loadRequests(vector<Request>& requests);

#endif
