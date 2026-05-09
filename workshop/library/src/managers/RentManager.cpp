#include "managers/RentManager.h"
#include "model/ClientType.h"

RentManager::RentManager() : nextRentId(1) {
    currentRents = std::make_shared<RentRepository>();
    archiveRents = std::make_shared<RentRepository>();
}

RentManager::~RentManager() {}

std::vector<RentPtr> RentManager::getClientRents(ClientPtr client) const {
    return currentRents->findBy([client](RentPtr r) {
        return r->getClient() == client;
    });
}

RentPtr RentManager::getVehicleRent(VehiclePtr vehicle) const {
    std::vector<RentPtr> results = currentRents->findBy([vehicle](RentPtr r) {
        return r->getVehicle() == vehicle;
    });
    if (!results.empty()) return results[0];
    return nullptr;
}

std::vector<RentPtr> RentManager::findRents(RentPredicate predicate) const {
    return currentRents->findBy(predicate);
}

std::vector<RentPtr> RentManager::findAllRents() const {
    return currentRents->findAll();
}

double RentManager::checkClientRentBalance(ClientPtr client) const {
    double balance = 0.0;
    auto history = archiveRents->findBy([client](RentPtr r) {
        return r->getClient() == client;
    });

    for (auto rent : history) {
        balance += rent->getRentCost();
    }
    return balance;
}

RentPtr RentManager::rentVehicle(ClientPtr client, VehiclePtr vehicle, pt::ptime beginTime) {
    if (client->isArchive() || vehicle->isArchive()) {
        return nullptr;
    }

    if (getVehicleRent(vehicle) != nullptr) {
        return nullptr;
    }

    if (getClientRents(client).size() >= static_cast<size_t>(client->getMaxVehicles())) {
        return nullptr;
    }

    RentPtr newRent = std::make_shared<Rent>(nextRentId++, client, vehicle, beginTime);
    currentRents->add(newRent);
    return newRent;
}

void RentManager::returnVehicle(VehiclePtr vehicle, pt::ptime endTime) {
    RentPtr rent = getVehicleRent(vehicle);
    if (rent != nullptr) {
        rent->endRent(endTime);

        currentRents->remove(rent);
        archiveRents->add(rent);

        changeClientType(rent->getClient());
    }
}

void RentManager::changeClientType(ClientPtr client) const {
    double balance = checkClientRentBalance(client);

    if (balance >= 1600.0) {
        client->setClientType(std::make_shared<Diamond>());
    } else if (balance >= 800.0) {
        client->setClientType(std::make_shared<Platinum>());
    } else if (balance >= 400.0) {
        client->setClientType(std::make_shared<Gold>());
    } else if (balance >= 200.0) {
        client->setClientType(std::make_shared<Silver>());
    } else if (balance >= 100.0) {
        client->setClientType(std::make_shared<Bronze>());
    } else {
        client->setClientType(nullptr); // Default
    }
}