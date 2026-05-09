#include "model/Client.h"
#include "model/Rent.h"
#include "model/ClientType.h"
#include "model/Address.h"
#include <iostream>

Client::Client(const std::string& firstName, const std::string& lastName, const std::string& personalID, AddressPtr address, ClientTypePtr clientType)
    : firstName(firstName), lastName(lastName), personalID(personalID), address(address), clientType(clientType), archive(false) {
}

Client::~Client() {}

std::string Client::getInfo() const {
    std::string info = "Client: " + firstName + " " + lastName + " " + personalID;
    if (clientType != nullptr) {
        info += " [" + clientType->getInfo() + "]";
    }
    if (address != nullptr) {
        info += " Address: " + address->getInfo();
    }
    return info;
}

AddressPtr Client::getAddress() const { return address; }
void Client::setAddress(AddressPtr address) { if (address != nullptr) this->address = address; }
const std::string& Client::getFirstName() const { return firstName; }
const std::string& Client::getLastName() const { return lastName; }
const std::string& Client::getPersonalID() const { return personalID; }

void Client::setFirstName(const std::string& firstName) { if (!firstName.empty()) this->firstName = firstName; }
void Client::setLastName(const std::string& lastName) { if (!lastName.empty()) this->lastName = lastName; }

void Client::setClientType(ClientTypePtr type) {
    if (this->clientType != type) {
        this->clientType = type;
    }
}

int Client::getMaxVehicles() const { return clientType ? clientType->getMaxVehicles() : 1; }
double Client::applyDiscount(double price) const { return clientType ? clientType->applyDiscount(price) : 0.0; }

bool Client::isArchive() const {
    return archive;
}

void Client::setArchive(bool archive) {
    this->archive = archive;
}