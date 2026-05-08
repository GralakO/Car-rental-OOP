//
// Created by brudson on 3/29/26.
//
/**
 *@file AddressTest.cpp
 *@brief Testy jednostkowe dla klasy Address
 */
#include <boost/test/unit_test.hpp>
#include "../include/model/Address.h"

/**
 * @brief Zestaw testow sprawdzajacy funkcjonalnosc klasy Address
 */
BOOST_AUTO_TEST_SUITE(TestSuiteAddress)

/**
 * @test Sprawdzenie poprawnosci inicjalizacji obiektu Address przez konstruktor
 * @details Weryfikuje czy gettery zwracaja dane podane podczas tworzenia obiektu
 */
BOOST_AUTO_TEST_CASE(ParameterConstructorTest) {
    const std::string testTown = "Albuquerque";
    const std::string testStreet = "Negra Arroyo Lane";
    const std::string testNumber = "308";

    Address address(testTown, testStreet, testNumber);

    BOOST_TEST(address.getTown() == testTown);
    BOOST_TEST(address.getStreet() == testStreet);
    BOOST_TEST(address.getNumber() == testNumber);
}

/**
 * @test Sprawdzenie poprawnego dzialania metody getInfo()
 * @details Weryfikuje czy metoda poprawnie skleja wszystkie pola w jeden czytelny ciag znakow
 */
BOOST_AUTO_TEST_CASE(GetInfoTest) {
    Address address("Albuquerque", "Negra Arroyo Lane", "308");

    // +wynik musi pasowac do tego co tu wpisalismy
    std::string expectedInfo = "Miasto: Albuquerque, Ulica: Negra Arroyo Lane, Nr ulicy: 308";

    BOOST_TEST(address.getInfo() == expectedInfo);
}

BOOST_AUTO_TEST_SUITE_END()
