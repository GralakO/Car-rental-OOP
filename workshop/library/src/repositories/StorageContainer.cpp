#include "repositories/StorageContainer.h"
#include "model/Client.h"
#include "model/Bicycle.h"
#include "model/Car.h"
#include "model/Rent.h"
#include "model/Address.h"
#include "model/ClientType.h"

StorageContainer::StorageContainer() {
    clientRepository = new ClientRepository();
    vehicleRepository = new VehicleRepository();
    rentRepository = new RentRepository();

    AddressPtr a1 = std::make_shared<Address>("Lodz", "Piotrkowska", "1");
    AddressPtr a2 = std::make_shared<Address>("Warszawa", "Wiejska", "2");

    ClientPtr c1 = std::make_shared<Client>("Walter", "White", "12345678901", a1, std::make_shared<Default>());
    ClientPtr c2 = std::make_shared<Client>("Jesse", "Pinkman", "09876543210", a2, std::make_shared<Default>());

    clientRepository->add(c1);
    clientRepository->add(c2);

    VehiclePtr v1 = std::make_shared<Bicycle>("ROWER1", 100);
    VehiclePtr v2 = std::make_shared<Car>("AUTO1", 200, 1500, SegmentType::B);

    vehicleRepository->add(v1);
    vehicleRepository->add(v2);

    RentPtr r1 = std::make_shared<Rent>(1, c1, v1, boost::posix_time::second_clock::local_time());
    c1->addRent(r1);
    rentRepository->add(r1);
}

StorageContainer::~StorageContainer() {
    delete rentRepository;
    delete clientRepository;
    delete vehicleRepository;
}

ClientRepository* StorageContainer::getClientRepository() const { return clientRepository; }
VehicleRepository* StorageContainer::getVehicleRepository() const { return vehicleRepository; }
RentRepository* StorageContainer::getRentRepository() const { return rentRepository; }
