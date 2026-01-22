#include <iostream>
#include <string>
#include <vector>
using namespace std;

// City queue (linked list)
class CityNode {
public:
    string name;
    CityNode* next;
    CityNode() : name(""), next(nullptr) {}
    CityNode(const string &city) : name(city), next(nullptr) {}
};

class CityQueue {
private:
    CityNode* front;
    CityNode* rear;
public:
    CityQueue() : front(nullptr), rear(nullptr) {}  

    void enqueueCity(const string &cname) {
        CityNode* newCity = new CityNode(cname);
        if (!front) {
            front = rear = newCity;
        } else {
            rear->next = newCity;
            rear = newCity;
        }
        cout << "City \"" << cname << "\" enqueued to cityy queue.\n";
    }

    void dequeueCity() {
        if (!front) {
            cout << "City queue empty.\n";
            return;
        }
        cout << "Departed from " << front->name << "\n";
        CityNode* temp = front;
        front = front->next;
        // freeee node
        delete temp;
        if (!front) rear = nullptr;
    }

    bool isEmpty() const { return front == nullptr; }

    void displayCityRoute() const {
        if (!front) {
            cout << "No cities in the city queue.\n";
            return;
        }
        cout << "City Queue (front -> rear): ";
        CityNode* t = front;
        while (t) {
            cout << t->name;
            if (t->next) cout << " -> ";
            t = t->next;
        }
        cout << "\n";
    }

    int size() const {
        int cnt = 0;
        CityNode* t = front;
        while (t) { cnt++; t = t->next; }
        return cnt;
    }
};

// Bus queue (linked list)
class BusNode {
public:
    int BusNum;
    int capacity;
    // assigned route info if bus was assigned (for display while in queue)
    string assignedStart;
    string assignedEnd;
    BusNode* next;
    BusNode() : BusNum(0), capacity(0), assignedStart(""), assignedEnd(""), next(nullptr) {}
    BusNode(int num, int cap) : BusNum(num), capacity(cap), assignedStart(""), assignedEnd(""), next(nullptr) {}
};

class BusQueue {
private:
    BusNode* front;
    BusNode* rear;
public:
    BusQueue() : front(nullptr), rear(nullptr) {}

    void enqueueBus(int num, int cap) {
        BusNode* newBus = new BusNode(num, cap);
        if (!front) {
            front = rear = newBus;
        } else {
            rear->next = newBus;
            rear = newBus;
        }
        cout << "Bus#" << num << " (Capp:" << cap << ") enqueued\n";
    }

    // Dequeue bus node and return pointer to it (caller must delete or reuse)
    BusNode* dequeueBusNode() {
        if (!front) return nullptr;
        BusNode* node = front;
        front = front->next;
        node->next = nullptr;
        if (!front) rear = nullptr;
        return node;
    }

    bool isEmpty() const { return front == nullptr; }

    void displayBusQueue() const {
        if (!front) {
            cout << "No buses waiting in queue\n";
            return;
        }
        cout << "Bus Queue (front -> rear):\n";
        BusNode* t = front;
        while (t) {
            cout << " Bus#" << t->BusNum << " | Cap:" << t->capacity;
            if (!t->assignedStart.empty()) {
                cout << " | Assigned: " << t->assignedStart << "->" << t->assignedEnd;
            } else {
                cout << " | Waiting";
            }
            cout << "\n";
            t = t->next;
        }
    }

    // Helper: reenqueue a bus by its number and capacity (used when freeing buses on cancellation)
    void reenqueueBusByData(int num, int cap) {
        enqueueBus(num, cap);
    }
};


// Route stack (linked list stack)
struct RouteInfo {
    string startCity;
    string endCity;
    int profitPerPassenger;
    int demandPassengers; // remaining demand
    long long expectedProfit; // accumulated profit so far
    vector<pair<int,int>> assignedBuses; // list of (busNum, capacity)
    RouteInfo() : startCity(""), endCity(""), profitPerPassenger(0), demandPassengers(0), expectedProfit(0) {}
};

class RouteNode {
public:
    RouteInfo route;
    RouteNode* next;
    RouteNode(const RouteInfo &r) : route(r), next(nullptr) {}
};

class RouteStack {
private:
    RouteNode* topNode;
public:
    RouteStack() : topNode(nullptr) {}

