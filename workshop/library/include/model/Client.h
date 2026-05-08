#ifndef CLIENT_H
#define CLIENT_H

#include <memory>
#include <string>
#include <vector>
#include "typedefs.h"

/**
 * @class Client
 * @brief Klasa reprezentujaca klienta wypozyczalni.
 * Zarzadza podstawowymi danymi klienta, jego typem (znizkami) oraz biezacymi wypozyczeniami.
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
     * Uniemozliwia utworzenie klienta bez podania kompletnych danych.
     */
    Client();

public:
    /**
     * @brief Konstruktor parametrowy klienta.
     * @param firstName Imie klienta.
     * @param lastName Nazwisko klienta.
     * @param personalID PESEL klienta.
     * @param address Wspoldzielony wskaznik na obiekt adresu klienta.
     * @param clientType Wspoldzielony wskaznik na typ klienta (domyslnie nullptr, co oznacza brak typu).
     * @note Kontrakt: Wynikiem poprawnego wykonania jest zainicjalizowanie wszystkich pol obiektu.
     */
    Client(const std::string& firstName, const std::string& lastName, const std::string& personalID, AddressPtr address, ClientTypePtr clientType = nullptr);

    /**
     * @brief Destruktor klasy Client.
     * Dzieki zastosowaniu sprytnych wskaznikow (shared_ptr), pamiec zwalniana jest automatycznie.
     */
    ~Client();

    /**
     * @brief Zwraca sformatowane podstawowe informacje o kliencie.
     * @return std::string Lancuch znakow zawierajacy imie, nazwisko, PESEL oraz ewentualny typ klienta i adres.
     */
    std::string getInfo() const;

    /**
     * @brief Zwraca pelne informacje o kliencie, wlacznie ze spisem biezacych wypozyczen.
     * @return std::string Lancuch znakow z danymi klienta, adresem i lista wypozyczen.
     */
    std::string getFullInfo() const;

    /**
     * @brief Dodaje wypozyczenie do listy biezacych wypozyczen klienta.
     * @param rent Wspoldzielony wskaznik na obiekt wypozyczenia (RentPtr).
     */
    void addRent(RentPtr rent);

    /**
     * @brief Usuwa wypozyczenie z listy biezacych wypozyczen klienta.
     * @param rent Wspoldzielony wskaznik na obiekt wypozyczenia do usuniecia.
     */
    void removeRent(RentPtr rent);

    /**
     * @brief Zwraca wektor biezacych wypozyczen klienta.
     * @return const std::vector<RentPtr>& Referencja do wektora sprytnych wskaznikow na wypozyczenia.
     */
    const std::vector<RentPtr>& getCurrentRents() const;

    /**
     * @brief Ustawia lub zmienia typ klienta (przynaleznosc do programu lojalnosciowego).
     * @param type Wspoldzielony wskaznik na nowy typ klienta (ClientTypePtr).
     */
    void setClientType(ClientTypePtr type);

    /**
     * @brief Pobiera maksymalna dozwolona liczbe wypozyczonych jednoczesnie pojazdow.
     * @return int Maksymalna liczba pojazdow (zalezna od przypisanego typu klienta, domyslnie 1).
     */
    int getMaxVehicles() const;

    /**
     * @brief Oblicza wysokosc znizki naleznej klientowi.
     * @param price Bazowa cena, od ktorej liczona jest znizka.
     * @return double Obliczona kwota rabatu (ktora nalezy odjac od ceny bazowej).
     */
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
     * @brief Zwraca wspoldzielony wskaznik na adres przypisany do klienta.
     * @return AddressPtr Wspoldzielony wskaznik na obiekt adresu.
     */
    AddressPtr getAddress() const;

    /**
     * @brief Przypisuje nowy adres do klienta.
     * @param address Wspoldzielony wskaznik na nowy obiekt adresu (AddressPtr).
     * @note Kontrakt: Adres zostanie zmieniony tylko, gdy przekazany wskaznik nie jest pusty (nullptr).
     */
    void setAddress(AddressPtr address);

    /**
     * @brief Zmienia imie klienta.
     * @param firstName Nowe imie klienta.
     * @note Kontrakt: Imie zostanie zmienione tylko wtedy, gdy przekazany napis nie jest pusty.
     */
    void setFirstName(const std::string& firstName);

    /**
     * @brief Zmienia nazwisko klienta.
     * @param lastName Nowe nazwisko klienta.
     * @note Kontrakt: Nazwisko zostanie zmienione tylko pod warunkiem, ze parametr nie jest pusty.
     */
    void setLastName(const std::string& lastName);
};

#endif
