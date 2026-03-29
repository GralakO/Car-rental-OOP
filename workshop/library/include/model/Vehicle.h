#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>

/**
 * @class Vehicle
 * @brief Klasa reprezentująca pojazd w systemie wypożyczalni.
 */
class Vehicle {
private:
    std::string plateNumber; 
    int basePrice;           
    bool rented = false;     

public:
    /**
     * @brief Konstruktor pojazdu z walidacją danych.
     * * Jeśli plateNumber jest pusty, ustawiana jest wartość domyślna "123456".
     * Jeśli basePrice jest mniejszy niż 0, ustawiana jest wartość 0.
     * * @param plateNumber Numer rejestracyjny pojazdu.
     * @param basePrice Podstawowa cena za dobę/jednostkę.
     */
    Vehicle(const std::string& plateNumber, int basePrice);

    /**
     * @brief Destruktor klasy Vehicle.
     */
    ~Vehicle();
    
    /**
     * @brief Pobiera informacje o pojeździe.
     * @return std::string Dane pojazdu w formacie tekstowym.
     */
    std::string getInfo() const;
    
    /**
     * @brief Zwraca numer rejestracyjny.
     * @return const std::string& Referencja do numeru rejestracyjnego.
     */
    const std::string& getPlateNumber() const;

    /**
     * @brief Ustawia nowy numer rejestracyjny.
     * @param plateNumber Nowy numer rejestracyjny.
     */
    void setPlateNumber(const std::string& plateNumber);
    
    /**
     * @brief Zwraca cenę bazową.
     * @return int Cena bazowa.
     */
    int getBasePrice() const;

    /**
     * @brief Ustawia nową cenę bazową.
     * @param basePrice Nowa cena (powinna być nieujemna).
     */
    void setBasePrice(int basePrice);
    
    /**
     * @brief Sprawdza, czy pojazd jest aktualnie wypożyczony.
     * @return true Jeśli pojazd jest zajęty.
     * @return false Jeśli pojazd jest dostępny.
     */
    bool isRented() const;

    /**
     * @brief Zmienia status wypożyczenia pojazdu.
     * @param rented Nowy status wypożyczenia.
     */
    void setRented(bool rented);
};

#endif