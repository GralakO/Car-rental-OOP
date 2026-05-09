#include "managers/VehicleManager.h"

VehicleManager::VehicleManager() {
    vehicleRepository = std::make_shared<VehicleRepository>();
}

VehicleManager::~VehicleManager() {}

VehiclePtr VehicleManager::getVehicle(const std::string& plateNumber) const {
    return vehicleRepository->findByPlateNumber(plateNumber);
}

VehiclePtr VehicleManager::registerBicycle(const std::string& plateNumber, int basePrice) {
    VehiclePtr existing = getVehicle(plateNumber);
    if (existing) return existing;

    VehiclePtr newVehicle = std::make_shared<Bicycle>(plateNumber, basePrice);
    vehicleRepository->add(newVehicle);
    return newVehicle;
}

VehiclePtr VehicleManager::registerMoped(const std::string& plateNumber, int basePrice, int engineDisplacement) {
    VehiclePtr existing = getVehicle(plateNumber);
    if (existing) return existing;

    VehiclePtr newVehicle = std::make_shared<Moped>(plateNumber, basePrice, engineDisplacement);
    vehicleRepository->add(newVehicle);
    return newVehicle;
}

VehiclePtr VehicleManager::registerCar(const std::string& plateNumber, int basePrice, int engineDisplacement, SegmentType segment) {
    VehiclePtr existing = getVehicle(plateNumber);
    if (existing) return existing;

    VehiclePtr newVehicle = std::make_shared<Car>(plateNumber, basePrice, engineDisplacement, segment);
    vehicleRepository->add(newVehicle);
    return newVehicle;
}

void VehicleManager::unregisterVehicle(VehiclePtr vehicle) {
    if (vehicle != nullptr) {
        if (getVehicle(vehicle->getPlateNumber()) != nullptr) {
            vehicle->setArchive(true);
        }
    }
}

std::vector<VehiclePtr> VehicleManager::findVehicles(VehiclePredicate predicate) const {
    return vehicleRepository->findBy([predicate](VehiclePtr v) {
        return predicate(v) && !v->isArchive();
    });
}

std::vector<VehiclePtr> VehicleManager::findAllVehicles() const {
    return findVehicles([](VehiclePtr) {
        return true; 
    });
}