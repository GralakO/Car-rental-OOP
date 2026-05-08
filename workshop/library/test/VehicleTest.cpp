#include <boost/test/unit_test.hpp>
#include "model/Bicycle.h"
#include "model/Moped.h"
#include "model/Car.h"
#include "typedefs.h"

BOOST_AUTO_TEST_SUITE(VehiclePolymorphismTestSuite)

BOOST_AUTO_TEST_CASE(BicyclePositiveTest) {
    VehiclePtr bicycle = std::make_shared<Bicycle>("ROWER1", 100);
    BOOST_TEST(bicycle->getActualRentalPrice() == 100.0);
}

BOOST_AUTO_TEST_CASE(BicycleNegativeTest) {
    VehiclePtr bicycle = std::make_shared<Bicycle>("ROWER1", -50);
    BOOST_TEST(bicycle->getActualRentalPrice() == 0.0);
}

BOOST_AUTO_TEST_CASE(MotorVehiclePositiveTest) {
    VehiclePtr mopedSmall = std::make_shared<Moped>("MOP1", 100, 800);
    BOOST_TEST(mopedSmall->getActualRentalPrice() == 100.0);

    VehiclePtr mopedExact = std::make_shared<Moped>("MOP2", 100, 1000);
    BOOST_TEST(mopedExact->getActualRentalPrice() == 100.0);

    VehiclePtr mopedMedium = std::make_shared<Moped>("MOP3", 100, 1500);
    BOOST_TEST(mopedMedium->getActualRentalPrice() == 125.0);

    VehiclePtr mopedLarge = std::make_shared<Moped>("MOP4", 100, 2500);
    BOOST_TEST(mopedLarge->getActualRentalPrice() == 150.0);
}

BOOST_AUTO_TEST_CASE(MotorVehicleNegativeTest) {
    VehiclePtr moped1 = std::make_shared<Moped>("MOP1", -200, 1500);
    BOOST_TEST(moped1->getActualRentalPrice() == 0.0);

    VehiclePtr moped2 = std::make_shared<Moped>("MOP2", 100, -500);
    BOOST_TEST(moped2->getActualRentalPrice() == 100.0);
}

BOOST_AUTO_TEST_CASE(CarPositiveTest) {
    VehiclePtr carA = std::make_shared<Car>("CAR_A", 100, 1500, SegmentType::A);
    BOOST_TEST(carA->getActualRentalPrice() == 125.0);

    VehiclePtr carE = std::make_shared<Car>("CAR_E", 100, 1500, SegmentType::E);
    BOOST_TEST(carE->getActualRentalPrice() == 187.5);
}

BOOST_AUTO_TEST_CASE(CarNegativeTest) {
    VehiclePtr car = std::make_shared<Car>("CAR_A", -100, 1500, SegmentType::B);
    BOOST_TEST(car->getActualRentalPrice() == 0.0);
}

BOOST_AUTO_TEST_SUITE_END()
