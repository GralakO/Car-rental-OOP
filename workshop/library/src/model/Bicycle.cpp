#include "model/Bicycle.h"

Bicycle::Bicycle(const std::string& plateNumber, int basePrice) : Vehicle(plateNumber, basePrice) {}

Bicycle::~Bicycle() {}

double Bicycle::getActualRentalPrice() const {
return getBasePrice(); 
}

std::string Bicycle::getInfo() const { 
return "Rower -> " + Vehicle::getInfo();
}