    void pushRoute(const RouteInfo &r) {
        RouteNode* node = new RouteNode(r);
        node->next = topNode;
        topNode = node;
        cout << "Route pushed: " << r.startCity << " -> " << r.endCity
             << " | Profit/pax: " << r.profitPerPassenger
             << " | Demand: " << r.demandPassengers << "\n";
    }

    // pop top route;returns true and fills out if popped,false if empty
    bool popRoute(RouteInfo &out) {
        if (!topNode) return false;
        RouteNode* temp = topNode;
        out = topNode->route;
        topNode = topNode->next;
        delete temp;
        return true;
    }

    // peek top route without removing; return true if existsss
    bool peekRoute(RouteInfo &out) const {
        if (!topNode) return false;
        out = topNode->route;
        return true;
    }

    bool isEmpty() const { return topNode == nullptr; }

    // update top route (used after assignment)
    bool updateTopRoute(const RouteInfo &updated) {
        if (!topNode) return false;
        topNode->route = updated;
        return true;
    }

    // remove route by start & end (anywhere in stack),if found, return true and fill removedRoute
    bool removeRouteByEndpoints(const string &start, const string &end, RouteInfo &removedRoute) {
        if (!topNode) return false;
        vector<RouteInfo> buffer;
        RouteInfo tmp;
        bool found = false;
        // pop until find
        while (popRoute(tmp)) {
            if (!found && tmp.startCity == start && tmp.endCity == end) {
                removedRoute = tmp;
                found = true;
                break;
            } else {
                buffer.push_back(tmp);
            }
        }
        // push back others
        for (int i = (int)buffer.size() - 1; i >= 0; --i) {
            pushRoute(buffer[i]);
        }
        return found;
    }

    // display stack top->bottom
    void displayStack() const {
        if (!topNode) {
            cout << "Route stack empty.\n";
            return;
        }
        cout << "Route Stack (top -> bottom):\n";
        RouteNode* t = topNode;
        int idx = 0;
        while (t) {
            const RouteInfo &r = t->route;
            cout << "[" << idx << "] " << r.startCity << " -> " << r.endCity
                 << " | Profit: " << r.profitPerPassenger
                 << " | DemandLeft: " << r.demandPassengers
                 << " | ExpectedProfit: " << r.expectedProfit
                 << " | AssignedBuses: ";
            if (r.assignedBuses.empty()) cout << "None";
            else {
                for (size_t i=0; i<r.assignedBuses.size(); ++i) {
                    cout << r.assignedBuses[i].first << "(cap:" << r.assignedBuses[i].second << ")";
                    if (i+1 < r.assignedBuses.size()) cout << ", ";
                }
            }
            cout << "\n";
            t = t->next;
            idx++;
        }
    }

    // get contents top->bottom (for display or other use)
    vector<RouteInfo> getContents() const {
        vector<RouteInfo> out;
        RouteNode* t = topNode;
        while (t) {
            out.push_back(t->route);
            t = t->next;
        }
        return out;
    }
};

// Scheduling & Cancellation

// schedule up to x buses from bus queue to the top route
// returns how many buses assigned and profit gained
struct ScheduleResult {
    int busesAssigned;
    long long profitGained;
    int passengersServed;
};

ScheduleResult scheduleBusesToTopRoute(RouteStack &rs, BusQueue &bq, int x) {
    ScheduleResult res{0,0,0};
    if (x <= 0) {
        cout << "Requested number of buses to schedule must be > 0.\n";
        return res;
    }
    RouteInfo top;
    if (!rs.peekRoute(top)) {
        cout << "No route available to schedule (route stack empty).\n";
        return res;
    }
    if (top.demandPassengers <= 0) {
        cout << "Top route " << top.startCity << "->" << top.endCity << " has zero demand.\n";
        return res;
    }

    int demandLeft = top.demandPassengers;
    for (int i = 0; i < x && !bq.isEmpty() && demandLeft > 0; ++i) {
        BusNode* bus = bq.dequeueBusNode();
        if (!bus) break;

        int boarded = (bus->capacity < demandLeft) ? bus->capacity : demandLeft;
        long long profit = (long long)boarded * top.profitPerPassenger;

        // record assignment in route
        top.assignedBuses.push_back({bus->BusNum, bus->capacity});
        top.expectedProfit += profit;
        demandLeft -= boarded;

        cout << "Assigned Bus#" << bus->BusNum << " (Cap:" << bus->capacity << ") to route "
             << top.startCity << "->" << top.endCity << " | boarded: " << boarded
             << " | profit: " << profit << "\n";

        // free bus object (we consider it dispatched)
        delete bus;

        res.busesAssigned += 1;
        res.passengersServed += boarded;
        res.profitGained += profit;
    }

    // update top route demand and push change
    top.demandPassengers = demandLeft;
    rs.updateTopRoute(top);

    if (res.busesAssigned == 0) {
        cout << "No buses were assigned (either none available or demand 0 / x=0).\n";
    } else {
        cout << "Scheduling summary: assigned buses = " << res.busesAssigned
             << ", passengers served = " << res.passengersServed
             << ", profit gained = " << res.profitGained << "\n";
    }
    return res;
}

