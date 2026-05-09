#ifndef RENTMANAGER_H
#define RENTMANAGER_H

#include <memory>
#include <vector>
#include <boost/date_time.hpp>
#include "repositories/RentRepository.h"
#include "model/Rent.h"
#include "model/Client.h"
#include "model/Vehicle.h"
#include "typedefs.h"

namespace pt = boost::posix_time;

/**
 * @class RentManager
 * @brief Główny zarządca procesów wypożyczania i zwrotów.
 * @details Klasa implementuje kluczową logikę biznesową: sprawdza limity pojazdów,
 * weryfikuje dostępność, nalicza bilanse kosztów oraz dynamicznie przyznaje
 * poziomy lojalnościowe (ClientType) na podstawie wydanych pieniędzy. Utrzymuje
 * osobne repozytoria dla wypożyczeń trwających i archiwalnych.
 */
class RentManager {
private:
    std::shared_ptr<RentRepository> currentRents;
    std::shared_ptr<RentRepository> archiveRents;
    int nextRentId;

public:
    RentManager();
    ~RentManager();

    /**
     * @brief Pobiera aktualnie trwające wypożyczenia dla konkretnego klienta.
     * @param client Wskaźnik na klienta.
     * @return std::vector<RentPtr> Lista trwających wypożyczeń klienta.
     */
    std::vector<RentPtr> getClientRents(ClientPtr client) const;

    /**
     * @brief Sprawdza, czy i przez kogo dany pojazd jest obecnie wypożyczony.
     * @param vehicle Wskaźnik na badany pojazd.
     * @return RentPtr Wskaźnik na wypożyczenie, lub nullptr, jeśli pojazd jest wolny.
     */
    RentPtr getVehicleRent(VehiclePtr vehicle) const;

    /**
     * @brief Wyszukuje trwające wypożyczenia według zadanego predykatu.
     * @param predicate Wyrażenie lambda testujące wypożyczenie.
     * @return std::vector<RentPtr> Lista wypożyczeń.
     */
    std::vector<RentPtr> findRents(RentPredicate predicate) const;

    /**
     * @brief Zwraca listę wszystkich aktualnie trwających wypożyczeń.
     * @return std::vector<RentPtr> Lista bieżących wypożyczeń.
     */
    std::vector<RentPtr> findAllRents() const;

    /**
     * @brief Oblicza łączny koszt wszystkich historycznych wypożyczeń klienta.
     * @param client Wskaźnik na klienta.
     * @return double Suma kosztów zakończonych wypożyczeń klienta.
     */
    double checkClientRentBalance(ClientPtr client) const;

    /**
     * @brief Inicjuje proces wypożyczenia pojazdu przez klien
     * @details Metoda sprawdza czy klient ma przypisany wolny slot na pojazd,
     * czy pojazd jest wolny oraz czy podmioty nie są zarchiwizowane.
     * @param client Klient chcący wypożyczyć pojazd.
     * @param vehicle Pojazd do wypożyczenia.
     * @param beginTime Opcjonalny czas rozpoczęcia (domyślnie obecny czas).
     * @return RentPtr Wskaźnik na nowe wypożyczenie lub nullptr w przypadku niespełnienia reguł biznesowych.
     */
    RentPtr rentVehicle(ClientPtr client, VehiclePtr vehicle, pt::ptime beginTime = pt::not_a_date_time);

    /**
     * @brief Zwraca wypożyczony pojazd i przenosi wypożyczenie do archiwum.
     * @details Metoda ustala czas zakończenia, nalicza ostateczny koszt i wywołuje
     * procedurę automatycznej zmiany typu klienta na podstawie zaktualizowanego bilansu.
     * @param vehicle Pojazd, który jest zwracany.
     * @param endTime Opcjonalny czas zakończenia (domyślnie obecny czas).
     */
    void returnVehicle(VehiclePtr vehicle, pt::ptime endTime = pt::not_a_date_time);

    /**
     * @brief Aktualizuje poziom lojalnościowy (ClientType) na podstawie wydanych kwot.
     * @param client Klient podlegający procesowi przeliczenia statusu.
     */
    void changeClientType(ClientPtr client) const;
};

#endif