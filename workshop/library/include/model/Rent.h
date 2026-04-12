#ifndef RENT_H
#define RENT_H

#include <string>
#include <boost/date_time.hpp>

class Client;
class Vehicle;

namespace pt = boost::posix_time;

class Rent {
private:
    int id;
    Client* client;
    Vehicle* vehicle;
    pt::ptime beginTime;
    pt::ptime endTime;
    int rentCost;

public:
    Rent(int id, Client* client, Vehicle* vehicle, pt::ptime beginTime = pt::not_a_date_time);
    ~Rent();

    std::string getInfo() const;

    int getId() const;
    Client* getClient() const;
    Vehicle* getVehicle() const;

    pt::ptime getBeginTime() const;
    pt::ptime getEndTime() const;
    
    int getRentDays() const;
    int getRentCost() const;

    void endRent(pt::ptime endTime = pt::not_a_date_time);
};

#endif