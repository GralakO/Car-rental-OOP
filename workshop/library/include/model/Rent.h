#ifndef RENT_H
#define RENT_H

#include <string>

class Client;
class Vehicle;

class Rent {
private:
    int id;
    Client* client;
    Vehicle* vehicle;

public:
    Rent(int id, Client* client, Vehicle* vehicle);
    ~Rent();

    std::string getInfo() const;

    int getId() const;
    Client* getClient() const;
    Vehicle* getVehicle() const;
};

#endif