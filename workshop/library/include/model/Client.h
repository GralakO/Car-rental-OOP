//
// Created by brudson on 3/14/26.
//
#ifndef CLIENT_H
#define CLIENT_H

#include <memory>
#include <string>
#include <vector>
#include "typedefs.h"


/**
 * @class Client
 * @brief Klasa reprezentujaca klienta wypozyczalni.
 */
class Client : public std::enable_shared_from_this<Client> {
private:
    std::string firstName;
    std::string lastName;
    std::string personalID;
    AddressPtr address;
    std::vector<RentPtr> currentRents;

    ClientTypePtr clientType;

    /**
     * @brief Prywatny konstruktor domyslny.
     * Uniemozliwia utworzenie klienta bez podania danych.
     */
    Client();

public:
    /**
     * @brief Konstruktor parametrowy klienta.
     * @param firstName Imie klienta.
     * @param lastName Nazwisko klienta.
     * @param personalID PESEL klienta.
     * @param address Wskaznik na obiekt adresu klienta.
     * @note Wynik poprawnego wykonania: wszystkie pola beda zainicjalizowane.
     * Przyklad uzycia:
     * \code Client clientexample("Jesse","Pinkman","90101012345",address); \endcode
     */
    Client(const std::string& firstName, const std::string& lastName, const std::string& personalID, AddressPtr address, ClientTypePtr clientType = nullptr);

    /**
     * @brief Usuwa obiekt klienta i zwalnia zasoby.
     */
    ~Client();

    /**
     * @brief Zwraca sformatowane podstawowe informacje o kliencie.
     * @return std::string Lancuch znakow zawierajacy imie, nazwisko i PESEL.
     * Przyklad uzycia:
     * \code std::string info = clientExample.getInfo(); \endcode
     */
    std::string getInfo() const;

    /**
     * @brief Zwraca pelne informacje o kliencie, wlacznie z adresem.
     * @return std::string Lancuch znakow z danymi klienta i jego adresem.
     */
    std::string getFullInfo() const;

    /**
     * @brief Dodaje wypozyczenie do listy biezacych wypozyczen klienta.
     * @param rent Wskaznik na obiekt wypozyczenia.
     */
    void addRent(RentPtr rent);

    /**
     * @brief Usuwa wypozyczenie z listy biezacych wypozyczen klienta.
     * @param rent Wskaznik na obiekt wypozyczenia do usuniecia.
     */
    void removeRent(RentPtr rent);

    /**
     * @brief Zwraca wektor biezacych wypozyczen klienta.
     * @return const std::vector<Rent*>& Referencja do wektora wypozyczen.
     */
    const std::vector<RentPtr>& getCurrentRents() const;

    void setClientType(ClientTypePtr type);
    int getMaxVehicles() const;
    double applyDiscount(double price) const;

    /**
     * @brief Zwraca aktualne imie klienta.
     * @return const std::string& Wartosc pola firstName.
     */
    const std::string& getFirstName() const;

    /**
     * @brief Zwraca aktualne nazwisko klienta.
     * @return const std::string& Wartosc pola lastName.
     */
    const std::string& getLastName() const;

    /**
     * @brief Zwraca numer PESEL klienta.
     * @return const std::string& Wartosc pola personalID.
     */
    const std::string& getPersonalID() const;

    /**
     * @brief Zwraca wskaznik na adres przypisany do klienta.
     * @return Address* Wskaznik na obiekt adresu.
     */
    AddressPtr getAddress() const;

    /**
     * @brief Przypisuje nowy adres do klienta.
     * @param address Wskaznik na nowy obiekt adresu.
     */
    void setAddress(AddressPtr address);

    /**
     * @brief Zmienia imie klienta.
     * @param firstName Nowe imie klienta.
     * @note Kontrakt: Imie zostanie zmienione tylko wtedy, gdy przekazany napis nie jest pusty.
     * W przeciwnym razie stara wartosc zostaje zachowana.
     * Przyklad uzycia:
     * \code clientExample.setFirstName("Saul"); \endcode
     */
    void setFirstName(const std::string& firstName);

    /**
     * @brief Zmienia nazwisko klienta.
     * @param lastName Nowe nazwisko klienta.
     * @note Kontrakt: Nazwisko zostanie zmienione tylko pod warunkiem, ze parametr nie jest pusty.
     * Przyklad uzycia:
     * \code clientExample.setLastName("Goodman"); \endcode
     */
    void setLastName(const std::string& lastName);
};

#endif
