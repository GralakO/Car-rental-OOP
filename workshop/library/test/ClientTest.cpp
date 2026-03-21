//
// Created by student on 16.03.2026.
//
/**
 *@file ClientTest.cpp
 *@brief testy jednostkowe dla klasy Client
 */
#include <boost/test/unit_test.hpp>
#include "../include/model/Client.h"
namespace btt = boost::test_tools;

/**
 * @brief zestaw testow sprawdzajacy funkcjonalnosc klasy Client
 */
BOOST_AUTO_TEST_SUITE(TestSuiteClient)

/**
 * @test podstawowy test tolerancji i asercji (tolerancji zmiennoprzecinkowej, zeby nie bylo)
 */
BOOST_AUTO_TEST_CASE(AssertionsTests) {
        BOOST_TEST(1.0/3.0 == 0.333, btt::tolerance(0.002));
        BOOST_TEST(true);
    }

/**
 * @test sprawdzenie poprawnosci inicjalizacji obiektu Client przez konstruktor
 * @detail weryfikuje czy gettery zwracaja dane podane podczas tworzenia pbiektu
 */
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

/**
 * @test pozytywny scenariusz dla zmiany imienia
 * @details sprawdza czy metoda setFirstName poprawnie aktualizuje imie klienta
 */
BOOST_AUTO_TEST_CASE(FirstNamePositive)
    {
        Client c("Jesse", "Pinkman", "12345678901");

        const std::string newName = "Adam";
        c.setFirstName(newName);

        BOOST_TEST(c.getFirstName() == newName);
    }

/**
 * @test scenariusz negatywny dla zmiany imienia (pusty ciag znakow)
 * @details sprawdza zachowanie systemu przy probie ustawienia pustego imienia
 */
BOOST_AUTO_TEST_CASE(FirstNameNegative) {
    Client c("Jesse", "Pinkman", "12345678901");

    const std::string newName = "";
    c.setFirstName(newName);

    BOOST_TEST(c.getFirstName() == newName);
    }
/**
 * @test pozytywny scenariusz dla zmiany nazwiska
 * @details sprawdza czy metoda setLastName poprawnie aktualizuje nazwisko klienta
 */
BOOST_AUTO_TEST_CASE(LastNamePositive)
{
    Client c("Jesse", "Pinkman", "12345678901");

    const std::string newName = "Blueman";
    c.setLastName(newName);

    BOOST_TEST(c.getLastName() == newName);
}
/**
 * @test scenariusz negatywny dla zmiany nazwiska (pusty ciag znakow)
 * @details sprawdza zachowanie systemu przy probie ustawienia pustego nazwiska
 */
BOOST_AUTO_TEST_CASE(LastNameNegative) {
    Client c("Jesse", "Pinkman", "12345678901");

    const std::string newName = "";
    c.setLastName(newName);

    BOOST_TEST(c.getLastName() == newName);
}
BOOST_AUTO_TEST_SUITE_END()
