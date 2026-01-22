#include <iostream>
#include <string>
using namespace std;

/*-----------------------------------------------------
    CityNode CLASS → Represents one city in the route
-----------------------------------------------------*/
class CityNode {
public:
    string name;
    CityNode* next;

    // Constructor — initialize city name and pointer
    CityNode(string cname) {
        name = cname;
        next = nullptr;
    }
};

/*-----------------------------------------------------
    CityQueue CLASS → Manages cities using Queue (FIFO)
-----------------------------------------------------*/
class CityQueue {
private:
    CityNode* front;
    CityNode* rear;

public:
    // Constructor initializes empty queue
    CityQueue() {
        front = rear = nullptr;
    }

    // Enqueue new city at the rear (add city to route)
    void enqueueCity(string cname) {
        CityNode* newCity = new CityNode(cname);
        if (rear == nullptr) {         // if queue empty
            front = rear = newCity;
        } else {
            rear->next = newCity;      // link to last node
            rear = newCity;            // move rear pointer
        }
        cout << cname << " added to route.\n";
    }

    // Dequeue (remove) city from front — when bus departs
    void dequeueCity() {
        if (front == nullptr) {
            cout << "No city to depart.\n";
            return;
        }
        cout << "Departed from " << front->name << endl;
        CityNode* temp = front;
        front = front->next;
        delete temp;
        if (front == nullptr) rear = nullptr;
    }

    // Display all cities in queue
    void displayCityRoute() {
        if (front == nullptr) {
            cout << "No cities in the route.\n";
            return;
        }
        cout << "Current Route: ";
        CityNode* temp = front;
        while (temp != nullptr) {
            cout << temp->name;
            if (temp->next != nullptr) cout << " -> ";
            temp = temp->next;
        }
        cout << endl;
    }

    // Get the first city name (used when assigning routes)
    string getFrontCity() {
        return (front ? front->name : "None");
    }
};

/*-----------------------------------------------------
    RouteNode CLASS → Represents one route in the stack
-----------------------------------------------------*/
class RouteNode {
public:
    string startCity, endCity;
    int profitPerPassenger;
    RouteNode* next;

    RouteNode(string start, string end, int profit) {
        startCity = start;
        endCity = end;
        profitPerPassenger = profit;
        next = nullptr;
    }
};

/*-----------------------------------------------------
    RouteStack CLASS → Uses Stack (LIFO) to manage routes
-----------------------------------------------------*/
class RouteStack {
private:
    RouteNode* top;

public:
    RouteStack() {
        top = nullptr;
    }

    // Push a new route (add at top)
    void pushRoute(string start, string end, int profit) {
        RouteNode* newRoute = new RouteNode(start, end, profit);
        newRoute->next = top;
        top = newRoute;
        cout << "Route " << start << " -> " << end << " added to stack.\n";
    }

    // Pop top route (remove after completion or cancellation)
    void popRoute() {
        if (top == nullptr) {
            cout << "No routes to remove.\n";
            return;
        }
        cout << "Route " << top->startCity << " -> " << top->endCity << " completed or cancelled.\n";
        RouteNode* temp = top;
        top = top->next;
        delete temp;
    }

    // Peek — view current top route (highest demand route)
    RouteNode* peekRoute() {
        return top;
    }

    // Display all routes from top to bottom
    void displayRoutes() {
        if (top == nullptr) {
            cout << "No routes available.\n";
            return;
        }
        cout << "\nCurrent Routes (Top to Bottom):\n";
        RouteNode* temp = top;
        while (temp != nullptr) {
            cout << temp->startCity << " -> " << temp->endCity
                 << " | Profit per Passenger: " << temp->profitPerPassenger << endl;
            temp = temp->next;
        }
        cout << endl;
    }
};

/*-----------------------------------------------------
    BusNode CLASS → Represents one bus in the queue
-----------------------------------------------------*/
class BusNode {
public:
    int busNum;
    int capacity;
    string assignedRoute;
    BusNode* next;

    BusNode(int num, int cap) {
        busNum = num;
        capacity = cap;
        assignedRoute = "Unassigned";
        next = nullptr;
    }
};

/*-----------------------------------------------------
    BusQueue CLASS → Uses Queue (FIFO) for bus scheduling
-----------------------------------------------------*/
class BusQueue {
private:
    BusNode* front;
    BusNode* rear;

public:
    BusQueue() {
        front = rear = nullptr;
    }

