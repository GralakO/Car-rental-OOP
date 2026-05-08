#ifndef MOPED_H
#define MOPED_H

#include "MotorVehicle.h"

/**
 * @class Moped
 * @brief Klasa reprezentujaca motorower. Dziedziczy po MotorVehicle.
 */
class Moped : public MotorVehicle {
public:
    /**
     * @brief Konstruktor parametrowy klasy Moped.
     * @param plateNumber Numer rejestracyjny.
     * @param basePrice Cena bazowa za dobe.
     * @param engineDisplacement Pojemnosc silnika w cm3.
     */
    Moped(const std::string& plateNumber, int basePrice, int engineDisplacement);

    /**
     * @brief Destruktor klasy Moped.
     */
    ~Moped() override;

    /**
     * @brief Oblicza cene wypozyczenia motoroweru.
     * @return double Zwraca wynik metody bazowej z MotorVehicle (bez zmian).
     */
    double getActualRentalPrice() const override;

    /**
     * @brief Zwraca informacje o motorowerze.
     * @return std::string Lancuch znakow z przedrostkiem "Motorower -> ".
     */
    std::string getInfo() const override;
};

#endif