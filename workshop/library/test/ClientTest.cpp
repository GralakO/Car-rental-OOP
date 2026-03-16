//
// Created by student on 16.03.2026.
//
#include <boost/test/unit_test.hpp>
#include "../include/model/Client.h"
namespace btt = boost::test_tools;


BOOST_AUTO_TEST_SUITE(TestSuiteClient)

    BOOST_AUTO_TEST_CASE(AssertionsTests) {
        BOOST_TEST(1.0/3.0 == 0.333, btt::tolerance(0.002));
        BOOST_TEST(true);
    }

    BOOST_AUTO_TEST_CASE(ParamTest)
    {
        const std::string first = "Gustavo";
        const std::string last = "Fring";
        const std::string pesel = "12345678901";

        Client c(first, last, pesel);

        BOOST_TEST(c.getFirstName() == first);
        BOOST_TEST(c.getLastName() == last);
        BOOST_TEST(c.getPersonalID() == pesel);
    }

    BOOST_AUTO_TEST_CASE(FirstNamePositive)
    {
        Client c("Jesse", "Pinkman", "12345678901");

        const std::string newName = "Adam";
        c.setFirstName(newName);

        BOOST_TEST(c.getFirstName() == newName);
    }

    BOOST_AUTO_TEST_CASE(FirstNameNegative) {
    Client c("Jesse", "Pinkman", "12345678901");

    const std::string newName = "";
    c.setFirstName(newName);

    BOOST_TEST(c.getFirstName() == newName);
    }

BOOST_AUTO_TEST_CASE(LastNamePositive)
{
    Client c("Jesse", "Pinkman", "12345678901");

    const std::string newName = "Blueman";
    c.setLastName(newName);

    BOOST_TEST(c.getLastName() == newName);
}

BOOST_AUTO_TEST_CASE(LastNameNegative) {
    Client c("Jesse", "Pinkman", "12345678901");

    const std::string newName = "";
    c.setLastName(newName);

    BOOST_TEST(c.getLastName() == newName);
}
BOOST_AUTO_TEST_SUITE_END()
