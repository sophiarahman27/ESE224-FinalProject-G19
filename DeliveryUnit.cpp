// DeliveryUnit.cpp
// ESE 224 Fall 2026 Final Project (Part II) starter code
// Team members: Sophia Rahman and Nafisa Patwary
//
// Much of this is your Part I Drone code, moved into the base class (Section 3.2).

#include "DeliveryUnit.h"
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

DeliveryUnit::DeliveryUnit()
{
    //sets every member to its default value
    name = ""; 
    ID = -1;
    model = ""; 
    battery = 100.0;
    maxPayload = 0.0;
    position[0] = 0;
    position[1] = 0;
    status = "IDLE";
    deliveriesCompleted = 0;
}

DeliveryUnit::~DeliveryUnit() {}

// ---------- Accessors ----------
string DeliveryUnit::getName() const { return name; }
int DeliveryUnit::getID() const { return ID; }
string DeliveryUnit::getModel() const { return model; }
double DeliveryUnit::getBattery() const { return battery; }
double DeliveryUnit::getMaxPayload() const { return maxPayload; }
string DeliveryUnit::getStatus() const { return status; }
int DeliveryUnit::getDeliveriesCompleted() const { return deliveriesCompleted; }

int DeliveryUnit::getPosition(int index) const
{
    //returns the x (index 0) or y (index 1) coordinate and -1 for any other index
    if(index == 0){      
        return position[0];
    }else if(index == 1){
        return position[1];
    }else{
        cout << "Error: position index must be a 0 or a 1" << endl;
        return -1;
    }
}

// ---------- Mutators (validate as in Part I; setMaxPayload: 0 < p <= MAX_PAYLOAD_LIMIT) ----------
void DeliveryUnit::setName(const string& n) { 
    name = n; 
}

bool DeliveryUnit::setID(int id) { 
    //valid when the ID is greater than 0
    if(id > 0){      
        ID = id;
        return true;
    }
    cout << "Error: ID must be greater than 0" << endl;
    return false;
}

bool DeliveryUnit::setBattery(double b) { 
    //valid when the battery is between 0 and 100 (inclusive)
    if(b >= 0 && b <= 100){ 
        battery = b;
        return true;
    }
    cout << "Error: battery value must be between 0 and 100" << endl;
    return false; 
}

bool DeliveryUnit::setMaxPayload(double p) {
    //valid when 0 < p <= MAX_PAYLOAD_LIMIT
    if(p > 0 && p <= MAX_PAYLOAD_LIMIT){ 
        maxPayload = p;
        return true;
    }
    cout << "Error: max payload value must be between 0 and " << MAX_PAYLOAD_LIMIT << endl;
    return false; 
}

bool DeliveryUnit::setPosition(int index, int value) {
    //valid when the index is 0 or 1 and the coordinate is not negative
    if((index == 0 || index == 1) && value >= 0){ 
        position[index] = value;
        return true;
    }
    cout << "Error: position index must be 0 or 1 and value must be greater than or equal to 0" << endl;
    return false; 
}

bool DeliveryUnit::setStatus(const string& s) {
    //valid statuses are IDLE, CHARGING, and MAINTENANCE
    if(s == "IDLE" || s == "CHARGING" || s == "MAINTENANCE"){
        status = s;
        return true;
    }
    cout << "Error: status must be IDLE or CHARGING or MAINTENANCE" << endl;
    return false; 
}

// ---------- Shared behaviour ----------
double DeliveryUnit::distanceTo(int x, int y) const
{
    //straight-line distance from the unit's current position to (x, y)
    double dx = x - position[0];      
    double dy = y - position[1];
    return sqrt((dx * dx) + (dy * dy));
}

bool DeliveryUnit::canDeliver(int x, int y, double weight) const
{
    //call the virtual batteryNeeded so each unit type uses its own formula
    if(status == "IDLE" && weight <= maxPayload && battery - batteryNeeded(x, y, weight) >= SAFETY_RESERVE){
        return true;
    }                
    return false;
}

void DeliveryUnit::completeDelivery(int x, int y, double weight)
{
    //computes the battery and counts the delivery, if a unit drops below LOW_BATTERY, it goes to charging
    battery = battery - batteryNeeded(x, y, weight); 
    position[0] = x;
    position[1] = y;
    deliveriesCompleted++;
    if(battery < LOW_BATTERY){
        status = "CHARGING";
    }
}

void DeliveryUnit::undoDelivery(double oldBattery, int oldX, int oldY, const string& oldStatus)
{
    //restores the old battery, position, and status
    battery = oldBattery;
    position[0] = oldX;
    position[1] = oldY;
    status = oldStatus;
    //deliveriesCompleted goes down by 1 (never below 0)
    if(deliveriesCompleted > 0){
        deliveriesCompleted--;
    }
}

void DeliveryUnit::display() const
{
    cout << "[" << type() << "]" << endl;
    cout << "Name: " << name << endl; 
    cout << "ID: " << ID << endl;
    cout << "Model: " << model << endl;
    cout << "Battery: " << fixed << setprecision(1) << battery << "%" << endl;
    cout << "Max Payload: " << maxPayload << " kg" << endl;
    cout << "Position: (" << position[0] << ", " << position[1] << ")" << endl;
    cout << "Status: " << status << endl;;
    cout << "Deliveries Completed: " << deliveriesCompleted << endl;
}
