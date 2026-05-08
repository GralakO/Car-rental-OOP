#ifndef RENTREPOSITORY_H
#define RENTREPOSITORY_H

#include <vector>
#include <string>
#include "typedefs.h"

class RentRepository {
private:
    std::vector<RentPtr> rents;

public:
    ~RentRepository();

    RentPtr get(int index) const;
    void add(RentPtr rent);
    void remove(RentPtr rent);
    std::string report() const;
    int size() const;

    std::vector<RentPtr> findBy(RentPredicate predicate) const;
    std::vector<RentPtr> findAll() const;
};

#endif
