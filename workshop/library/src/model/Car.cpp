#include "model/Car.h"
Car::Car(const std::string& plateNumber, int basePrice, int engineDisplacement, SegmentType segment) : MotorVehicle(plateNumber, basePrice, engineDisplacement), segment(segment) {}
Car::~Car() {}
SegmentType Car::getSegment() const {
return segment; 
}
double Car::getActualRentalPrice() const { 
return MotorVehicle::getActualRentalPrice() * (static_cast<int>(segment) / 10.0); 
}
std::string Car::getInfo() const { 
return "Samochod -> " + MotorVehicle::getInfo() + ", Segment: " + std::to_string(static_cast<int>(segment)); 
}