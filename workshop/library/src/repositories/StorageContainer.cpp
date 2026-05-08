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

    // Wypelnianie danymi
    AddressPtr a1 = new Address("Lodz", "Piotrkowska", "1");
    AddressPtr a2 = new Address("Warszawa", "Wiejska", "2");
    addresses.push_back(a1);
    addresses.push_back(a2);

    ClientPtr c1 = new Client("Walter", "White", "12345678901", a1, new Default());
    ClientPtr c2 = new Client("Jesse", "Pinkman", "09876543210", a2, new Default());

    clientRepository->add(c1);
    clientRepository->add(c2);

    VehiclePtr v1 = new Bicycle("ROWER1", 100);
    VehiclePtr v2 = new Car("AUTO1", 200, 1500, SegmentType::B);

    vehicleRepository->add(v1);
    vehicleRepository->add(v2);

    RentPtr r1 = new Rent(1, c1, v1, boost::posix_time::second_clock::local_time());
    rentRepository->add(r1);
}

StorageContainer::~StorageContainer() {
    delete rentRepository;
    delete clientRepository;
    delete vehicleRepository;

    for(auto addr : addresses) {
        delete addr;
    }
}

ClientRepository* StorageContainer::getClientRepository() const { return clientRepository; }
VehicleRepository* StorageContainer::getVehicleRepository() const { return vehicleRepository; }
RentRepository* StorageContainer::getRentRepository() const { return rentRepository; }
