#include "model/Rent.h"
#include "model/Client.h"
#include "model/Vehicle.h"
#include <sstream>
#include <algorithm>

Rent::Rent(int id, ClientPtr client, VehiclePtr vehicle, pt::ptime beginTime) 
    : id(id), client(client), vehicle(vehicle), rentCost(0) {
    
    if (beginTime.is_not_a_date_time()) {
        this->beginTime = pt::second_clock::local_time();
    } else {
        this->beginTime = beginTime;
    }
    
    this->endTime = pt::not_a_date_time;

    if (this->vehicle != nullptr) {
        this->vehicle->setRented(true);
    }
    
    if (this->client != nullptr) {
        this->client->addRent(this);
    }
}

Rent::~Rent() {}

int Rent::getId() const { 
    return id; 
}

ClientPtr Rent::getClient() const { 
    return client; 
}

VehiclePtr Rent::getVehicle() const { 
    return vehicle; 
}

pt::ptime Rent::getBeginTime() const { 
    return beginTime; 
}

pt::ptime Rent::getEndTime() const { 
    return endTime; 
}

int Rent::getRentCost() const { 
    return rentCost; 
}

int Rent::getRentDays() const {
    if (endTime.is_not_a_date_time()) {
        return 0;
    }

    pt::time_period period(beginTime, endTime);
    if (period.length().hours() == 0 && period.length().minutes() == 0) {
        return 0;
    }

    return (period.length().hours() / 24) + 1;
}

void Rent::endRent(pt::ptime end) {
    if (!this->endTime.is_not_a_date_time()) {
        return;
    }

    pt::ptime actualEnd = end;
    if (actualEnd.is_not_a_date_time()) {
        actualEnd = pt::second_clock::local_time();
    }

    if (actualEnd < beginTime) {
        this->endTime = beginTime;
    } else {
        this->endTime = actualEnd;
    }

    if (vehicle != nullptr) {
        vehicle->setRented(false);
    }

    if (vehicle != nullptr && client != nullptr) {
        double rawPrice = getRentDays() * vehicle->getActualRentalPrice();
        double discount = client->applyDiscount(rawPrice);
        this->rentCost = static_cast<int>(rawPrice - discount);
        
        if (this->rentCost < 0) {
            this->rentCost = 0;
        }
    }

    if (client != nullptr) {
        client->removeRent(this);
    }
}

std::string Rent::getInfo() const {
    std::stringstream ss;
    ss << "Id wypozyczenia:" << id 
       << "\nPoczatek" << beginTime 
       << "\nKoniec: " << endTime 
       << "\nKoszt: " << rentCost;
    return ss.str();
}