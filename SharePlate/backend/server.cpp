
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <exception>

#include "httplib.h"
#include "json.hpp"

#include "Models.h"
#include "Food.h"
#include "Storage.h"

using namespace std;
using json = nlohmann::json;

int main() {

    httplib::Server server;

    // Allow frontend requests
    server.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, POST, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });

    // Test connection
    server.Get("/api/test",
        [](const httplib::Request& req, httplib::Response& res) {
            json response;
            response["project"] = "SharePlate";
            response["message"] = "Backend connected successfully!";
            res.set_content(response.dump(), "application/json");
        });

    // Donation preflight
    server.Options("/api/donations",
        [](const httplib::Request& req, httplib::Response& res) {
            res.status = 204;
        });

    // Receive food donation
    server.Post("/api/donations",
        [](const httplib::Request& req, httplib::Response& res) {
            try {
                json data = json::parse(req.body);

                Food food;

                food.foodID = 1;
                food.foodName = data.at("foodName").get<string>();
                food.category = data.at("foodCategory").get<string>();
                food.quantity = data.at("quantity").get<int>();
                food.unit = "servings";
                food.donorID = 1;
                food.location = data.at("location").get<string>();
                food.preparedTime = data.at("preparedDate").get<string>();
                food.consumeBefore = data.at("expiryDate").get<string>();
                food.status = "AVAILABLE";

                vector<Food> foods;
                loadFoods(foods);

                int nextID = 1;

                for (const auto& existing : foods) {
                    if (existing.foodID >= nextID) {
                        nextID = existing.foodID + 1;
                    }
                }

                food.foodID = nextID;

                string message;

                if (!addFood(food, foods, message)) {
                    res.status = 400;
                    res.set_content(
                        json{{"message", message}}.dump(),
                        "application/json"
                    );
                    return;
                }

                if (!saveFoods(foods)) {
                    res.status = 500;
                    res.set_content(
                        json{{"message", "Could not save donation."}}.dump(),
                        "application/json"
                    );
                    return;
                }

                res.set_content(
                    json{
                        {"success", true},
                        {"message", message},
                        {"foodID", food.foodID}
                    }.dump(),
                    "application/json"
                );
            }
            catch (const exception& e) {
                res.status = 400;
                res.set_content(
                    R"({"message":"Invalid donation data."})",
                    "application/json"
                );
            }
        });

    // Get available foods
    server.Get("/api/foods",
        [](const httplib::Request& req, httplib::Response& res) {

            vector<Food> foods;
            loadFoods(foods);

            json result = json::array();

            for (const auto& food : foods) {
                if (food.status == "AVAILABLE") {
                    result.push_back({
                        {"id", food.foodID},
                        {"foodName", food.foodName},
                        {"foodCategory", food.category},
                        {"quantity", food.quantity},
                        {"donorName", "Donor"},
                        {"location", food.location},
                        {"expiryDate", food.consumeBefore},
                        {"description", ""}
                    });
                }
            }

            res.set_content(result.dump(), "application/json");
        });

    // Request preflight
    server.Options("/api/requests",
        [](const httplib::Request& req, httplib::Response& res) {
            res.status = 204;
        });

    // Submit food request
    server.Post("/api/requests",
        [](const httplib::Request& req, httplib::Response& res) {
            try {
                json data = json::parse(req.body);

                int foodID = data.at("foodID").get<int>();
                int quantity = data.at("requestedQuantity").get<int>();

                vector<Food> foods;
                vector<Request> requests;

                loadFoods(foods);
                loadRequests(requests);

                auto it = find_if(
                    foods.begin(), foods.end(),
                    [foodID](const Food& food) {
                        return food.foodID == foodID &&
                               food.status == "AVAILABLE";
                    });

                if (it == foods.end() ||
                    quantity <= 0 ||
                    quantity > it->quantity) {

                    res.status = 400;
                    res.set_content(
                        R"({"message":"Food unavailable or invalid quantity."})",
                        "application/json"
                    );
                    return;
                }

                Request request;
                request.requestID = 1;

                for (const auto& r : requests) {
                    if (r.requestID >= request.requestID) {
                        request.requestID = r.requestID + 1;
                    }
                }

                request.foodID = foodID;
                request.recipientID = 1;
                request.requestedQuantity = quantity;
                request.status = "PENDING";

                it->quantity -= quantity;

                if (it->quantity == 0) {
                    it->status = "RESERVED";
                }

                requests.push_back(request);

                if (!saveFoods(foods) || !saveRequests(requests)) {
                    res.status = 500;
                    res.set_content(
                        R"({"message":"Could not save request."})",
                        "application/json"
                    );
                    return;
                }

                json response;
                response["success"] = true;
                response["message"] = "Food request submitted successfully!";
                response["requestID"] = request.requestID;

                res.set_content(response.dump(), "application/json");
            }
            catch (const exception& e) {
                res.status = 400;
                res.set_content(
                    R"({"message":"Invalid request data."})",
                    "application/json"
                );
            }
        });

    // Get all food requests
    server.Get("/api/requests",
        [](const httplib::Request& req, httplib::Response& res) {

            vector<Request> requests;
            loadRequests(requests);

            json result = json::array();

            for (const auto& request : requests) {
                result.push_back({
                    {"requestID", request.requestID},
                    {"foodID", request.foodID},
                    {"recipientID", request.recipientID},
                    {"requestedQuantity", request.requestedQuantity},
                    {"status", request.status}
                });
            }

            res.set_content(result.dump(), "application/json");
        });

    // Preflight for delivery status updates
    server.Options("/api/requests/:id/status",
        [](const httplib::Request& req, httplib::Response& res) {
            res.status = 204;
        });

    // Update delivery status
    server.Post("/api/requests/:id/status",
        [](const httplib::Request& req, httplib::Response& res) {
            try {
                int requestID = stoi(req.path_params.at("id"));

                if (requestID <= 0) {
                    res.status = 400;
                    res.set_content(
                        R"({"message":"Invalid request ID."})",
                        "application/json"
                    );
                    return;
                }

                json data = json::parse(req.body);
                string newStatus = data.at("status").get<string>();

                if (newStatus != "ACCEPTED" &&
                    newStatus != "DELIVERED") {

                    res.status = 400;
                    res.set_content(
                        R"({"message":"Invalid delivery status."})",
                        "application/json"
                    );
                    return;
                }

                vector<Request> requests;
                loadRequests(requests);

                auto it = find_if(
                    requests.begin(),
                    requests.end(),
                    [requestID](const Request& r) {
                        return r.requestID == requestID;
                    });

                if (it == requests.end()) {
                    res.status = 404;
                    res.set_content(
                        R"({"message":"Request not found."})",
                        "application/json"
                    );
                    return;
                }

                // Only PENDING requests can be accepted
                if (newStatus == "ACCEPTED" &&
                    it->status != "PENDING") {

                    res.status = 400;
                    res.set_content(
                        R"({"message":"Only pending requests can be accepted."})",
                        "application/json"
                    );
                    return;
                }

                // Only ACCEPTED requests can be delivered
                if (newStatus == "DELIVERED" &&
                    it->status != "ACCEPTED") {

                    res.status = 400;
                    res.set_content(
                        R"({"message":"Accept the request before completing delivery."})",
                        "application/json"
                    );
                    return;
                }

                it->status = newStatus;

                if (!saveRequests(requests)) {
                    res.status = 500;
                    res.set_content(
                        R"({"message":"Could not save delivery status."})",
                        "application/json"
                    );
                    return;
                }

                res.set_content(
                    json{
                        {"success", true},
                        {"message", "Delivery status updated successfully!"},
                        {"requestID", requestID},
                        {"status", newStatus}
                    }.dump(),
                    "application/json"
                );
            }
            catch (const exception& e) {
                res.status = 400;
                res.set_content(
                    R"({"message":"Invalid delivery update."})",
                    "application/json"
                );
            }
        });

    // Start server
    cout << "SharePlate server starting..." << endl;
    cout << "Open http://localhost:8080/api/test" << endl;

    const char* portEnv = std::getenv("PORT");
    int port = portEnv ? std::stoi(portEnv) : 8080;

    server.listen("0.0.0.0", port);

    return 0;
}
