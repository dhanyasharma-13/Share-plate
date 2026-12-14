#ifndef USER_H
#define USER_H

#include "Models.h"
#include <vector>
#include <string>

bool registerUser(
    const User& newUser,
    vector<User>& users,
    string& message
);

bool findUserByEmail(
    const string& email,
    const vector<User>& users
);

#endif