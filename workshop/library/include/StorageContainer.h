#ifndef STORAGECONTAINER_H
#define STORAGECONTAINER_H

#include "repositories/ClientRepository.h"
#include "repositories/VehicleRepository.h"
#include "repositories/RentRepository.h"
#include <vector>

/**
 * @class StorageContainer
 * @brief Glowna klasa pelniaca role pojemnika (kontenera) dla wszystkich repozytoriow w systemie.
 * Klasa inicjalizuje, zarzadza czasem zycia i udostepnia repozytoria dla calej aplikacji.
 * Symuluje rowniez dzialanie poczatkowej bazy danych, wstrzykujac przykladowe dane.
 */
class StorageContainer {
private:
    ClientRepository* clientRepository;
    VehicleRepository* vehicleRepository;
    RentRepository* rentRepository;

    std::vector<AddressPtr> addresses;

public:
    /**
     * @brief Konstruktor kontenera.
     * Alokuje pamiec dla repozytoriow i inicjalizuje je zestawem testowych (poczatkowych) danych,
     * takich jak poczatkowi klienci, adresy i pojazdy.
     */
    StorageContainer();

    /**
     * @brief Destruktor kontenera.
     * Zwalnia pamiec zajmowana przez obiekty repozytoriow, co bezpiecznie czysci caly stan aplikacji.
     */
    ~StorageContainer();

    /**
     * @brief Zapewnia dostep do repozytorium klientow.
     * @return ClientRepository* Wskaznik na obiekt repozytorium klientow.
     */
    ClientRepository* getClientRepository() const;

    /**
     * @brief Zapewnia dostep do repozytorium pojazdow (floty).
     * @return VehicleRepository* Wskaznik na obiekt repozytorium pojazdow.
     */
    VehicleRepository* getVehicleRepository() const;

    /**
     * @brief Zapewnia dostep do repozytorium wypozyczen.
     * @return RentRepository* Wskaznik na obiekt repozytorium wypozyczen.
     */
    RentRepository* getRentRepository() const;
};

#endif
