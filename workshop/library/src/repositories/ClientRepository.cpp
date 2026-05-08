#include "repositories/ClientRepository.h"
#include "model/Client.h"
#include <algorithm>
#include <sstream>


namespace {
    bool trueClientPredicate(ClientPtr) {
        return true;
    }
}

ClientRepository::~ClientRepository() {
    for (auto client : clients) {
        delete client;
    }
    clients.clear();
}

ClientPtr ClientRepository::get(int index) const {
    if (index < 0 || index >= static_cast<int>(clients.size())) {
        return nullptr;
    }
    return clients[index];
}

void ClientRepository::add(ClientPtr client) {
    if (client != nullptr) {
        clients.push_back(client);
    }
}

void ClientRepository::remove(ClientPtr client) {
    if (client != nullptr) {
        auto it = std::find(clients.begin(), clients.end(), client);
        if (it != clients.end()) {
            delete *it;
        }
        clients.erase(std::remove(clients.begin(), clients.end(), client), clients.end());
    }
}

std::string ClientRepository::report() const {
    std::stringstream ss;
    for (auto client : clients) {
        ss << client->getInfo() << "\n";
    }
    return ss.str();
}

int ClientRepository::size() const {
    return clients.size();
}

std::vector<ClientPtr> ClientRepository::findBy(ClientPredicate predicate) const {
    std::vector<ClientPtr> found;
    for (auto client : clients) {
        if (client != nullptr && predicate(client)) {
            found.push_back(client);
        }
    }
    return found;
}

std::vector<ClientPtr> ClientRepository::findAll() const {
    return findBy(trueClientPredicate);
}