// Cancel route (start->end)
//Freed buses from removed route are attempted to be shifted to current top route.
// If top route has demand, shift and update. Otherwise reenqueue freed buses back to bus queue.
void cancelRouteAndShift(RouteStack &rs, BusQueue &bq, const string &start, const string &end) {
    RouteInfo removed;
    bool found = rs.removeRouteByEndpoints(start, end, removed);
    if (!found) {
        cout << "Route " << start << " -> " << end << " not found — cannot cancel.\n";
        return;
    }
    cout << "Route cancelled: " << start << " -> " << end << ". Freed " << removed.assignedBuses.size() << " bus(es).\n";

    // For each freed bus, try assigning to current top route; otherwise reenqueue
    for (size_t i = 0; i < removed.assignedBuses.size(); ++i) {
        int bnum = removed.assignedBuses[i].first;
        int bcap = removed.assignedBuses[i].second;

        RouteInfo top;
        if (!rs.peekRoute(top)) {
            // no alternate route : re-enqueue
            cout << " No alternate route available. Re-enqueue Bus#" << bnum << ".\n";
            bq.reenqueueBusByData(bnum, bcap);
        } else {
            if (top.demandPassengers <= 0) {
                cout << " Alternate top route has no demand. Re-enqueue Bus#" << bnum << ".\n";
                bq.reenqueueBusByData(bnum, bcap);
            } else {
                int boarded = (bcap < top.demandPassengers) ? bcap : top.demandPassengers;
                long long profit = (long long)boarded * top.profitPerPassenger;
                top.assignedBuses.push_back({bnum, bcap});
                top.expectedProfit += profit;
                top.demandPassengers -= boarded;
                rs.updateTopRoute(top);

                cout << " Shifted Bus#" << bnum << " (cap:" << bcap << ") to route "
                     << top.startCity << "->" << top.endCity << " | boarded: " << boarded
                     << " | profit: " << profit << "\n";
            }
        }
    }
}

// Display helper for scheduled routes
void displayScheduledRoutes(const RouteStack &rs) {
    rs.displayStack();
}

