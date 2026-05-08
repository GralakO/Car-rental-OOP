#include "../../include/model/Vehicle.h"

Vehicle::Vehicle(const std::string& plateNumber, int basePrice) : rented(false) {
    this->plateNumber = plateNumber.empty() ? "123456" : plateNumber;
    this->basePrice = (basePrice < 0) ? 0 : basePrice;
}

Vehicle::~Vehicle() {}

std::string Vehicle::getInfo() const {
    return "Rejestracja Pojazdu: " + plateNumber + " ,Cena: " + std::to_string(basePrice) + 
           (rented ? " ,Status: [ZAREZERWOWANY]" : " ,Status: [DOSTÄ˜PNY]");
}

const std::string& Vehicle::getPlateNumber() const {
    return plateNumber;
}

void Vehicle::setPlateNumber(const std::string& plateNumber) {
    if (!plateNumber.empty()) this->plateNumber = plateNumber;
}

int Vehicle::getBasePrice() const {
    return basePrice;
}

void Vehicle::setBasePrice(int basePrice) {
    if (basePrice >= 0) this->basePrice = basePrice;
}

bool Vehicle::isRented() const {
    return rented;
}

void Vehicle::setRented(bool rented) {
    this->rented = rented;
}