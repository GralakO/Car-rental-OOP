#ifndef LOGICCONTAINER_H
#define LOGICCONTAINER_H

#include "managers/ClientManager.h"
#include "managers/VehicleManager.h"
#include "managers/RentManager.h"

/**
 * @class LogicContainer
 * @brief Główny kontener zbierający wszystkie zarządce systemu wypożyczalni.
 * @details Klasa sluży jako pojedynczy punkt dostępu do całej logiki biznesowej
 * aplikacji. Utrzymuje instancje menedżerow: klientow, pojazdow i wypożyczeń.
 * Często jest wykorzystywana do zasilania aplikacji początkowym zestawem danych.
 */
class LogicContainer {
private:
    ClientManager clientManager;
    VehicleManager vehicleManager;
    RentManager rentManager;

public:
    /**
     * @brief Konstruktor domyślny. Często wypełnia menedżery danymi testowymi/początkowymi.
     */
    LogicContainer();
    ~LogicContainer();

    /**
     * @brief Zwraca dostęp do zarządcy klientów.
     * @return ClientManager& Referencja na zarządcę klientów.
     */
    ClientManager& getClientManager();

    /**
     * @brief Zwraca dostęp do zarządcy pojazdów.
     * @return VehicleManager& Referencja na zarządcę pojazdów.
     */
    VehicleManager& getVehicleManager();

    /**
     * @brief Zwraca dostęp do zarządcy wypożyczeń.
     * @return RentManager& Referencja na zarządcę wypożyczeń.
     */
    RentManager& getRentManager();
};

#endif