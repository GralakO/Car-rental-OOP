#include "model/Rent.h"
#include "model/Client.h"   
#include "model/Vehicle.h" 

Rent::Rent(int id, Client* client, Vehicle* vehicle) 
    : id(id), client(client), vehicle(vehicle) {
    
    if (this->client != nullptr && this->vehicle != nullptr) {
        this->client->addRent(this);
        this->vehicle->setRented(true);
    }
}

Rent::~Rent() {
}

std::string Rent::getInfo() const {
    std::string info = "Rent ID: " + std::to_string(id);
    
    if (client != nullptr) {
        info += " | Klient: " + client->getFirstName() + " " + client->getLastName();
    }
    
    if (vehicle != nullptr) {
        info += " | Pojazd: " + vehicle->getPlateNumber();
    }
    
    return info;
}

int Rent::getId() const { 
return id;
}
Client* Rent::getClient() const {
return client;
}
Vehicle* Rent::getVehicle() const {
return vehicle; 
}