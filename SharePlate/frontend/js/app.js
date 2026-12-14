
/* =========================================
   SHAREPLATE - MAIN JAVASCRIPT
   ========================================= */

console.log("SharePlate JavaScript loaded!");

const API_BASE = "http://localhost:8080";
const VOLUNTEERS = "shareplate_volunteers";

// =========================================
// 1. COMMON HELPER FUNCTIONS
// =========================================

function getData(key) {
    try {
        return JSON.parse(localStorage.getItem(key)) || [];
    } catch {
        return [];
    }
}

function saveData(key, data) {
    localStorage.setItem(key, JSON.stringify(data));
}

function generateId() {
    return "SP" + Date.now() +
        Math.random().toString(36).substring(2, 6);
}

function safeText(value) {
    return String(value ?? "").replace(
        /[&<>"']/g,
        char => ({
            "&": "&amp;",
            "<": "&lt;",
            ">": "&gt;",
            '"': "&quot;",
            "'": "&#39;"
        })[char]
    );
}

function setText(id, value) {
    const element = document.getElementById(id);
    if (element) element.textContent = value;
}

// Supports either id or foodID from the backend.
function getFoodId(food) {
    return food.foodID ?? food.id;
}

async function apiRequest(endpoint, options = {}) {
    const response = await fetch(`${API_BASE}${endpoint}`, {
        ...options,
        headers: {
            ...(options.body
                ? { "Content-Type": "application/json" }
                : {}),
            ...(options.headers || {})
        }
    });

    const text = await response.text();
    let result;

    try {
        result = text ? JSON.parse(text) : [];
    } catch {
        throw new Error("Invalid response from server.");
    }

    if (!response.ok) {
        throw new Error(
            result.message || `Server error (${response.status})`
        );
    }

    return result;
}

async function getBackendData() {
    const [donations, requests] = await Promise.all([
        apiRequest("/api/foods"),
        apiRequest("/api/requests")
    ]);

    return {
        donations: Array.isArray(donations) ? donations : [],
        requests: Array.isArray(requests) ? requests : []
    };
}

// =========================================
// 2. DONOR PAGE
// =========================================

function setupDonation() {
    const form = document.getElementById("donationForm");
    if (!form) return;

    const message = document.getElementById("donationMessage");

    form.addEventListener("submit", async function(event) {
        event.preventDefault();

        const donorName = document.getElementById("donorName").value.trim();
        const donorPhone = document.getElementById("donorPhone").value.trim();
        const foodName = document.getElementById("foodName").value.trim();
        const foodCategory = document.getElementById("foodCategory").value;
        const quantity = Number(document.getElementById("quantity").value);
        const preparedDate = document.getElementById("preparedDate").value;
        const expiryDate = document.getElementById("expiryDate").value;
        const location = document.getElementById("location").value.trim();
        const description = document.getElementById("description").value.trim();
        const safe = document.getElementById("foodSafe").checked;

        if (
            !donorName || !donorPhone || !foodName ||
            !foodCategory || !Number.isInteger(quantity) ||
            quantity < 1 || !preparedDate || !expiryDate ||
            !location || !safe
        ) {
            message.textContent = "Please complete all required fields.";
            return;
        }

        if (!/^[0-9+() -]{8,16}$/.test(donorPhone)) {
            message.textContent = "Enter a valid phone number.";
            return;
        }

        if (new Date(expiryDate) <= new Date()) {
            message.textContent = "Expiry date must be in the future.";
            return;
        }

        if (new Date(preparedDate + "T00:00:00") > new Date()) {
            message.textContent = "Preparation date cannot be in the future.";
            return;
        }

        const donation = {
            donorName,
            donorPhone,
            foodName,
            foodCategory,
            quantity,
            preparedDate,
            expiryDate,
            location,
            description
        };

        try {
            message.textContent = "Submitting donation...";

            const result = await apiRequest("/api/donations", {
                method: "POST",
                body: JSON.stringify(donation)
            });

            message.textContent =
                "Donation submitted successfully! Food ID: " +
                (result.foodID ?? result.id ?? "Saved");

            form.reset();
            await updateStatistics();

        } catch (error) {
            message.textContent = "Error: " + error.message;
            console.error(error);
        }
    });
}

// =========================================
// 3. RECIPIENT PAGE
// =========================================

async function displayFood() {
    const foodList = document.getElementById("foodList");
    if (!foodList) return;

    const searchInput = document.getElementById("searchFood");
    const categoryFilter = document.getElementById("filterCategory");

    try {
        foodList.innerHTML = "<p>Loading available food...</p>";

        const donations = await apiRequest("/api/foods");

        const search = searchInput
            ? searchInput.value.trim().toLowerCase()
            : "";

        const category = categoryFilter
            ? categoryFilter.value
            : "";

        const filtered = donations.filter(food => {
            const matchesSearch =
                `${food.foodName} ${food.location} ${food.donorName}`
                    .toLowerCase().includes(search);

            const matchesCategory =
                !category || food.foodCategory === category;

            const matchesExpiry =
                !food.expiryDate ||
                Number.isNaN(new Date(food.expiryDate).getTime()) ||
                new Date(food.expiryDate) > new Date();

            return matchesSearch &&
                matchesCategory &&
                matchesExpiry &&
                Number(food.quantity) > 0;
        });

        if (filtered.length === 0) {
            foodList.innerHTML = "<p>No available food found.</p>";
            return;
        }

        foodList.innerHTML = filtered.map(food => `
            <div class="food-card">
                <h3>🍱 ${safeText(food.foodName)}</h3>
                <p><strong>Donor:</strong> ${safeText(food.donorName)}</p>
                <p><strong>Category:</strong> ${safeText(food.foodCategory)}</p>
                <p><strong>Quantity:</strong> ${safeText(food.quantity)} servings</p>
                <p><strong>Location:</strong> ${safeText(food.location)}</p>
                <p><strong>Expiry:</strong> ${safeText(food.expiryDate)}</p>
                <p>${safeText(food.description)}</p>
                <button class="btn" data-request-id="${safeText(getFoodId(food))}">
                    Request Food
                </button>
            </div>
        `).join("");

        foodList.querySelectorAll("[data-request-id]")
            .forEach(button => {
                button.addEventListener("click", function() {
                    requestFood(this.dataset.requestId);
                });
            });

    } catch (error) {
        foodList.innerHTML = "<p>Unable to load food. Please try again.</p>";
        console.error("Food loading error:", error);
    }
}

async function requestFood(foodId) {
    try {
        const donations = await apiRequest("/api/foods");

        const food = donations.find(
            item => Number(getFoodId(item)) === Number(foodId)
        );

        if (!food) {
            alert("This food is no longer available.");
            return;
        }

        const recipientName = prompt("Enter your name or organization name:");
        if (!recipientName || !recipientName.trim()) return;

        const phone = prompt("Enter your contact number:");

        if (!phone || !/^[0-9+() -]{8,16}$/.test(phone.trim())) {
            alert("Enter a valid phone number.");
            return;
        }

        const quantity = Number(prompt(
            "How many servings do you need? Available: " + food.quantity
        ));

        if (
            !Number.isInteger(quantity) ||
            quantity < 1 ||
            quantity > Number(food.quantity)
        ) {
            alert("Please enter a valid available quantity.");
            return;
        }

        await apiRequest("/api/requests", {
            method: "POST",
            body: JSON.stringify({
                foodID: Number(foodId),
                requestedQuantity: quantity
            })
        });

        alert("Food request submitted successfully!");

        await displayFood();
        await displayMyRequests();
        await updateStatistics();

    } catch (error) {
        alert("Error: " + error.message);
        console.error(error);
    }
}

async function displayMyRequests() {
    const container = document.getElementById("myRequests");
    if (!container) return;

    try {
        container.innerHTML = "<p>Loading your requests...</p>";

        const { donations, requests } = await getBackendData();

        if (requests.length === 0) {
            container.innerHTML = "<p>No food requests submitted yet.</p>";
            return;
        }

        container.innerHTML = requests.map(request => {
            const food = donations.find(
                item => Number(getFoodId(item)) === Number(request.foodID)
            );

            return `
                <div class="request-item">
                    <div>
                        <h3>${safeText(food ? food.foodName : "Food ID " + request.foodID)}</h3>
                        <p>Recipient: ${safeText(request.recipientID ?? "Recipient")}</p>
                        <p>Quantity: ${safeText(request.requestedQuantity)}</p>
                    </div>
                    <span class="status">${safeText(request.status)}</span>
                </div>
            `;
        }).join("");

    } catch (error) {
        container.innerHTML = "<p>Unable to load your requests.</p>";
        console.error(error);
    }
}

// =========================================
// 4. VOLUNTEER PAGE
// =========================================

function setupVolunteer() {
    const form = document.getElementById("volunteerForm");
    if (!form) return;

    const message = document.getElementById("volunteerMessage");

    form.addEventListener("submit", function(event) {
        event.preventDefault();

        const name = document.getElementById("volunteerName").value.trim();
        const phone = document.getElementById("volunteerPhone").value.trim();
        const area = document.getElementById("volunteerArea").value.trim();
        const availability = document.getElementById("availability").value;

        if (!name || !area || !/^[0-9+() -]{8,16}$/.test(phone)) {
            message.textContent = "Enter valid volunteer details.";
            return;
        }

        const volunteer = {
            id: generateId(),
            name,
            phone,
            area,
            availability,
            createdAt: new Date().toISOString()
        };

        const volunteers = getData(VOLUNTEERS);
        volunteers.unshift(volunteer);
        saveData(VOLUNTEERS, volunteers);

        form.reset();
        message.textContent = "Volunteer registered successfully!";

        updateStatistics();
        displayDashboard();
    });
}

// =========================================
// 5. DELIVERY PAGE
// =========================================


async function displayDeliveries() {
    const container = document.getElementById("deliveryList");

    if (!container) return;

    try {
        const requests = await apiRequest("/api/requests");

        if (!requests || requests.length === 0) {
            container.innerHTML = "<p>No delivery requests available.</p>";
            return;
        }

        container.innerHTML = requests.map(request => {
            let action = "";

            if (request.status === "PENDING") {
                action = `
                    <button data-request-id="${request.requestID}"
                            data-status="ACCEPTED">
                        Accept Delivery
                    </button>`;
            } else if (request.status === "ACCEPTED") {
                action = `
                    <button data-request-id="${request.requestID}"
                            data-status="DELIVERED">
                        Mark Delivered
                    </button>`;
            } else {
                action = "<p>Delivery Completed</p>";
            }

            return `
                <div class="delivery-card">
                    <h3>Request #${request.requestID}</h3>
                    <p>Food ID: ${request.foodID}</p>
                    <p>Quantity: ${request.requestedQuantity}</p>
                    <p>Status: ${request.status}</p>
                    ${action}
                </div>
            `;
        }).join("");

        container.querySelectorAll("[data-request-id]").forEach(button => {
            button.addEventListener("click", () => {
                updateRequestStatus(
                    button.dataset.requestId,
                    button.dataset.status
                );
            });
        });

    } catch (error) {
        container.innerHTML = "<p>Could not load delivery requests.</p>";
        console.error(error);
    }
}

async function updateRequestStatus(requestID, status) {
    try {
        await apiRequest(`/api/requests/${requestID}/status`, {
            method: "POST",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify({ status: status })
        });

        await displayDeliveries();

        if (typeof displayDashboard === "function") {
            await displayDashboard();
        }

        if (typeof updateStatistics === "function") {
            await updateStatistics();
        }

    } catch (error) {
        alert("Could not update delivery status.");
        console.error(error);
    }
}


// =========================================
// 6. ADMIN DASHBOARD
// =========================================

async function displayDashboard() {
    try {
        const { donations, requests } = await getBackendData();
        const volunteers = getData(VOLUNTEERS);

        const completed = requests.filter(
            request => String(request.status).toUpperCase() === "DELIVERED"
        ).length;

        setText("totalDonations", donations.length);
        setText("totalRequests", requests.length);
        setText("totalVolunteers", volunteers.length);
        setText("totalDeliveries", completed);

        const donationContainer = document.getElementById("donationRecords");

        if (donationContainer) {
            donationContainer.innerHTML = donations.map(donation => {
                const expired = donation.expiryDate &&
                    !Number.isNaN(new Date(donation.expiryDate).getTime()) &&
                    new Date(donation.expiryDate) <= new Date();

                return `
                    <div class="record-item">
                        <div>
                            <h3>${safeText(donation.foodName)}</h3>
                            <p>Donor: ${safeText(donation.donorName)}</p>
                            <p>Quantity: ${safeText(donation.quantity)}</p>
                        </div>
                        <span class="status">${expired ? "EXPIRED" : "AVAILABLE"}</span>
                    </div>
                `;
            }).join("") || "<p>No donations available.</p>";
        }

        const requestContainer = document.getElementById("requestRecords");

        if (requestContainer) {
            requestContainer.innerHTML = requests.map(request => {
                const food = donations.find(
                    item => Number(getFoodId(item)) === Number(request.foodID)
                );

                return `
                    <div class="record-item">
                        <div>
                            <h3>${safeText(food ? food.foodName : "Food ID " + request.foodID)}</h3>
                            <p>Request ID: ${safeText(request.requestID)}</p>
                            <p>Recipient ID: ${safeText(request.recipientID)}</p>
                            <p>Quantity: ${safeText(request.requestedQuantity)}</p>
                        </div>
                        <span class="status">${safeText(request.status)}</span>
                    </div>
                `;
            }).join("") || "<p>No requests available.</p>";
        }

        const volunteerContainer = document.getElementById("volunteerRecords");

        if (volunteerContainer) {
            volunteerContainer.innerHTML = volunteers.map(volunteer => `
                <div class="record-item">
                    <div>
                        <h3>${safeText(volunteer.name)}</h3>
                        <p>Phone: ${safeText(volunteer.phone)}</p>
                        <p>Area: ${safeText(volunteer.area)}</p>
                        <p>Availability: ${safeText(volunteer.availability)}</p>
                    </div>
                </div>
            `).join("") || "<p>No volunteers registered.</p>";
        }

    } catch (error) {
        console.error("Dashboard error:", error);
    }
}

// =========================================
// 7. HOME PAGE STATISTICS
// =========================================

async function updateStatistics() {
    try {
        const { donations, requests } = await getBackendData();

        const completed = requests.filter(
            request => String(request.status).toUpperCase() === "DELIVERED"
        ).length;

        // These are the exact IDs in your index.html.
        setText("homeDonations", donations.length);
        setText("homeRequests", requests.length);
        setText("homeDeliveries", completed);

        console.log("Homepage statistics updated:", {
            donations: donations.length,
            requests: requests.length,
            deliveries: completed
        });

    } catch (error) {
        console.error("Homepage statistics error:", error);
    }
}

// =========================================
// 8. SEARCH AND FILTER
// =========================================

function setupSearch() {
    const searchButton = document.getElementById("searchButton");
    const searchInput = document.getElementById("searchFood");
    const category = document.getElementById("filterCategory");

    if (searchButton) {
        searchButton.addEventListener("click", displayFood);
    }

    if (searchInput) {
        searchInput.addEventListener("input", displayFood);
    }

    if (category) {
        category.addEventListener("change", displayFood);
    }
}

// =========================================
// 9. INITIALIZE WEBSITE
// =========================================

document.addEventListener("DOMContentLoaded", function() {
    setupDonation();

    displayFood();
    displayMyRequests();
    setupSearch();

    setupVolunteer();
    displayDeliveries();

    displayDashboard();
    updateStatistics();
});
