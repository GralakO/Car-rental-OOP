#include "managers/ClientManager.h"

ClientManager::ClientManager() {
    clientRepository = std::make_shared<ClientRepository>();
}

ClientManager::~ClientManager() {}

ClientPtr ClientManager::getClient(const std::string& personalID) const {
    return clientRepository->findByPersonalId(personalID);
}

ClientPtr ClientManager::registerClient(const std::string& firstName, const std::string& lastName, const std::string& personalID, AddressPtr address, ClientTypePtr clientType) {
    ClientPtr existingClient = getClient(personalID);
    if (existingClient != nullptr) {
        return existingClient;
    }

    ClientPtr newClient = std::make_shared<Client>(firstName, lastName, personalID, address, clientType);
    clientRepository->add(newClient);
    return newClient;
}

void ClientManager::unregisterClient(ClientPtr client) {
    if (client != nullptr) {
        if (getClient(client->getPersonalID()) != nullptr) {
            client->setArchive(true);
        }
    }
}

std::vector<ClientPtr> ClientManager::findClients(ClientPredicate predicate) const {
    return clientRepository->findBy([predicate](ClientPtr c) {
        return predicate(c) && !c->isArchive();
    });
}

std::vector<ClientPtr> ClientManager::findAllClients() const {
    return findClients([](ClientPtr) {
        return true; 
    });
}