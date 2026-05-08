#ifndef VEHICLEREPOSITORY_H
#define VEHICLEREPOSITORY_H

#include <vector>
#include <string>
#include "typedefs.h"

class VehicleRepository {
private:
    std::vector<VehiclePtr> vehicles;

public:
    ~VehicleRepository();

    VehiclePtr get(int index) const;
    void add(VehiclePtr vehicle);
    void remove(VehiclePtr vehicle);
    std::string report() const;
    int size() const;

    std::vector<VehiclePtr> findBy(VehiclePredicate predicate) const;
    std::vector<VehiclePtr> findAll() const;
};

#endif
