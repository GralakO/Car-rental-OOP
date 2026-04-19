#include <boost/test/unit_test.hpp>
#include <boost/date_time.hpp>
#include "model/Rent.h"
#include "model/Client.h"
#include "model/Bicycle.h"
#include "model/ClientType.h"
#include "model/Address.h"
#include "typedefs.h"

namespace pt = boost::posix_time;
namespace gr = boost::gregorian;

struct RentTestFixture {
    AddressPtr testAddress;
    ClientPtr testClient;
    VehiclePtr testVehicle;
    pt::ptime testTime1;

    RentTestFixture() {
        testAddress = new Address("Lodz", "Piotrkowska", "1");
        testClient = new Client("Oskar", "Gralak", "12345678901", testAddress);
        testVehicle = new Bicycle("ELE242", 100);
        testTime1 = pt::ptime(gr::date(2026, 1, 1), pt::hours(12) + pt::minutes(0));
    }

    ~RentTestFixture() {
        delete testAddress;
        delete testClient;
        delete testVehicle;
    }
};

BOOST_FIXTURE_TEST_SUITE(RentTestSuite, RentTestFixture)

BOOST_AUTO_TEST_CASE(TestDefaultBeginTime) {
    //przypadek bez podanego czasu.
    RentPtr r = new Rent(1, testClient, testVehicle, pt::not_a_date_time);

    pt::ptime now = pt::second_clock::local_time();
    
    BOOST_TEST_REQUIRE(!r->getBeginTime().is_not_a_date_time()); 
    
    pt::time_period period = pt::time_period(r->getBeginTime(), now);
    BOOST_TEST((period.length().hours() == 0 && period.length().minutes() == 0));
    
    BOOST_TEST(r->getEndTime().is_not_a_date_time());

    delete r;
}

BOOST_AUTO_TEST_CASE(TestSpecificBeginTime) {
    // przypadek z podanym czasem
    RentPtr r = new Rent(2, testClient, testVehicle, testTime1);
    
    BOOST_TEST_REQUIRE(!r->getBeginTime().is_not_a_date_time());
    BOOST_TEST(r->getBeginTime() == testTime1);
    BOOST_TEST(r->getEndTime().is_not_a_date_time());

    delete r;
}

BOOST_AUTO_TEST_CASE(EndRentTest) {
    RentPtr r = new Rent(3, testClient, testVehicle, testTime1);

    // scenario negaytwne - proba zakonczenia przed rozpoczeciem
    pt::ptime tooEarly = testTime1 - pt::hours(2); 
    r->endRent(tooEarly);
    
    BOOST_TEST(r->getEndTime() == testTime1);

    // scenario negatynwe - nadpisanie ustalonego juz czasu zakoneczenia
    pt::ptime attemptTwo = testTime1 + pt::hours(5);
    r->endRent(attemptTwo);
    
    BOOST_TEST(r->getEndTime() == testTime1);

    delete r;
}

BOOST_AUTO_TEST_CASE(GetRentDaysTest) {
    RentPtr r_not_ended = new Rent(4, testClient, testVehicle, testTime1);
    BOOST_TEST(r_not_ended->getRentDays() == 0);
    delete r_not_ended;

    RentPtr r_canceled = new Rent(5, testClient, testVehicle, testTime1);
    r_canceled->endRent(testTime1);
    BOOST_TEST(r_canceled->getRentDays() == 0);
    delete r_canceled;

    RentPtr r_one_min = new Rent(6, testClient, testVehicle, testTime1);
    r_one_min->endRent(testTime1 + pt::minutes(1));
    BOOST_TEST(r_one_min->getRentDays() == 1);
    delete r_one_min;

    RentPtr r_almost_day = new Rent(7, testClient, testVehicle, testTime1);
    r_almost_day->endRent(testTime1 + pt::hours(23) + pt::minutes(59));
    BOOST_TEST(r_almost_day->getRentDays() == 1);
    delete r_almost_day;

    RentPtr r_exact_24h = new Rent(8, testClient, testVehicle, testTime1);
    r_exact_24h->endRent(testTime1 + pt::hours(24));
    BOOST_TEST(r_exact_24h->getRentDays() == 2);
    delete r_exact_24h;

    RentPtr r_over_24h = new Rent(9, testClient, testVehicle, testTime1);
    r_over_24h->endRent(testTime1 + pt::hours(24) + pt::minutes(1));
    BOOST_TEST(r_over_24h->getRentDays() == 2);
    delete r_over_24h;
}

BOOST_AUTO_TEST_CASE(RentCostPositiveTest) {
    ClientPtr platClient = new Client("A", "B", "123", testAddress, new Platinum());
    VehiclePtr bike = new Bicycle("ROWER1", 100);
    RentPtr rent = new Rent(1, platClient, bike, testTime1);
    rent->endRent(testTime1 + pt::hours(48)); 

    BOOST_TEST(rent->getRentDays() == 3);
    BOOST_TEST(rent->getRentCost() == 270); 

    delete rent; delete platClient; delete bike;
}

BOOST_AUTO_TEST_CASE(RentCostNegativeTest) {
    ClientPtr bronzeClient = new Client("A", "B", "123", testAddress, new Bronze());
    VehiclePtr cheapBike = new Bicycle("ROWER2", 1); 
    RentPtr rent = new Rent(2, bronzeClient, cheapBike, testTime1);
    rent->endRent(testTime1 + pt::hours(24)); 

    BOOST_TEST(rent->getRentDays() == 2);
    BOOST_TEST(rent->getRentCost() == 0); 

    delete rent; delete bronzeClient; delete cheapBike;
}

BOOST_AUTO_TEST_SUITE_END()