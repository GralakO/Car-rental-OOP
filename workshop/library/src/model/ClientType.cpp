#include "model/ClientType.h"

ClientType::~ClientType() {}



int Default::getMaxVehicles() const { return 1; }
double Default::applyDiscount(double) const { return 0.0; }
std::string Default::getInfo() const { return "Default"; }

//bronzik
int Bronze::getMaxVehicles() const {
return 2;
}
double Bronze::applyDiscount(double) const {
return 3.0;
}
std::string Bronze::getInfo() const {
return "Bronze";
}

//sreberko
int Silver::getMaxVehicles() const {
return 3;
}
double Silver::applyDiscount(double) const {
return 6.0;
}
std::string Silver::getInfo() const {
return "Silver";
}

//zlotko
int Gold::getMaxVehicles() const {
return 4;
}
double Gold::applyDiscount(double price) const {
return price * 0.05;
}
std::string Gold::getInfo() const {
return "Gold";
}

//platynka
int Platinum::getMaxVehicles() const {
return 5;
}
double Platinum::applyDiscount(double price) const {
return price * 0.10;
}
std::string Platinum::getInfo() const {
return "Platinum";
}

//diamencik
int Diamond::getMaxVehicles() const {
return 10;
}
double Diamond::applyDiscount(double price) const {
if (price <= 125.0) return price * 0.10;
if (price <= 250.0) return price * 0.20;
if (price <= 500.0) return price * 0.30;
return price * 0.40;
}
std::string Diamond::getInfo() const {
return "Diamond";
}