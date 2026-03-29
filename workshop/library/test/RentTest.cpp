#include <boost/test/unit_test.hpp>
#include "../include/model/Vehicle.h"

struct TestSuiteVehicleFixture {
    const std::string testPlate = "EL12345";
    const int testPrice = 100;
};

BOOST_FIXTURE_TEST_SUITE(TestSuiteVehicle, TestSuiteVehicleFixture)

BOOST_AUTO_TEST_CASE(ConstructorTest) {
    Vehicle v(testPlate, testPrice);
    BOOST_TEST(v.getPlateNumber() == testPlate);
    BOOST_TEST(v.getBasePrice() == testPrice);
    BOOST_TEST(v.isRented() == false);
}

BOOST_AUTO_TEST_CASE(ConstructorNegativeTest) {
    Vehicle v1("", -50);
    BOOST_TEST(v1.getPlateNumber() == "123456");
    BOOST_TEST(v1.getBasePrice() == 0);
}

BOOST_AUTO_TEST_CASE(SettersPositiveTest) {
    Vehicle v(testPlate, testPrice);
    v.setPlateNumber("KRA666");
    v.setBasePrice(200);
    v.setRented(true);

    BOOST_TEST(v.getPlateNumber() == "KRA666");
    BOOST_TEST(v.getBasePrice() == 200);
    BOOST_TEST(v.isRented() == true);
}

BOOST_AUTO_TEST_CASE(SettersNegativeTest) {
    Vehicle v(testPlate, testPrice);
    
    v.setPlateNumber("");
    BOOST_TEST(v.getPlateNumber() == testPlate);

    v.setBasePrice(-10);
    BOOST_TEST(v.getBasePrice() == testPrice);
}

BOOST_AUTO_TEST_SUITE_END()