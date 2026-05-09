#ifndef VEHICLEMANAGER_H
#define VEHICLEMANAGER_H

#include <memory>
#include <string>
#include <vector>
#include "repositories/VehicleRepository.h"
#include "model/Vehicle.h"
#include "model/Bicycle.h"
#include "model/Moped.h"
#include "model/Car.h"
#include "typedefs.h"

/**
 * @class VehicleManager
 * @brief Zarządca pojazdów w systemie wypożyczalni.
 * @details Odpowiada za bezpieczne rejestrowanie, wyszukiwanie i archiwizację
 * różnych typów pojazdów (rowery, motorowery, samochody). Zapewnia unikalność numerów rejestracyjnych.
 */
class VehicleManager {
private:
    std::shared_ptr<VehicleRepository> vehicleRepository;

public:
    VehicleManager();
    ~VehicleManager();

    /**
     * @brief Wyszukuje pojazd po jego numerze rejestracyjnym.
     * @param plateNumber Numer rejestracyjny pojazdu.
     * @return VehiclePtr Wskaźnik na znaleziony pojazd lub nullptr.
     */
    VehiclePtr getVehicle(const std::string& plateNumber) const;

    /**
     * @brief Rejestruje nowy rower w systemie.
     * @param plateNumber Numer rejestracyjny (identyfikator).
     * @param basePrice Cena bazowa za wypożyczenie (w groszach/złotówkach w zależności od założeń).
     * @return VehiclePtr Wskaźnik na rower (nowy lub istniejący).
     */
    VehiclePtr registerBicycle(const std::string& plateNumber, int basePrice);

    /**
     * @brief Rejestruje nowy motorower w systemie.
     * @param plateNumber Numer rejestracyjny.
     * @param basePrice Cena bazowa za wypożyczenie.
     * @param engineDisplacement Pojemność silnika w centymetrach sześciennych.
     * @return VehiclePtr Wskaźnik na motorower.
     */
    VehiclePtr registerMoped(const std::string& plateNumber, int basePrice, int engineDisplacement);

    /**
     * @brief Rejestruje nowy samochód w systemie.
     * @param plateNumber Numer rejestracyjny.
     * @param basePrice Cena bazowa za wypożyczenie.
     * @param engineDisplacement Pojemność silnika.
     * @param segment Klasa segmentu pojazdu (np. A, B, C).
     * @return VehiclePtr Wskaźnik na samochód.
     */
    VehiclePtr registerCar(const std::string& plateNumber, int basePrice, int engineDisplacement, SegmentType segment);

    /**
     * @brief Archiwizuje pojazd (miękkie usuwanie).
     * @param vehicle Wskaźnik na pojazd do zarchiwizowania.
     */
    void unregisterVehicle(VehiclePtr vehicle);

    /**
     * @brief Wyszukuje aktywne (niezarchiwizowane) pojazdy spełniające predykat.
     * @param predicate Warunek logiczny w postaci lambdy.
     * @return std::vector<VehiclePtr> Lista znalezionych pojazdów.
     */
    std::vector<VehiclePtr> findVehicles(VehiclePredicate predicate) const;

    /**
     * @brief Zwraca wszystkie aktywne pojazdy w systemie.
     * @return std::vector<VehiclePtr> Lista wszystkich aktywnych pojazdów.
     */
    std::vector<VehiclePtr> findAllVehicles() const;
};

#endif