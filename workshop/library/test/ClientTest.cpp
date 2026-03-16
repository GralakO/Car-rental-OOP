//
// Created by student on 16.03.2026.
//
#include <boost/test/unit_test.hpp>

namespace btt = boost::test_tools;


BOOST_AUTO_TEST_SUITE(TestSuiteClient)

    BOOST_AUTO_TEST_CASE(AssertionsTests) {
        BOOST_TEST(1.0/3.0 == 0.333, btt::tolerance(0.002));
        BOOST_TEST(true);
    }

BOOST_AUTO_TEST_SUITE_END()
