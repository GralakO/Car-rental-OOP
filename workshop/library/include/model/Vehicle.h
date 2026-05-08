#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <memory>

/**
 * @class Vehicle
 * @brief Abstrakcyjna klasa bazowa reprezentujaca pojazd w systemie wypozyczalni.
 * Stanowi fundament dla bardziej szczegolowych typow pojazdow (np. Rower, Samochod).
 */
class Vehicle : public std::enable_shared_from_this<Vehicle> {
private:
    std::string plateNumber;
    int basePrice;
    bool rented;

public:
    /**
     * @brief Konstruktor parametrowy klasy Vehicle.
     * @param plateNumber Numer rejestracyjny pojazdu.
     * @param basePrice Bazowa cena za dobe wypozyczenia.
     * @note Kontrakt: Jesli basePrice jest ujemny, zostanie automatycznie skorygowany na 0.
     * Jesli plateNumber jest pusty, zostanie ustawiony bezpieczny odpowiednik (np. 123456).
     */
    Vehicle(const std::string& plateNumber, int basePrice);

    /**
     * @brief Czysto wirtualny destruktor klasy Vehicle.
     * Czyni klase abstrakcyjna, uniemozliwiajac bezposrednie tworzenie obiektow typu Vehicle.
     */
    virtual ~Vehicle() = 0;

    /**
     * @brief Zwraca sformatowane informacje o pojezdzie.
     * @return std::string Lancuch znakow z danymi pojazdu (nr rejestracyjny, cena, status).
     */
    virtual std::string getInfo() const;

    /**
     * @brief Czysto wirtualna metoda obliczajaca rzeczywista cene wypozyczenia.
     * @return double Wyliczona cena w zaleznosci od specyfiki konkretnego typu pojazdu.
     */
    virtual double getActualRentalPrice() const = 0;

    /**
     * @brief Zwraca numer rejestracyjny pojazdu.
     * @return const std::string& Wartosc przypisanego numeru rejestracyjnego.
     */
    const std::string& getPlateNumber() const;

    /**
     * @brief Ustawia nowy numer rejestracyjny.
     * @param plateNumber Nowy numer rejestracyjny pojazdu.
     */
    void setPlateNumber(const std::string& plateNumber);

    /**
     * @brief Zwraca cene bazowa pojazdu.
     * @return int Wartosc pola bazowej ceny za dobe.
     */
    int getBasePrice() const;

    /**
     * @brief Ustawia nowa cene bazowa.
     * @param basePrice Nowa cena bazowa wypozyczenia.
     */
    void setBasePrice(int basePrice);

    /**
     * @brief Sprawdza, czy pojazd jest aktualnie wypozyczony.
     * @return true Jesli pojazd jest zajety.
     * @return false Jesli pojazd jest dostepny.
     */
    bool isRented() const;

    /**
     * @brief Zmienia status wypozyczenia pojazdu.
     * @param rented Nowy status (true - wypozyczony, false - wolny).
     */
    void setRented(bool rented);
};

#endif
