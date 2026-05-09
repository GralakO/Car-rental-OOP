#ifndef CLIENTREPOSITORY_H
#define CLIENTREPOSITORY_H

#include <vector>
#include <string>
#include "typedefs.h"

/**
 * @class ClientRepository
 * @brief Repozytorium zarzadzajace kolekcja klientow w systemie.
 * Pozwala na dodawanie, usuwanie, wyszukiwanie oraz generowanie raportow o klientach.
 */
class ClientRepository {
private:
    std::vector<ClientPtr> clients;

public:
    /**
     * @brief Destruktor klasy ClientRepository.
     */
    ~ClientRepository();

    /**
     * @brief Pobiera klienta ze zbioru na podstawie jego indeksu (pozycji).
     * @param index Indeks klienta w repozytorium (zaczynajac od 0).
     * @return ClientPtr Wspoldzielony wskaznik na znalezionego klienta.
     * @note Kontrakt: Jesli indeks jest poza zakresem (ujemny lub wiekszy/rowny rozmiarowi), zwraca nullptr.
     */
    ClientPtr get(int index) const;

    /**
     * @brief Dodaje nowego klienta do repozytorium.
     * @param client Wspoldzielony wskaznik na klienta.
     * @note Kontrakt: Jesli przekazany wskaznik to nullptr, klient nie zostanie dodany.
     */
    void add(ClientPtr client);

    /**
     * @brief Usuwa wskazanego klienta z repozytorium.
     * @param client Wspoldzielony wskaznik na klienta, ktorego nalezy usunac.
     */
    void remove(ClientPtr client);

    /**
     * @brief Generuje tekstowy raport o wszystkich klientach w repozytorium.
     * @return std::string Sformatowany lancuch znakow z danymi wszystkich klientow.
     */
    std::string report() const;

    /**
     * @brief Zwraca liczbe klientow aktualnie przechowywanych w repozytorium.
     * @return int Liczba klientow.
     */
    int size() const;

    /**
     * @brief Wyszukuje klientow spelniajacych dany warunek (predykat).
     * @param predicate Funkcja lub obiekt funkcyjny okreslajacy warunek wyszukiwania.
     * @return std::vector<ClientPtr> Wektor wskaznikow na klientow spelniajacych warunek.
     */
    std::vector<ClientPtr> findBy(ClientPredicate predicate) const;

    /**
     * @brief Zwraca kopie calej kolekcji klientow.
     * @return std::vector<ClientPtr> Wektor wszystkich klientow.
     */
    std::vector<ClientPtr> findAll() const;

    //el commento needeto here'o
    ClientPtr findByPersonalId(const std::string& personalId) const;
};

#endif
