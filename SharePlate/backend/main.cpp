
#include <iostream>
#include <vector>
#include <string>
#include <limits>

#include "Models.h"
#include "User.h"
#include "Food.h"
#include "Storage.h"
#include "Matching.h"

using namespace std;

int getNextUserID(const vector<User>& users) {
    int maxID = 0;

    for (const auto& user : users) {
        if (user.userID > maxID)
            maxID = user.userID;
    }

    return maxID + 1;
}

int getNextFoodID(const vector<Food>& foods) {
    int maxID = 100;

    for (const auto& food : foods) {
        if (food.foodID > maxID)
            maxID = food.foodID;
    }

    return maxID + 1;
}

int main() {
    vector<User> users;
    vector<Food> foods;
    vector<RecipientNeed> needs;
    string message;

    loadUsers(users);
    loadFoods(foods);
    loadRecipientNeeds(needs);

    int choice;

    do {
        
        cout << "1. Register User\n";
        cout << "2. Add Food Donation\n";
        cout << "3. View Available Food\n";
        cout << "4. Edit Food Donation\n";
        cout << "5. Cancel Food Donation\n";
        cout << "6. Exit\n";
        cout << "7. Create Recipient Request\n";
        cout << "8. Find Matching Food\n";
        cout << "9. View All Recipient Requests\n";
        cout << "\nEnter your choice: " << flush;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout<<"You entered: "<<choice<<endl;
        if (choice == 1) {
            User u;

            u.userID = getNextUserID(users);

            cout << "Enter name: ";
            getline(cin, u.name);

            cout << "Enter email: ";
            getline(cin, u.email);

            cout << "Enter role (DONOR/RECIPIENT/VOLUNTEER): ";
            getline(cin, u.role);

            cout << "Enter location: ";
            getline(cin, u.location);

            if (registerUser(u, users, message)) {
                saveUsers(users);
            }

            cout << message << endl;
        }

        else if (choice == 2) {
            Food f;

            f.foodID = getNextFoodID(foods);

            cout << "Enter food name: ";
            getline(cin, f.foodName);

            cout << "Enter category: ";
            getline(cin, f.category);

            cout << "Enter quantity: ";
            cin >> f.quantity;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter unit (MEALS/KG/PLATES): ";
            getline(cin, f.unit);

            cout << "Enter donor ID: ";
            cin >> f.donorID;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter location: ";
            getline(cin, f.location);

            cout << "Enter prepared time: ";
            getline(cin, f.preparedTime);

            cout << "Enter consume-before time: ";
            getline(cin, f.consumeBefore);

            if (addFood(f, foods, message)) {
                saveFoods(foods);
            }

            cout << message << endl;
        }

        else if (choice == 3) {
            vector<Food> available = getAvailableFood(foods);

            cout << "\n--- AVAILABLE FOOD ---\n";

            if (available.empty()) {
                cout << "No available donations.\n";
            }

            for (const auto& f : available) {
                cout << "ID: " << f.foodID
                     << " | Food: " << f.foodName
                     << " | Quantity: " << f.quantity
                     << " " << f.unit
                     << " | Location: " << f.location
                     << endl;
            }
        }

        else if (choice == 4) {
            cout << "EDIT OPTION SELECTED" << endl;
            int foodID, donorID;
        
            Food updatedFood;
        
            cout << "Enter Food ID to edit: ";
            cin >> foodID;
        
            cout << "Enter your Donor ID: ";
            cin >> donorID;
        
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
            cout << "Enter new food name: ";
            getline(cin, updatedFood.foodName);
        
            cout << "Enter new category: ";
            getline(cin, updatedFood.category);
        
            cout << "Enter new quantity: ";
            cin >> updatedFood.quantity;
        
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
            cout << "Enter new unit: ";
            getline(cin, updatedFood.unit);
        
            cout << "Enter new location: ";
            getline(cin, updatedFood.location);
        
            cout << "Enter new prepared time: ";
            getline(cin, updatedFood.preparedTime);
        
            cout << "Enter new consume-before time: ";
            getline(cin, updatedFood.consumeBefore);
        
            if (updateFood(foodID, donorID, updatedFood, foods, message)) {
                saveFoods(foods);
            }
        
            cout << message << endl;
        }
        else if (choice == 5) {
           int foodID, donorID;
       
           cout << "Enter Food ID to cancel: ";
           cin >> foodID;
           cout << "Enter your Donor ID: ";
           cin >> donorID;
           if (cancelFood(foodID, donorID, foods, message)) {
               saveFoods(foods);
           }
           cout << message << endl;
        } 
        else if (choice == 7) {
            RecipientNeed need;
        
            cout << "\n===== CREATE RECIPIENT REQUEST =====\n";
        
            cout << "Enter Recipient ID: ";
            cin >> need.recipientID;
        
            cout << "Enter required food category: ";
            getline(cin >> ws, need.requiredCategory);
        
            cout << "Enter required quantity: ";
            cin >> need.requiredQuantity;
        
            cout << "Enter location: ";
            getline(cin >> ws, need.location);
        
            cout << "Enter urgency (Immediate / Within 2 hours / Tomorrow): ";
            getline(cin >> ws, need.urgency);
            if (checkRecipientRequest(need)) {
                needs.push_back(need);
            
                if (saveRecipientNeeds(needs)) {
                    cout << "\nFood request submitted and saved successfully!\n";
                }
                else {
                    cout << "\nRequest created, but saving failed.\n";
                }
            
                displayRecipientRequest(need);
            }
            
            else {
                cout << "\nInvalid food request.\n";
            }
        }

        else if (choice == 8) {
            RecipientNeed need;
            cout << "\n===== FIND MATCHING FOOD =====\n";
            cout << "Enter Recipient ID: ";
            cin >> need.recipientID;
            cout << "Enter required food category: ";
            getline(cin >> ws, need.requiredCategory);
            cout << "Enter required quantity: ";
            cin >> need.requiredQuantity;
            cout << "Enter location: ";
            getline(cin >> ws, need.location);
            cout << "Enter urgency (Immediate / Within 2 hours / Tomorrow): ";
            getline(cin >> ws, need.urgency);
            if (!checkRecipientRequest(need)) {
                cout << "\nInvalid recipient request.\n";
            }
            else {
                needs.push_back(need);
            
                if (saveRecipientNeeds(needs)) {
                    cout << "\nRecipient request saved successfully!\n";
                }
                else {
                    cout << "\nCould not save recipient request.\n";
                }
            
                cout << "\n===== MATCHING RESULTS =====\n";
            }
        }
        else if (choice == 9) {
               cout << "\n===== ALL RECIPIENT REQUESTS =====\n";
           
               if (needs.empty()) {
                   cout << "No recipient requests found.\n";
               }
               else {
                   for (const auto& need : needs) {
                       displayRecipientRequest(need);
                       cout << "-----------------------------\n";
                   }
               }
        }


        
        else if (choice == 6) {
            cout << "EXIT OPTION REACHED\n";
        }

        else {
            cout << "INVALID OPTION.\n";
        }

    } while (choice != 6);

    return 0;
}