// Main 
int main() {
    cout << "=== Inter-City Bus Booking, Scheduling & Route Optimization (Fixed simulation) ===\n\n";

    // 1) City queue: add at least 10 cities
    CityQueue cityQ;
    cityQ.enqueueCity("Islamabad");
    cityQ.enqueueCity("Rawalpindi");
    cityQ.enqueueCity("Lahore");
    cityQ.enqueueCity("Multan");
    cityQ.enqueueCity("Faisalabad");
    cityQ.enqueueCity("Sialkot");
    cityQ.enqueueCity("Gujranwala");
    cityQ.enqueueCity("Peshawar");
    cityQ.enqueueCity("Quetta");
    cityQ.enqueueCity("Karachi");
   

    cout << "\nCity queue after setup:\n";
    cityQ.displayCityRoute();
    cout << "\n";

    // 2) Route stack: add at least 10 routes (top-most is last pushed)
    RouteStack routeStack;
    RouteInfo r;

    r = RouteInfo(); r.startCity = "Islamabad"; r.endCity = "Lahore"; r.profitPerPassenger = 80; r.demandPassengers = 180; routeStack.pushRoute(r);
    r = RouteInfo(); r.startCity = "Lahore"; r.endCity = "Multan"; r.profitPerPassenger = 60; r.demandPassengers = 120; routeStack.pushRoute(r);
    r = RouteInfo(); r.startCity = "Multan"; r.endCity = "Karachi"; r.profitPerPassenger = 100; r.demandPassengers = 240; routeStack.pushRoute(r);
    r = RouteInfo(); r.startCity = "Faisalabad"; r.endCity = "Sialkot"; r.profitPerPassenger = 40; r.demandPassengers = 70; routeStack.pushRoute(r);
    r = RouteInfo(); r.startCity = "Sialkot"; r.endCity = "Gujranwala"; r.profitPerPassenger = 35; r.demandPassengers = 60; routeStack.pushRoute(r);
    r = RouteInfo(); r.startCity = "Gujranwala"; r.endCity = "Peshawar"; r.profitPerPassenger = 90; r.demandPassengers = 150; routeStack.pushRoute(r);
    r = RouteInfo(); r.startCity = "Peshawar"; r.endCity = "Quetta"; r.profitPerPassenger = 110; r.demandPassengers = 200; routeStack.pushRoute(r);
    r = RouteInfo(); r.startCity = "Quetta"; r.endCity = "Sukkur"; r.profitPerPassenger = 55; r.demandPassengers = 80; routeStack.pushRoute(r);
    r = RouteInfo(); r.startCity = "Sukkur"; r.endCity = "Karachi"; r.profitPerPassenger = 45; r.demandPassengers = 90; routeStack.pushRoute(r);
    r = RouteInfo(); r.startCity = "Rawalpindi"; r.endCity = "Islamabad"; r.profitPerPassenger = 25; r.demandPassengers = 50; routeStack.pushRoute(r);

    cout << "\nInitial route stack:\n";
    displayScheduledRoutes(routeStack);
    cout << "\n";

    // 3) Bus queue: add at least 10 buses
    BusQueue busQ;
    busQ.enqueueBus(301, 50);
    busQ.enqueueBus(302, 40);
    busQ.enqueueBus(303, 45);
    busQ.enqueueBus(304, 60);
    busQ.enqueueBus(305, 30);
    busQ.enqueueBus(306, 35);
    busQ.enqueueBus(307, 55);
    busQ.enqueueBus(308, 50);
    busQ.enqueueBus(309, 48);
    busQ.enqueueBus(310, 40);

    cout << "\nBus queue after setup:\n";
    busQ.displayBusQueue();
    cout << "\n";

    // 4) Schedule buses and show expected profit
    cout << "Step 1 scheduling: Assign up to 3 buses to the top route.\n";
    scheduleBusesToTopRoute(routeStack, busQ, 3);
    cout << "\nRoute stack after step 1 scheduling:\n";
    displayScheduledRoutes(routeStack);
    cout << "\nBuses remaining in queue:\n";
    busQ.displayBusQueue();
    cout << "\n";

    cout << "Step 2 scheduling: Assign up to 4 buses to the current top route.\n";
    scheduleBusesToTopRoute(routeStack, busQ, 4);
    cout << "\nRoute stack after step 2 scheduling:\n";
    displayScheduledRoutes(routeStack);
    cout << "\nBuses remaining in queue:\n";
    busQ.displayBusQueue();
    cout << "\n";

    // 5) Cancel a route and shift its buses
    // We'll cancel the route "Multan -> Karachi" (one of the routes we added)
    cout << "Cancelling route 'Multan -> Karachi' and shifting its buses (if any) to alternate route...\n";
    cancelRouteAndShift(routeStack, busQ, "Multan", "Karachi");
    cout << "\nRoute stack after cancellation & shifting:\n";
    displayScheduledRoutes(routeStack);
    cout << "\nBuses remaining in queue after cancellation & shifting:\n";
    busQ.displayBusQueue();
    cout << "\n";

    // 6) Simulate city departures (dequeue some cities)
    cout << "Simulating city departures (dequeue 2 cities):\n";
    cityQ.dequeueCity();
    cityQ.dequeueCity();
    cout << "\nCity queue now:\n";
    cityQ.displayCityRoute();
    cout << "\n";

    // Final 
    cout << "=== Final system state summary ===\n";
    cout << "Cities:\n"; cityQ.displayCityRoute(); cout << "\n";
    cout << "Routes (top -> bottom):\n"; displayScheduledRoutes(routeStack); cout << "\n";
    cout << "Buses waiting in queue:\n"; busQ.displayBusQueue(); cout << "\n";
    cout << "Simulation complete.\n";

    system("pause");
    return 0;
}





