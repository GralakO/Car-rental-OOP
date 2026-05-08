#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <memory>

/**
 * @class Vehicle
 * @brief Abstrakcyjna klasa bazowa reprezentujaca pojazd w systemie wypozyczalni.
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
     * @note Kontrakt: Jesli basePrice jest ujemny, zostanie ustawiony na 0. Jesli plateNumber jest pusty, zostanie ustawiony na 123456.
     */
    Vehicle(const std::string& plateNumber, int basePrice);

    /**
     * @brief Czysto wirtualny destruktor klasy Vehicle.
     * Czyni klase abstrakcyjna, uniemozliwiajac jej bezposrednie tworzenie.
     */
    virtual ~Vehicle() = 0;

    /**
     * @brief Zwraca sformatowane informacje o pojezdzie.
     * @return std::string Lancuch znakow z danymi pojazdu.
     */
    virtual std::string getInfo() const;

    /**
     * @brief Czysto wirtualna metoda obliczajaca rzeczywista cene wypozyczenia.
     * @return double Wyliczona cena w zaleznosci od typu pojazdu.
     */
    virtual double getActualRentalPrice() const = 0;

    /**
     * @brief Zwraca numer rejestracyjny pojazdu.
     * @return const std::string& Wartosc pola plateNumber.
     */
    const std::string& getPlateNumber() const;

    /**
     * @brief Ustawia nowy numer rejestracyjny.
     * @param plateNumber Nowy numer rejestracyjny pojazdu.
     */
    void setPlateNumber(const std::string& plateNumber);

    /**
     * @brief Zwraca cene bazowa.
     * @return int Wartosc pola basePrice.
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
     * @param rented Nowy status wypozyczenia.
     */
    void setRented(bool rented);
};

#endif
