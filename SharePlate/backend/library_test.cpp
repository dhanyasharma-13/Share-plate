#include <iostream>
#include "httplib.h"
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

int main() {
    json test;
    test["project"] = "SharePlate";
    test["status"] = "Libraries working";

    cout << test.dump(4) << endl;

    httplib::Server server;

    cout << "Both libraries loaded successfully!" << endl;

    return 0;
}