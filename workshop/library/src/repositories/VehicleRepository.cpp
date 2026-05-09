#include "repositories/VehicleRepository.h"
#include "model/Vehicle.h"
#include <algorithm>
#include <sstream>


namespace {
    bool trueVehiclePredicate(VehiclePtr) {
        return true;
    }
}

VehicleRepository::~VehicleRepository() {
    vehicles.clear();
}

VehiclePtr VehicleRepository::get(int index) const {
    if (index < 0 || index >= static_cast<int>(vehicles.size())) {
        return nullptr;
    }
    return vehicles[index];
}

void VehicleRepository::add(VehiclePtr vehicle) {
    if (vehicle != nullptr) {
        vehicles.push_back(vehicle);
    }
}

void VehicleRepository::remove(VehiclePtr vehicle) {
    if (vehicle != nullptr) {
        vehicles.erase(std::remove(vehicles.begin(), vehicles.end(), vehicle), vehicles.end());
    }
}

std::string VehicleRepository::report() const {
    std::stringstream ss;
    for (auto vehicle : vehicles) {
        ss << vehicle->getInfo() << "\n";
    }
    return ss.str();
}

int VehicleRepository::size() const {
    return vehicles.size();
}

std::vector<VehiclePtr> VehicleRepository::findBy(VehiclePredicate predicate) const {
    std::vector<VehiclePtr> found;
    for (auto vehicle : vehicles) {
        if (vehicle != nullptr && predicate(vehicle)) {
            found.push_back(vehicle);
        }
    }
    return found;
}

std::vector<VehiclePtr> VehicleRepository::findAll() const {
    return findBy(trueVehiclePredicate);
}
    VehiclePtr VehicleRepository::findByPlateNumber(const std::string& plateNumber) const {
        std::vector<VehiclePtr> results = findBy([plateNumber](VehiclePtr v) {
            return v->getPlateNumber() == plateNumber;
        });

        if (!results.empty()) {
            return results[0];
        }
        return nullptr;
    }

