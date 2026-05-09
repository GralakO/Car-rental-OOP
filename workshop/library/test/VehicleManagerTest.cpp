#include <boost/test/unit_test.hpp>
#include "managers/VehicleManager.h"

struct VehicleManagerFixture {
    VehicleManager manager;
    VehicleManagerFixture() {}
    ~VehicleManagerFixture() {}
};

BOOST_FIXTURE_TEST_SUITE(VehicleManagerTestSuite, VehicleManagerFixture)

BOOST_AUTO_TEST_CASE(RegisterDifferentVehiclesTest) {
    VehiclePtr b1 = manager.registerBicycle("BIKE1", 100);
    VehiclePtr m1 = manager.registerMoped("MOP1", 150, 1000);
    VehiclePtr c1 = manager.registerCar("CAR1", 200, 1500, SegmentType::B);

    BOOST_TEST(manager.findAllVehicles().size() == 3);
    BOOST_TEST(manager.getVehicle("BIKE1") != nullptr);
    
    // Próba rejestracji z tą samą rejestracją powinna zwrócić ten sam obiekt
    VehiclePtr b2 = manager.registerBicycle("BIKE1", 999);
    BOOST_TEST(b1 == b2);
    BOOST_TEST(manager.findAllVehicles().size() == 3);
}

BOOST_AUTO_TEST_CASE(UnregisterAndFindVehiclesTest) {
    VehiclePtr c1 = manager.registerCar("CAR1", 200, 1500, SegmentType::C);
    VehiclePtr c2 = manager.registerCar("CAR2", 300, 2000, SegmentType::D);

    BOOST_TEST(manager.findAllVehicles().size() == 2);

    manager.unregisterVehicle(c1);

    BOOST_TEST(c1->isArchive() == true);
    BOOST_TEST(manager.findAllVehicles().size() == 1);

    auto found = manager.findVehicles([](VehiclePtr v){ return v->getPlateNumber() == "CAR2"; });
    BOOST_TEST(found.size() == 1);
}

BOOST_AUTO_TEST_SUITE_END()