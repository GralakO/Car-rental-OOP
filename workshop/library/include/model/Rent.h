#ifndef RENT_H
#define RENT_H

#include <string>

class Client;
class Vehicle;

/**
 * @class Rent
 * @brief Klasa reprezentująca transakcję wypożyczenia pojazdu przez klienta.
 */
class Rent {
private:
    int id;             
    Client* client;     
    Vehicle* vehicle;   

public:
    /**
     * @brief Konstruktor obiektu Rent.
     * @param id Unikalny numer identyfikacyjny.
     * @param client Wskaźnik na obiekt klasy Client.
     * @param vehicle Wskaźnik na obiekt klasy Vehicle.
     */
    Rent(int id, Client* client, Vehicle* vehicle);

    /**
     * @brief Destruktor klasy Rent.
     */
    ~Rent();

    /**
     * @brief Pobiera sformatowane informacje o wypożyczeniu.
     * @return std::string Ciąg znaków zawierający dane ID, klienta i pojazdu.
     */
    std::string getInfo() const;

    /**
     * @brief Zwraca ID wypożyczenia.
     * @return int Identyfikator.
     */
    int getId() const;

    /**
     * @brief Pobiera wskaźnik na klienta przypisanego do wypożyczenia.
     * @return Client* Wskaźnik na obiekt klienta.
     */
    Client* getClient() const;

    /**
     * @brief Pobiera wskaźnik na pojazd przypisany do wypożyczenia.
     * @return Vehicle* Wskaźnik na obiekt pojazdu.
     */
    Vehicle* getVehicle() const;
};

#endif