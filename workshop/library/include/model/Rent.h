#ifndef RENT_H
#define RENT_H

#include <string>
#include <memory>
#include <boost/date_time.hpp>
#include "typedefs.h"

namespace pt = boost::posix_time;

/**
 * @class Rent
 * @brief Klasa reprezentujaca wypozyczenie pojazdu przez klienta.
 * Przechowuje informacje o dacie startu, konca oraz wiaze klienta z wybranym pojazdem.
 */
class Rent : public std::enable_shared_from_this<Rent> {
private:
    int id;
    std::weak_ptr<Client> client;
    VehiclePtr vehicle;
    pt::ptime beginTime;
    pt::ptime endTime;
    int rentCost;

public:
    /**
     * @brief Konstruktor obiektu klasy Rent.
     * @param id Unikalny identyfikator wypozyczenia.
     * @param client Wspoldzielony wskaznik (ClientPtr) na klienta dokonujacego wypozyczenia.
     * @param vehicle Wspoldzielony wskaznik (VehiclePtr) na wypozyczany pojazd.
     * @param beginTime Czas rozpoczecia wypozyczenia (domyslnie czas biezacy, jesli przekazano not_a_date_time).
     * @note Kontrakt: Tworzenie wypozyczenia automatycznie ustawia status pojazdu jako wypozyczony.
     */
    Rent(int id, ClientPtr client, VehiclePtr vehicle, pt::ptime beginTime = pt::not_a_date_time);

    /**
     * @brief Destruktor klasy Rent.
     */
    ~Rent();

    /**
     * @brief Pobiera informacje o wypozyczeniu.
     * @return std::string Dane wypozyczenia (czas trwania, koszt, id) w formacie tekstowym.
     */
    std::string getInfo() const;

    /**
     * @brief Zwraca unikalne ID wypozyczenia.
     * @return int Identyfikator wypozyczenia.
     */
    int getId() const;

    /**
     * @brief Pobiera wskaznik na klienta.
     * Konwertuje wewnetrzny slaby wskaznik (weak_ptr) na wspoldzielony (shared_ptr).
     * @return ClientPtr Wspoldzielony wskaznik na obiekt klienta.
     */
    ClientPtr getClient() const;

    /**
     * @brief Pobiera wskaznik na przypisany pojazd.
     * @return VehiclePtr Wspoldzielony wskaznik na obiekt pojazdu.
     */
    VehiclePtr getVehicle() const;

    /**
     * @brief Zwraca czas rozpoczecia wypozyczenia.
     * @return pt::ptime Czas rozpoczecia (obiekt posix_time).
     */
    pt::ptime getBeginTime() const;

    /**
     * @brief Zwraca czas zakonczenia wypozyczenia.
     * @return pt::ptime Czas zakonczenia (moze zwracac not_a_date_time jesli wypozyczenie wciaz trwa).
     */
    pt::ptime getEndTime() const;

    /**
     * @brief Oblicza liczbe dni trwania wypozyczenia.
     * @return int Liczba rozpoczetych dob wypozyczenia. Zwraca 0, jesli wypozyczenie sie jeszcze nie zakonczylo.
     */
    int getRentDays() const;

    /**
     * @brief Zwraca calkowity koszt wypozyczenia po uwzglednieniu znizek klienta.
     * @return int Ostateczny koszt. Zwraca 0, jesli wypozyczenie trwa.
     */
    int getRentCost() const;

    /**
     * @brief Konczy wypozyczenie, zwalnia pojazd i ustala ostateczny koszt.
     * @param endTime Czas zakonczenia (domyslnie czas biezacy, jesli przekazano not_a_date_time).
     * @note Kontrakt: Metoda zmienia status pojazdu na wolny oraz wykorzystuje typ klienta do kalkulacji zrabatowanego kosztu.
     */
    void endRent(pt::ptime endTime = pt::not_a_date_time);
};

#endif
