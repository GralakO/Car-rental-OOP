#ifndef CAR_H
#define CAR_H

#include "MotorVehicle.h"

/**
 * @enum SegmentType
 * @brief Typ wyliczeniowy reprezentujacy segment pojazdu.
 * Elementy maja przypisane wartosci w celu ulatwienia kalkulacji matematycnych.
 */
enum class SegmentType { 
    A = 10, 
    B = 11, 
    C = 12, 
    D = 13, 
    E = 15 
};

/**
 * @class Car
 * @brief Klasa reprezentujaca samochod. Dziedziczy po MotorVehicle.
 */
class Car : public MotorVehicle {
private:
    SegmentType segment;

public:
    /**
     * @brief Konstruktor parametrowy klasy Car.
     * @param plateNumber Numer rejestracyjny.
     * @param basePrice Podstawowa cena za dobe.
     * @param engineDisplacement Pojemnosc silnika w cm3.
     * @param segment Przynaleznosc samochodu do konkretnego segmentu.
     * @note Przyklad uzycia:
     * \code Car myCar("EL123", 200, 1500, SegmentType::C); \endcode
     */
    Car(const std::string& plateNumber, int basePrice, int engineDisplacement, SegmentType segment);

    /**
     * @brief Destruktor klasy Car.
     */
    ~Car() override;

    /**
     * @brief Oblicza koncowa cene wypozyczenia samochodu.
     * @return double Cena obliczona przez MotorVehicle przemnozona dodatkowo przez wspolczynnik segmentu.
     */
    double getActualRentalPrice() const override;

    /**
     * @brief Zwraca informacje o samochodzie.
     * @return std::string Lancuch znakow z podaniem wyliczonego segmentu i informacjami bazowymi.
     */
    std::string getInfo() const override;

    /**
     * @brief Zwraca segment przypisany do samochodu.
     * @return SegmentType Typ wyliczeniowy nalezacy do instancji Car.
     */
    SegmentType getSegment() const;
};

#endif