#ifndef LOGICCONTAINER_H
#define LOGICCONTAINER_H

#include "managers/ClientManager.h"
#include "managers/VehicleManager.h"
#include "managers/RentManager.h"

class LogicContainer {
private:
    ClientManager clientManager;
    VehicleManager vehicleManager;
    RentManager rentManager;

public:
    LogicContainer();
    ~LogicContainer();

    ClientManager& getClientManager();
    VehicleManager& getVehicleManager();
    RentManager& getRentManager();
};

#endif