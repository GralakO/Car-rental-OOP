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
    for (auto vehicle : vehicles) {
        delete vehicle;
    }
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
        auto it = std::find(vehicles.begin(), vehicles.end(), vehicle);
        if (it != vehicles.end()) {
            delete *it;
        }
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
