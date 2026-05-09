#ifndef CLIENTMANAGER_H
#define CLIENTMANAGER_H

#include <memory>
#include <string>
#include <vector>
#include "repositories/ClientRepository.h"
#include "model/Client.h"
#include "typedefs.h"

/**
 * @class ClientManager
 * @brief Zarządca klientów w systemie wypożyczalni.
 * @details Klasa pośredniczy między warstwą prezentacji a repozytorium klientów.
 * Odpowiada za logikę biznesową związaną z klientami, m.in. pilnowanie unikalności
 * identyfikatorów (personalID) oraz obsługę miękkiego usuwania (archiwizacji).
 */
class ClientManager {
private:
    std::shared_ptr<ClientRepository> clientRepository;

public:
    /**
     * @brief Konstruktor domyślny zarządcy klientów.
     */
    ClientManager();

    /**
     * @brief Destruktor zarządcy klientów.
     */
    ~ClientManager();

    /**
     * @brief Rejestruje nowego klienta lub zwraca istniejącego.
     * @details Jeśli w repozytorium istnieje już klient o podanym personalID,
     * metoda zwraca wskaźnik do niego. W przeciwnym razie tworzy nowego klienta.
     * @param firstName Imię klienta.
     * @param lastName Nazwisko klienta.
     * @param personalID Unikalny identyfikator (np. PESEL).
     * @param address Wskaźnik na obiekt adresu klienta.
     * @param clientType Wskaźnik na typ klienta (domyślnie nullptr - typ Default).
     * @return ClientPtr Współdzielony wskaźnik na nowo utworzonego lub istniejącego klienta.
     */
    ClientPtr registerClient(const std::string& firstName, const std::string& lastName, const std::string& personalID, AddressPtr address, ClientTypePtr clientType = nullptr);

    /**
     * @brief Archiwizuje klienta (miękkie usuwanie).
     * @details Zamiast usuwać klienta z pamięci, metoda ustawia w nim flagę archiwizacji,
     * wykluczając go z bieżących operacji, ale zachowując w historii.
     * @param client Wskaźnik na klienta, który ma zostać zarchiwizowany.
     */
    void unregisterClient(ClientPtr client);

    /**
     * @brief Pobiera klienta na podstawie jego unikalnego identyfikatora.
     * @param personalID Unikalny identyfikator (np. PESEL).
     * @return ClientPtr Wskaźnik na znalezionego klienta lub nullptr, jeśli nie istnieje.
     */
    ClientPtr getClient(const std::string& personalID) const;

    /**
     * @brief Wyszukuje aktywnych (niezarchiwizowanych) klientów spełniających podany warunek.
     * @param predicate Wyrażenie lambda określające warunek wyszukiwania.
     * @return std::vector<ClientPtr> Lista wskaźników na klientów spełniających warunek.
     */
    std::vector<ClientPtr> findClients(ClientPredicate predicate) const;

    /**
     * @brief Zwraca listę wszystkich aktywnych (niezarchiwizowanych) klientów w systemie.
     * @return std::vector<ClientPtr> Wektor ze wskaźnikami na wszystkich aktywnych klientów.
     */
    std::vector<ClientPtr> findAllClients() const;
};

#endif