#ifndef RENTREPOSITORY_H
#define RENTREPOSITORY_H

#include <vector>
#include <string>
#include "typedefs.h"

/**
 * @class RentRepository
 * @brief Repozytorium zarzadzajace kolekcja wypozyczen w systemie.
 * Zapewnia mechanizmy do przechowywania, dodawania, usuwania i wyszukiwania historii oraz biezacych wypozyczen.
 */
class RentRepository {
private:
    std::vector<RentPtr> rents;

public:
    /**
     * @brief Destruktor klasy RentRepository.
     */
    ~RentRepository();

    /**
     * @brief Pobiera wypozyczenie ze zbioru na podstawie jego indeksu.
     * @param index Indeks wypozyczenia w repozytorium (zaczynajac od 0).
     * @return RentPtr Wspoldzielony wskaznik na wypozyczenie.
     * @note Kontrakt: Jesli indeks jest nieprawidlowy, metoda bezpiecznie zwraca nullptr.
     */
    RentPtr get(int index) const;

    /**
     * @brief Dodaje nowe wypozyczenie do repozytorium.
     * @param rent Wspoldzielony wskaznik na obiekt wypozyczenia.
     * @note Kontrakt: Ignoruje probe dodania pustego wskaznika (nullptr).
     */
    void add(RentPtr rent);

    /**
     * @brief Usuwa wskazane wypozyczenie z repozytorium.
     * @param rent Wspoldzielony wskaznik na wypozyczenie do usuniecia.
     */
    void remove(RentPtr rent);

    /**
     * @brief Generuje tekstowy raport o wszystkich wypozyczeniach w repozytorium.
     * @return std::string Zestawienie wypozyczen w formie tekstowej.
     */
    std::string report() const;

    /**
     * @brief Zwraca liczbe przechowywanych wypozyczen.
     * @return int Aktualna wielkosc repozytorium wypozyczen.
     */
    int size() const;

    /**
     * @brief Filtruje wypozyczenia na podstawie przekazanego predykatu.
     * @param predicate Warunek logiczny, ktory musi spelnic wypozyczenie, aby znalezc sie w wynikach.
     * @return std::vector<RentPtr> Lista wypozyczen spelniajacych podany warunek.
     */
    std::vector<RentPtr> findBy(RentPredicate predicate) const;

    /**
     * @brief Zwraca wszystkie wypozyczenia w repozytorium.
     * @return std::vector<RentPtr> Wektor wszystkich wypozyczen.
     */
    std::vector<RentPtr> findAll() const;
};

#endif
