#ifndef RENT_H
#define RENT_H

#include <string>
#include <boost/date_time.hpp>
#include "typedefs.h"


namespace pt = boost::posix_time;

/**
 * @class Rent
 * @brief klasa reprezentujaca wypozyczenie pojazdu przez klienta
 */
class Rent : public std::enable_shared_from_this<Rent>{
private:
    int id;
    std::weak_ptr<Client> client;
    VehiclePtr vehicle;
    pt::ptime beginTime;
    pt::ptime endTime;
    int rentCost;

public:
    /**
     * @brief konstruktor obiektu klasy Rent
     * @param id unikalny identyfikator wypozyczenia
     * @param client wskaznik na klienta dokonujacego wypozyczenia
     * @param vehicle wskaznik na wypozyczony pojazd
     * @param beginTime czas rozpoczecia wypozyczenia (domyslnie czas biezacy jesli not_a_date_time)
     */
    Rent(int id, ClientPtr client, VehiclePtr vehicle, pt::ptime beginTime = pt::not_a_date_time);

    /**
     * @brief destruktor klasy Rent
     */
    ~Rent();

    /**
     * @brief pobiera informacje o wypozyczeniu
     * @return std::string dane wypozyczenia w formacie tekstowym
     */
    std::string getInfo() const;

    /**
     * @brief zwraca id wypozyczenia
     * @return int identyfikator
     */
    int getId() const;

    /**
     * @brief pobiera wskaznik na klienta
     * @return Client* wskaznik na obiekt klienta
     */
    ClientPtr getClient() const;

    /**
     * @brief pobiera wskaznik na pojazd
     * @return Vehicle* wskaznik na obiekt pojazdu
     */
    VehiclePtr getVehicle() const;

    /**
     * @brief zwraca czas rozpoczecia wypozyczenia
     * @return pt::ptime czas rozpoczecia
     */
    pt::ptime getBeginTime() const;

    /**
     * @brief zwraca czas zakonczenia wypozyczenia
     * @return pt::ptime czas zakonczenia
     */
    pt::ptime getEndTime() const;

    /**
     * @brief oblicza liczbe dni wypozyczenia
     * @return int liczba rozpoczetych dob wypozyczenia
     */
    int getRentDays() const;

    /**
     * @brief zwraca calkowity koszt wypozyczenia
     * @return int koszt w zaleznosci od liczby dni i ceny pojazdu
     */
    int getRentCost() const;

    /**
     * @brief konczy wypozyczenie i ustala czas zakonczenia
     * @param endTime czas zakonczenia (domyslnie czas biezacy jesli not_a_date_time)
     */
    void endRent(pt::ptime endTime = pt::not_a_date_time);
};

#endif
