#ifndef BICYCLE_H
#define BICYCLE_H

#include "Vehicle.h"

/**
 * @class Bicycle
 * @brief Klasa reprezentujaca rower. Dziedziczy po abstrakcyjnej klasie Vehicle.
 */
class Bicycle : public Vehicle {
public:
    /**
     * @brief Konstruktor parametrowy klasy Bicycle.
     * @param plateNumber Identyfikator/numer rejestracyjny roweru.
     * @param basePrice Podstawowa cena za dobe.
     * @note Przyklad uzycia:
     * \code Bicycle myBike("ROWER1", 50); \endcode
     */
    Bicycle(const std::string& plateNumber, int basePrice);

    /**
     * @brief Destruktor klasy Bicycle.
     */
    ~Bicycle() override;

    /**
     * @brief Zwraca wyliczona cene za wypozyczenie.
     * @return double W przypadku roweru zwraca dokladnie wartosc ceny bazowej.
     */
    double getActualRentalPrice() const override;

    /**
     * @brief Zwraca informacje o rowerze.
     * @return std::string Lancuch znakow z przedrostkiem "Rower -> ".
     */
    std::string getInfo() const override;
};

#endif