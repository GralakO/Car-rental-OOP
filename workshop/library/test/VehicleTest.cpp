#include <boost/test/unit_test.hpp>
#include "model/Bicycle.h"
#include "model/Moped.h"
#include "model/Car.h"
#include "typedefs.h"

BOOST_AUTO_TEST_SUITE(VehiclePolymorphismTestSuite)

BOOST_AUTO_TEST_CASE(BicyclePositiveTest) {
    VehiclePtr bicycle = new Bicycle("ROWER1", 100);
    BOOST_TEST(bicycle->getActualRentalPrice() == 100.0);
    delete bicycle;
}

BOOST_AUTO_TEST_CASE(BicycleNegativeTest) {
    VehiclePtr bicycle = new Bicycle("ROWER1", -50);
    BOOST_TEST(bicycle->getActualRentalPrice() == 0.0);
    delete bicycle;
}

BOOST_AUTO_TEST_CASE(MotorVehiclePositiveTest) {
    VehiclePtr mopedSmall = new Moped("MOP1", 100, 800);
    BOOST_TEST(mopedSmall->getActualRentalPrice() == 100.0);

    VehiclePtr mopedExact = new Moped("MOP2", 100, 1000);
    BOOST_TEST(mopedExact->getActualRentalPrice() == 100.0);

    VehiclePtr mopedMedium = new Moped("MOP3", 100, 1500);
    BOOST_TEST(mopedMedium->getActualRentalPrice() == 125.0);

    VehiclePtr mopedLarge = new Moped("MOP4", 100, 2500);
    BOOST_TEST(mopedLarge->getActualRentalPrice() == 150.0);

    delete mopedSmall; delete mopedExact; delete mopedMedium; delete mopedLarge;
}

BOOST_AUTO_TEST_CASE(MotorVehicleNegativeTest) {
    VehiclePtr moped1 = new Moped("MOP1", -200, 1500);
    BOOST_TEST(moped1->getActualRentalPrice() == 0.0);

    VehiclePtr moped2 = new Moped("MOP2", 100, -500);
    BOOST_TEST(moped2->getActualRentalPrice() == 100.0);

    delete moped1; delete moped2;
}

BOOST_AUTO_TEST_CASE(CarPositiveTest) {
    VehiclePtr carA = new Car("CAR_A", 100, 1500, SegmentType::A);
    BOOST_TEST(carA->getActualRentalPrice() == 125.0);

    VehiclePtr carE = new Car("CAR_E", 100, 1500, SegmentType::E);
    BOOST_TEST(carE->getActualRentalPrice() == 187.5);

    delete carA; delete carE;
}

BOOST_AUTO_TEST_CASE(CarNegativeTest) {
    VehiclePtr car = new Car("CAR_A", -100, 1500, SegmentType::B);
    BOOST_TEST(car->getActualRentalPrice() == 0.0);
    delete car;
}

BOOST_AUTO_TEST_SUITE_END()