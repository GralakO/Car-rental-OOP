#ifndef CLIENTREPOSITORY_H
#define CLIENTREPOSITORY_H

#include <vector>
#include <string>
#include "typedefs.h"

class ClientRepository {
private:
    std::vector<ClientPtr> clients;

public:
    ~ClientRepository();

    ClientPtr get(int index) const;
    void add(ClientPtr client);
    void remove(ClientPtr client);
    std::string report() const;
    int size() const;

    std::vector<ClientPtr> findBy(ClientPredicate predicate) const;
    std::vector<ClientPtr> findAll() const;
};

#endif
