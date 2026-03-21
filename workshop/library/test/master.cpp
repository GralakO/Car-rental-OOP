//
// Created by student on 16.03.2026.
//
/**
 * @file master.cpp
 * @brief Główny plik konfiguracyjny testów Boost Unit Test Framework.
 * @details Definiuje punkt wejścia (main) dla wszystkich zestawów testowych w projekcie.
 */
#define BOOST_AUTO_TEST_MAIN //root of all tests suites and cases
#define BOOST_TEST_DYN_LINK //use shared boost library
#include <boost/test/unit_test.hpp>

using namespace boost::unit_test;

/**
 * @struct TestConfig
 * @brief Struktura konfiguracji globalnej dla testów.
 * @details Pozwala na ustawienie globalnych parametrów, takich jak poziom logowania czy tolerancja błędów
 */
struct TestConfig {
    /**
    * @brief Konstruktor konfiguracji ywoływany przed wszystkimi testami
    */
    TestConfig() {
        //      unit_test_log.set_format( output_format.XML );
        //      unit_test_log.set_threshold_level( log_level::all );
        //      expected_failures(2);
        //      timeout(1);
        //      tolerance(0.0001);
    }
    /**
    * @brief Destruktor konfiguracji ywoływany po zakonczeniu testow
    */
    ~TestConfig() {
    }
};
/**
 * Rejestracja globalnej konfiguracji (fixture).
 */
BOOST_GLOBAL_FIXTURE(TestConfig);