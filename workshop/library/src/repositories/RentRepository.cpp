#include "repositories/RentRepository.h"
#include "model/Rent.h"
#include <algorithm>
#include <sstream>


namespace {
    bool trueRentPredicate(RentPtr) {
        return true;
    }
}

RentRepository::~RentRepository() {
    for (auto rent : rents) {
        delete rent;
    }
    rents.clear();
}

RentPtr RentRepository::get(int index) const {
    if (index < 0 || index >= static_cast<int>(rents.size())) {
        return nullptr;
    }
    return rents[index];
}

void RentRepository::add(RentPtr rent) {
    if (rent != nullptr) {
        rents.push_back(rent);
    }
}

void RentRepository::remove(RentPtr rent) {
    if (rent != nullptr) {
        auto it = std::find(rents.begin(), rents.end(), rent);
        if (it != rents.end()) {
            delete *it;
        }
        rents.erase(std::remove(rents.begin(), rents.end(), rent), rents.end());
    }
}

std::string RentRepository::report() const {
    std::stringstream ss;
    for (auto rent : rents) {
        ss << rent->getInfo() << "\n";
    }
    return ss.str();
}

int RentRepository::size() const {
    return rents.size();
}

std::vector<RentPtr> RentRepository::findBy(RentPredicate predicate) const {
    std::vector<RentPtr> found;
    for (auto rent : rents) {
        if (rent != nullptr && predicate(rent)) {
            found.push_back(rent);
        }
    }
    return found;
}

std::vector<RentPtr> RentRepository::findAll() const {
    return findBy(trueRentPredicate);
}
