#include "model/MotorVehicle.h"
MotorVehicle::MotorVehicle(const std::string& plateNumber, int basePrice, int engineDisplacement)
: Vehicle(plateNumber, basePrice), engineDisplacement(engineDisplacement) {}

MotorVehicle::~MotorVehicle() {}

int MotorVehicle::getEngineDisplacement() const { 
return engineDisplacement; 
}

double MotorVehicle::getActualRentalPrice() const {
    if (engineDisplacement < 1000) return getBasePrice() * 1.0;
    if (engineDisplacement <= 2000) return getBasePrice() * (1.0 + 0.5 * ((engineDisplacement - 1000.0) / 1000.0));
    return getBasePrice() * 1.5;
}
std::string MotorVehicle::getInfo() const {
return Vehicle::getInfo() + ", Silnik: " + std::to_string(engineDisplacement) + "cm^3"; 
}