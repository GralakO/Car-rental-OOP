#include "model/Vehicle.h"
#include <iostream>

Vehicle::Vehicle(const std::string& plateNumber, int basePrice)
    : archive(false){
    if (plateNumber.empty()) {
        this->plateNumber = "123456";
    } else {
        this->plateNumber = plateNumber;
    }

    if (basePrice < 0) {
        this->basePrice = 0;
    } else {
        this->basePrice = basePrice;
    }
}

Vehicle::~Vehicle() {}

std::string Vehicle::getInfo() const {
    return "Pojazd: " + plateNumber + ", Cena bazowa: " + std::to_string(basePrice);
}

const std::string& Vehicle::getPlateNumber() const { return plateNumber; }
void Vehicle::setPlateNumber(const std::string& plateNumber) { if (!plateNumber.empty()) this->plateNumber = plateNumber; }
int Vehicle::getBasePrice() const { return basePrice; }
void Vehicle::setBasePrice(int basePrice) { if (basePrice >= 0) this->basePrice = basePrice; }

bool Vehicle::isArchive() const {
    return archive;
}

void Vehicle::setArchive(bool archive) {
    this->archive = archive;
}