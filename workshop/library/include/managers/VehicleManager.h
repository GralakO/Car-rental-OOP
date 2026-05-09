#ifndef VEHICLEMANAGER_H
#define VEHICLEMANAGER_H

#include <memory>
#include <string>
#include <vector>
#include "repositories/VehicleRepository.h"
#include "model/Vehicle.h"
#include "model/Bicycle.h"
#include "model/Moped.h"
#include "model/Car.h"
#include "typedefs.h"

class VehicleManager {
private:
    std::shared_ptr<VehicleRepository> vehicleRepository;

public:
    VehicleManager();
    ~VehicleManager();

    VehiclePtr getVehicle(const std::string& plateNumber) const;

    VehiclePtr registerBicycle(const std::string& plateNumber, int basePrice);
    VehiclePtr registerMoped(const std::string& plateNumber, int basePrice, int engineDisplacement);
    VehiclePtr registerCar(const std::string& plateNumber, int basePrice, int engineDisplacement, SegmentType segment);
    
    void unregisterVehicle(VehiclePtr vehicle);
    
    std::vector<VehiclePtr> findVehicles(VehiclePredicate predicate) const;
    std::vector<VehiclePtr> findAllVehicles() const;
};

#endif