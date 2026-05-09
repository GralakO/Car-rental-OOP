#ifndef VEHICLEREPOSITORY_H
#define VEHICLEREPOSITORY_H

#include <vector>
#include <string>
#include "typedefs.h"

/**
 * @class VehicleRepository
 * @brief Repozytorium przechowujace wszystkie pojazdy (flote) w systemie.
 * Odpowiada za ewidencjonowanie pojazdow, ich dodawanie, usuwanie i filtrowanie.
 */
class VehicleRepository {
private:
    std::vector<VehiclePtr> vehicles;

public:
    /**
     * @brief Destruktor klasy VehicleRepository.
     */
    ~VehicleRepository();

    /**
     * @brief Pobiera pojazd na podstawie jego indeksu w repozytorium.
     * @param index Miejsce pojazdu w wewnetrznej strukturze (od 0).
     * @return VehiclePtr Wspoldzielony wskaznik na obiekt pojazdu. Zwraca nullptr dla zlego indeksu.
     */
    VehiclePtr get(int index) const;

    /**
     * @brief Rejestruje nowy pojazd w systemie.
     * @param vehicle Wspoldzielony wskaznik na obiekt dodawanego pojazdu.
     */
    void add(VehiclePtr vehicle);

    /**
     * @brief Wyrejestrowuje (usuwa) pojazd z systemu.
     * @param vehicle Wspoldzielony wskaznik na pojazd przeznaczony do usuniecia.
     */
    void remove(VehiclePtr vehicle);

    /**
     * @brief Generuje czytelny raport zawierajacy informacje o calej flocie pojazdow.
     * @return std::string Tekstowe zestawienie pojazdow.
     */
    std::string report() const;

    /**
     * @brief Zwraca rozmiar floty pojazdow.
     * @return int Liczba pojazdow w repozytorium.
     */
    int size() const;

    /**
     * @brief Wyszukuje pojazdy w oparciu o specyficzny warunek.
     * @param predicate Warunek wyszukiwania (np. tylko pojazdy dostepne).
     * @return std::vector<VehiclePtr> Kolekcja pojazdow pasujacych do kryteriow.
     */
    std::vector<VehiclePtr> findBy(VehiclePredicate predicate) const;

    /**
     * @brief Pobiera cala kolekcje pojazdow.
     * @return std::vector<VehiclePtr> Wszystkie zewidencjonowane pojazdy.
     */
    std::vector<VehiclePtr> findAll() const;

    //comment needed here
    VehiclePtr findByPlateNumber(const std::string& plateNumber) const;
};

#endif
