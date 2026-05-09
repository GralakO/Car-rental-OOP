#include <boost/test/unit_test.hpp>
#include "managers/RentManager.h"
#include "model/Bicycle.h"
#include "model/Car.h"
#include "model/Address.h"
#include "model/ClientType.h"

struct RentManagerFixture {
    RentManager manager;
    ClientPtr c1, c2;
    VehiclePtr v1, v2;
    pt::ptime t1;

    RentManagerFixture() {
        AddressPtr addr = std::make_shared<Address>("Lodz", "Piotrkowska", "1");
        c1 = std::make_shared<Client>("Jan", "Kowalski", "111", addr);
        c2 = std::make_shared<Client>("Anna", "Nowak", "222", addr);
        v1 = std::make_shared<Bicycle>("ROWER1", 100);
        v2 = std::make_shared<Car>("AUTO1", 200, 2000, SegmentType::C);
        t1 = pt::second_clock::local_time() - pt::hours(48); // Dwa dni temu
    }
};

BOOST_FIXTURE_TEST_SUITE(RentManagerTestSuite, RentManagerFixture)

BOOST_AUTO_TEST_CASE(RentVehiclePositiveTest) {
    RentPtr r = manager.rentVehicle(c1, v1, t1);
    BOOST_TEST_REQUIRE(r != nullptr);
    BOOST_TEST(manager.findAllRents().size() == 1);
    BOOST_TEST(manager.getClientRents(c1).size() == 1);
    BOOST_TEST(manager.getVehicleRent(v1) == r);
}

BOOST_AUTO_TEST_CASE(RentVehicleNegativeTests) {
    RentPtr r1 = manager.rentVehicle(c1, v1, t1);
    BOOST_TEST_REQUIRE(r1 != nullptr);
    RentPtr r2 = manager.rentVehicle(c1, v2, t1);
    BOOST_TEST(r2 == nullptr);

    RentPtr r3 = manager.rentVehicle(c2, v1, t1);
    BOOST_TEST(r3 == nullptr);

    c2->setArchive(true);
    RentPtr r4 = manager.rentVehicle(c2, v2, t1);
    BOOST_TEST(r4 == nullptr);
}

BOOST_AUTO_TEST_CASE(ReturnVehicleAndBalanceTest) {
    RentPtr r = manager.rentVehicle(c1, v1, t1);

    pt::ptime endTime = t1 + pt::hours(48);
    manager.returnVehicle(v1, endTime);

    BOOST_TEST(manager.findAllRents().size() == 0);
    BOOST_TEST(manager.getVehicleRent(v1) == nullptr);

    double balance = manager.checkClientRentBalance(c1);
    BOOST_TEST(balance == 300.0);

    BOOST_TEST(c1->getMaxVehicles() == 3);
}

BOOST_AUTO_TEST_SUITE_END()