#include "model/Moped.h"
Moped::Moped(const std::string& plateNumber, int basePrice, int engineDisplacement) : MotorVehicle(plateNumber, basePrice, engineDisplacement) {}
Moped::~Moped() {}
double Moped::getActualRentalPrice() const {
return MotorVehicle::getActualRentalPrice();
}
std::string Moped::getInfo() const {
return "Motorower -> " + MotorVehicle::getInfo();
}