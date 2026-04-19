//
// Created by student on 16.03.2026.
//
/**
 *@file ClientTest.cpp
 *@brief testy jednostkowe dla klasy Client
 */
#include <boost/test/unit_test.hpp>
#include "../include/model/Client.h"
#include "../include/model/Address.h"
#include "../include/model/ClientType.h"
#include "../include/typedefs.h"

namespace btt = boost::test_tools;

/**
 * @brief Struktura Fixture przygotowujaca srodowisko do testow (wspoldzielone obiekty Address).
 * Zapobiega wyciekom pamieci w testach.
 */
struct TestSuiteClientFixture {
    const std::string testFirstName = "Walter";
    const std::string testLastName = "White";
    const std::string testPersonalID = "12345678901";
    AddressPtr testaddress1;
    AddressPtr testaddress2;

    TestSuiteClientFixture() {
        testaddress1 = new Address("Albuquerque", "Negra Arroyo Lane", "308");
        testaddress2 = new Address("Albuquerque", "Margarita St", "104");
    }

    ~TestSuiteClientFixture() {
        delete testaddress1;
        delete testaddress2;
    }
};

/**
 * @brief zestaw testow sprawdzajacy funkcjonalnosc klasy Client
 *Uzywamy BOOST_FIXTURE_TEST_SUITE, aby miec dostep do pol struktury Fixture
 */
BOOST_FIXTURE_TEST_SUITE(TestSuiteClient, TestSuiteClientFixture)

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
BOOST_AUTO_TEST_CASE(ParamTest) {
    const std::string first = "Gustavo";
    const std::string last = "Fring";
    const std::string pesel = "12345678901";

    ClientPtr c = new Client(first, last, pesel, testaddress1);

    BOOST_TEST(c->getFirstName() == first);
    BOOST_TEST(c->getLastName() == last);
    BOOST_TEST(c->getPersonalID() == pesel);
    BOOST_TEST(c->getAddress() == testaddress1);
    
    delete c;
}

/**
 * @test pozytywny scenariusz dla zmiany imienia
 * @details sprawdza czy metoda setFirstName poprawnie aktualizuje imie klienta
 */
BOOST_AUTO_TEST_CASE(FirstNamePositive) {
    ClientPtr c = new Client("Jesse", "Pinkman", "12345678901", testaddress1);

    const std::string newName = "Adam";
    c->setFirstName(newName);

    BOOST_TEST(c->getFirstName() == newName);
    delete c;
}

/**
 * @test scenariusz negatywny dla zmiany imienia (pusty ciag znakow)
 * @details sprawdza zachowanie systemu przy probie ustawienia pustego imienia
 */
BOOST_AUTO_TEST_CASE(FirstNameNegative) {
    ClientPtr c = new Client("Jesse", "Pinkman", "12345678901", testaddress1);
    
    std::string oldName = c->getFirstName(); 
    
    c->setFirstName(""); 
    
    BOOST_TEST(c->getFirstName() == oldName);
    delete c;
}

/**
 * @test pozytywny scenariusz dla zmiany nazwiska
 * @details sprawdza czy metoda setLastName poprawnie aktualizuje nazwisko klienta
 */
BOOST_AUTO_TEST_CASE(LastNamePositive) {
    ClientPtr c = new Client("Jesse", "Pinkman", "12345678901", testaddress1);

    const std::string newName = "Blueman";
    c->setLastName(newName);

    BOOST_TEST(c->getLastName() == newName);
    delete c;
}

/**
 * @test scenariusz negatywny dla zmiany nazwiska (pusty ciag znakow)
 * @details sprawdza zachowanie systemu przy probie ustawienia pustego nazwiska
 */
BOOST_AUTO_TEST_CASE(LastNameNegative) {
    ClientPtr c = new Client("Jesse", "Pinkman", "12345678901", testaddress1);
    
    std::string oldName = c->getLastName();
    c->setLastName("");
    
    BOOST_TEST(c->getLastName() == oldName);
    delete c;
}

/**
* @test scenariusze dla zmiany adresu (dodany test)
*/
BOOST_AUTO_TEST_CASE(AddressSettersTest) {
    ClientPtr c = new Client("Jesse", "Pinkman", "12345678901", testaddress1);
    
    //zmianka na inny address
    c->setAddress(testaddress2);
    BOOST_TEST(c->getAddress() == testaddress2);

    // Test negatywny - proba przypisania pustego wskaznika (nullptr)
    c->setAddress(nullptr);
    BOOST_TEST(c->getAddress() == testaddress2); // Wskaznik powinien zostac bez zmian
    
    delete c;
}

BOOST_AUTO_TEST_CASE(ClientTypePositiveTest) {
    ClientPtr c1 = new Client("Saul", "Goodman", "111", testaddress1, new Bronze());
    BOOST_TEST(c1->getMaxVehicles() == 2);
    BOOST_TEST(c1->applyDiscount(100.0) == 3.0);

    ClientPtr c2 = new Client("Mike", "Ehrmantraut", "222", testaddress1, new Diamond());
    BOOST_TEST(c2->getMaxVehicles() == 10);
    BOOST_TEST(c2->applyDiscount(100.0) == 10.0);
    BOOST_TEST(c2->applyDiscount(600.0) == 240.0);

    delete c1; 
    delete c2;
}

BOOST_AUTO_TEST_CASE(ClientTypeNegativeAndChangeTest) {
    ClientPtr client = new Client("Todd", "Alquist", "333", testaddress1, nullptr);
    BOOST_TEST(client->getMaxVehicles() == 1);
    BOOST_TEST(client->applyDiscount(100.0) == 0.0);

    client->setClientType(new Gold());
    BOOST_TEST(client->applyDiscount(-100.0) == -5.0);

    delete client;
}

BOOST_AUTO_TEST_SUITE_END()