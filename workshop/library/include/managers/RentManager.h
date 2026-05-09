#ifndef RENTMANAGER_H
#define RENTMANAGER_H

#include <memory>
#include <vector>
#include <boost/date_time.hpp>
#include "repositories/RentRepository.h"
#include "model/Rent.h"
#include "model/Client.h"
#include "model/Vehicle.h"
#include "typedefs.h"

namespace pt = boost::posix_time;

class RentManager {
private:
    std::shared_ptr<RentRepository> currentRents;
    std::shared_ptr<RentRepository> archiveRents;
    int nextRentId;

public:
    RentManager();
    ~RentManager();

    std::vector<RentPtr> getClientRents(ClientPtr client) const;
    RentPtr getVehicleRent(VehiclePtr vehicle) const;
    std::vector<RentPtr> findRents(RentPredicate predicate) const;
    std::vector<RentPtr> findAllRents() const;

    double checkClientRentBalance(ClientPtr client) const;

    RentPtr rentVehicle(ClientPtr client, VehiclePtr vehicle, pt::ptime beginTime = pt::not_a_date_time);
    void returnVehicle(VehiclePtr vehicle, pt::ptime endTime = pt::not_a_date_time);

    void changeClientType(ClientPtr client) const;
};

#endif