    // Add a new bus to queue
    void enqueueBus(int num, int cap) {
        BusNode* newBus = new BusNode(num, cap);
        if (rear == nullptr) {
            front = rear = newBus;
        } else {
            rear->next = newBus;
            rear = newBus;
        }
        cout << "Bus #" << num << " added with capacity " << cap << ".\n";
    }

    // Remove first bus (when assigned or departed)
    BusNode* dequeueBus() {
        if (front == nullptr) {
            cout << "No buses available.\n";
            return nullptr;
        }
        BusNode* temp = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        return temp; // returned to assign route
    }

    // Display all buses
    void displayBuses() {
        if (front == nullptr) {
            cout << "No buses in queue.\n";
            return;
        }
        cout << "\nCurrent Bus Queue:\n";
        BusNode* temp = front;
        while (temp != nullptr) {
            cout << "Bus #" << temp->busNum
                 << " | Capacity: " << temp->capacity
                 << " | Route: " << temp->assignedRoute << endl;
            temp = temp->next;
        }
        cout << endl;
    }
};

/*-----------------------------------------------------
    PROFIT OPTIMIZATION + SCHEDULING FUNCTIONS
-----------------------------------------------------*/

// Calculate total profit
int calculateProfit(int passengers, int profitPerPassenger) {
    return passengers * profitPerPassenger;
}

// Assign buses to top route
void scheduleBuses(BusQueue &bq, RouteStack &rs, int passengers) {
    RouteNode* currentRoute = rs.peekRoute();
    if (!currentRoute) {
        cout << "No routes to schedule.\n";
        return;
    }

    int profitPerPassenger = currentRoute->profitPerPassenger;
    int totalProfit = calculateProfit(passengers, profitPerPassenger);
    cout << "\nScheduling buses for route " << currentRoute->startCity
         << " -> " << currentRoute->endCity << endl;
    cout << "Expected Profit: " << totalProfit << endl;

    // Assign one bus for now
    BusNode* availableBus = bq.dequeueBus();
    if (availableBus != nullptr) {
        availableBus->assignedRoute = currentRoute->startCity + " -> " + currentRoute->endCity;
        cout << "Bus #" << availableBus->busNum << " assigned to route "
             << availableBus->assignedRoute << endl;
    }
}

/*-----------------------------------------------------
    MAIN FUNCTION — Simulation with Fixed Data
-----------------------------------------------------*/
int main() {
    cout << "===== INTER-CITY BUS BOOKING & ROUTE SYSTEM =====\n\n";

    // 1. CITY QUEUE SETUP
    CityQueue cq;
    cq.enqueueCity("Islamabad");
    cq.enqueueCity("Lahore");
    cq.enqueueCity("Karachi");
    cq.enqueueCity("Peshawar");
    cq.enqueueCity("Quetta");
    cq.enqueueCity("Multan");
    cq.enqueueCity("Sialkot");
    cq.enqueueCity("Faisalabad");
    cq.enqueueCity("Rawalpindi");
    cq.enqueueCity("Hyderabad");
    cq.displayCityRoute();

    // 2. ROUTE STACK SETUP
    RouteStack rs;
    rs.pushRoute("Islamabad", "Lahore", 800);
    rs.pushRoute("Karachi", "Hyderabad", 700);
    rs.pushRoute("Quetta", "Multan", 600);
    rs.pushRoute("Faisalabad", "Sialkot", 900);
    rs.pushRoute("Peshawar", "Rawalpindi", 1000);
    rs.displayRoutes();

    // 3. BUS QUEUE SETUP
    BusQueue bq;
    for (int i = 1; i <= 10; i++) {
        bq.enqueueBus(100 + i, 40 + (i * 5));
    }
    bq.displayBuses();

    // 4. PROFIT SCHEDULING
    scheduleBuses(bq, rs, 50); // example: 50 passengers on top route

    // 5. ROUTE CANCELLATION
    cout << "\nCancelling top route due to weather...\n";
    rs.popRoute();
    rs.displayRoutes();

    // 6. SHIFT TO ALTERNATE ROUTE
    cout << "Assigning alternate route...\n";
    scheduleBuses(bq, rs, 60); // assign remaining bus to next route

    cout << "\n===== SIMULATION COMPLETE =====\n";
    return 0;
}
