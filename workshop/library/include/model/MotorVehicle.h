#ifndef MOTORVEHICLE_H
#define MOTORVEHICLE_H

#include "Vehicle.h"

/**
 * @class MotorVehicle
 * @brief Abstrakcyjna klasa bazowa dla pojazdow silnikowych. Dziedziczy po Vehicle.
 */
class MotorVehicle : public Vehicle {
private:
    int engineDisplacement;

public:
    /**
     * @brief Konstruktor parametrowy klasy MotorVehicle.
     * @param plateNumber Numer rejestracyjny pojazdu.
     * @param basePrice Podstawowa cena za dobe.
     * @param engineDisplacement Pojemnosc silnika w centymetrach szesciennych.
     */
    MotorVehicle(const std::string& plateNumber, int basePrice, int engineDisplacement);
    
    /**
     * @brief Czysto wirtualny destruktor wymuszajacy abstrakcyjnosc klasy MotorVehicle.
     */
    virtual ~MotorVehicle() = 0; 
    
    /**
     * @brief Oblicza cene wypozyczenia modyfikujac cene bazowa na podstawie silnika.
     * @return double Rzeczywista cena po uwzglednieniu mnoznika pojemnosci.
     */
    double getActualRentalPrice() const override;

    /**
     * @brief Zwraca informacje o pojezdzie silnikowym.
     * @return std::string Lancuch znakow uzupelniony o informacje o pojemnosci silnika.
     */
    std::string getInfo() const override;

    /**
     * @brief Zwraca pojemnosc silnika.
     * @return int Wartosc w cm3.
     */
    int getEngineDisplacement() const;
};

#endif