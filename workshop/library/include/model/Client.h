//
// Created by brudson on 3/14/26.
//
#ifndef CLIENT_H
#define CLIENT_H
#include <string>
#include <vector>
#include "Address.h"


class Rent;

/**
 * @class Client
 * @brief Klasa reprezentujaca klienta wypozyczalni.
 */
class Client {
private:
    std::string firstName;
	std::string lastName;
    std::string personalID;
    Address* address;
	std::vector<Rent*> currentRents;

    Client();

public:
    /**
     * @brief Kontruktor parametrowy kilenta
     * @param firstName imie klienta
     * @param lastName nazwisko klienta
     * @param personalID PESEL klienta
     * @note wynik poprawnego wykonania: wszystkie pola beda zainicjalizowane
     * * Przyklad uzycia:
     * \code Client clientexample("Jesse","Pinkman","90101012345",address); \endcode
     */
    Client(const std::string& firstName, const std::string& lastName, const std::string& personalID, Address* address);

    /**
     * @brief Usuwa obiekt klienta i zwalnia zasoby.
     */
    ~Client();

    /**
    * @brief Zwraca sformatowane informacje o kliencie.
    * @return std::string Lancuch znakow zawierajacy imie, nazwisko i PESEL.
    * * Przyklad uzycia:
    * \code std::string info = clientExample.getInfo(); \endcode
     */
    std::string getInfo() const;
	std::string getFullInfo() const;
	
	void addRent(Rent* rent);
	const std::vector<Rent*>& getCurrentRents() const;
    /**
     * @brief Zwraca aktualne imie klienta.
     * @return std::string Wartosc pola firstName.
     */
    const std::string& getFirstName() const;

    /**
     * @brief Zwraca aktualne nazwisko klienta.
     * @return std::string Wartosc pola lastName.
     */
    const std::string& getLastName() const;

    /**
     * @brief Zwraca numer PESEL klienta
     * @return std::string Wartosc pola personalID
     */
    const std::string& getPersonalID() const;


    Address* getAddress() const;
    void setAddress(Address* address);

    /**
    * @brief Zmienia imie klienta.
    * @param firstName Nowe imie klienta
    * @note Kontrakt: Imie zostnie zmienione tylko wtedy, gdy przekazany napis nie jest pusty
    * W przeciwnym razie stara wartosc zostaje zachowana
    * * Przyklad uzycia:
    * \code clientExample.setFirstName("Saul"); \endcode
    */
    void setFirstName(const std::string& firstName);

    /**
    * @brief Zmienia nazwisko klienta.
    * @param lastName Nowe nazwisko klienta.
    * @note Kontrakt: Nazwisko zostanie zmienione tylko pod warunkiem, ze parametr nie jest pusty.
    * * Przyklad uzycia:
    * \code clientExample.setLastName("Goodman"); \endcode
     */
    void setLastName(const std::string& lastName);
};

#endif
