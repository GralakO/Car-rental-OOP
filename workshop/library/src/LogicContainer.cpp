#include "LogicContainer.h"
#include "model/Address.h"
#include <boost/date_time.hpp>

LogicContainer::LogicContainer() {
    AddressPtr addr1 = std::make_shared<Address>("Lodz", "Piotrkowska", "1");
    AddressPtr addr2 = std::make_shared<Address>("Warszawa", "Marszalkowska", "10");

    ClientPtr c1 = clientManager.registerClient("Jan", "Kowalski", "11111111111", addr1);
    ClientPtr c2 = clientManager.registerClient("Anna", "Nowak", "22222222222", addr2);

    VehiclePtr v1 = vehicleManager.registerBicycle("ROWER1", 50);
    VehiclePtr v2 = vehicleManager.registerCar("AUTO1", 200, 2000, SegmentType::C);
    VehiclePtr v3 = vehicleManager.registerMoped("MOPED1", 100, 1000);

    namespace pt = boost::posix_time;
    pt::ptime pastTime = pt::second_clock::local_time() - pt::hours(72);
    rentManager.rentVehicle(c1, v1, pastTime);
}

LogicContainer::~LogicContainer() {}

ClientManager& LogicContainer::getClientManager() { return clientManager; }
VehicleManager& LogicContainer::getVehicleManager() { return vehicleManager; }
RentManager& LogicContainer::getRentManager() { return rentManager; }