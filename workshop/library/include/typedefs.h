#ifndef TYPEDEFS_H
#define TYPEDEFS_H

#include <memory>
#include <functional>

class Address;
class Client;
class Rent;
class Vehicle;
class MotorVehicle;
class Bicycle;
class Moped;
class Car;
class ClientType;

typedef std::shared_ptr<Client> ClientPtr;
typedef std::shared_ptr<Address> AddressPtr;
typedef std::shared_ptr<Rent> RentPtr;
typedef std::shared_ptr<Vehicle> VehiclePtr;
typedef std::shared_ptr<MotorVehicle> MotorVehiclePtr;
typedef std::shared_ptr<Bicycle> BicyclePtr;
typedef std::shared_ptr<Moped> MopedPtr;
typedef std::shared_ptr<Car> CarPtr;
typedef std::shared_ptr<ClientType> ClientTypePtr;


typedef std::function<bool(ClientPtr)> ClientPredicate;
typedef std::function<bool(VehiclePtr)> VehiclePredicate;
typedef std::function<bool(RentPtr)> RentPredicate;


#endif
