#include "User.h"

bool findUserByEmail(
    const string& email,
    const vector<User>& users
) {
    for (const auto& user : users) {
        if (user.email == email) {
            return true;
        }
    }

    return false;
}

bool registerUser(
    const User& newUser,
    vector<User>& users,
    string& message
) {
    if (newUser.name.empty() ||
        newUser.email.empty() ||
        newUser.location.empty()) {

        message = "Please fill all required fields.";
        return false;
    }

    if (newUser.role != "DONOR" &&
        newUser.role != "RECIPIENT" &&
        newUser.role != "VOLUNTEER") {

        message = "Invalid user role.";
        return false;
    }

    if (findUserByEmail(newUser.email, users)) {
        message = "Email already registered.";
        return false;
    }

    users.push_back(newUser);

    message = "Registration successful.";
    return true;
}