#ifndef STORAGECONTAINER_H
#define STORAGECONTAINER_H

#include "repositories/ClientRepository.h"
#include "repositories/VehicleRepository.h"
#include "repositories/RentRepository.h"
#include <vector>

class StorageContainer {
private:
    ClientRepository* clientRepository;
    VehicleRepository* vehicleRepository;
    RentRepository* rentRepository;

    std::vector<AddressPtr> addresses;

public:
    StorageContainer();
    ~StorageContainer();

    ClientRepository* getClientRepository() const;
    VehicleRepository* getVehicleRepository() const;
    RentRepository* getRentRepository() const;
};

#endif
