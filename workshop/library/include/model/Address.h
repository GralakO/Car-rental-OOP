#ifndef ADDRESS_H
#define ADDRESS_H

#include <string>

/**
 * @class Address
 * @brief Klasa przechowująca dane adresowe (miasto, ulica, numer).
 */
class Address {
private:
    std::string Town;   
    std::string Street; 
    std::string Number;

    /**
     * @brief Prywatny konstruktor domyślny.
     * Uniemożliwia utworzenie obiektu bez podania danych.
     */
    Address();

public:
    /**
     * @brief Konstruktor sparametryzowany adresu.
     * @param Town Nazwa miasta.
     * @param Street Nazwa ulicy.
     * @param Number Numer posesji.
     */
    Address(const std::string& Town, const std::string& Street, const std::string& Number);

    /**
     * @brief Destruktor klasy Address.
     */
    ~Address();

    /**
     * @brief Pobiera sformatowany pełny adres.
     * @return std::string Adres w formacie "Miasto, Ulica Numer".
     */
    std::string getInfo() const;
    
    /**
     * @brief Zwraca nazwę miasta.
     * @return const std::string& Miasto.
     */
    const std::string& getTown() const;

    /**
     * @brief Zwraca nazwę ulicy.
     * @return const std::string& Ulica.
     */
    const std::string& getStreet() const;

    /**
     * @brief Zwraca numer domu.
     * @return const std::string& Numer.
     */
    const std::string& getNumber() const;
};

#endif //ADDRESS_H