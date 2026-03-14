#include "model/Client.h"
#include <iostream>

Client::Client(std::string firstName, std::string lastName, std::string personalID)
    : firstName(firstName), lastName(lastName), personalID(personalID) {
}

Client::~Client() {
}

std::string Client::getInfo() {
    return "Client: " + firstName + " " + lastName + " " + personalID;
}


std::string Client::getFirstName() { return firstName; }
std::string Client::getLastName() { return lastName; }
std::string Client::getPersonalID() { return personalID; }

void Client::setFirstName(std::string firstName) {
    if (!firstName.empty()) {
        this->firstName = firstName;
    }
}

void Client::setLastName(std::string lastName) {
    if (!lastName.empty()) {
        this->lastName = lastName;
    }
}