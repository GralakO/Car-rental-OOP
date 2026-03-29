#include "model/Client.h"
#include <iostream>

#include "../../include/model/Address.h"

Client::Client(const std::string& firstName, const std::string& lastName, const std::string& personalID, Address* address)
    : firstName(firstName), lastName(lastName), personalID(personalID), address(address) {
}

Client::~Client() {
}

std::string Client::getInfo() const {
    std::string info = "Client: " + firstName + " " + lastName + " " + personalID;
    if (address != nullptr) {
        info += " Address: " + address->getInfo();
    }
    return info;
}

Address* Client::getAddress() const{
    return address;
}
void Client::setAddress(Address* address) {
    if (address != nullptr) {
        this->address = address;
    }
}

const std::string& Client::getFirstName() const { return firstName; }
const std::string& Client::getLastName() const { return lastName; }
const std::string& Client::getPersonalID() const { return personalID; }

void Client::setFirstName(const std::string& firstName) {
    if (!firstName.empty()) {
        this->firstName = firstName;
    }
}

void Client::setLastName(const std::string& lastName) {
    if (!lastName.empty()) {
        this->lastName = lastName;
    }
}