#ifndef CLIENTMANAGER_H
#define CLIENTMANAGER_H

#include <memory>
#include <string>
#include <vector>
#include "repositories/ClientRepository.h"
#include "model/Client.h"
#include "typedefs.h"

class ClientManager {
private:
    std::shared_ptr<ClientRepository> clientRepository;

public:
    ClientManager();
    ~ClientManager();

    ClientPtr registerClient(const std::string& firstName, const std::string& lastName, const std::string& personalID, AddressPtr address, ClientTypePtr clientType = nullptr);

    void unregisterClient(ClientPtr client);

    ClientPtr getClient(const std::string& personalID) const;

    std::vector<ClientPtr> findClients(ClientPredicate predicate) const;

    std::vector<ClientPtr> findAllClients() const;
};

#endif