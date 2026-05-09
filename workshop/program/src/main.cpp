#include <iostream>
#include "LogicContainer.h"
#include "model/Client.h"
#include "model/Vehicle.h"
#include "model/Rent.h"
#include "model/Address.h"
#include "model/Bicycle.h"

int main() {
    std::cout << "--- LETS GET THIS GOING ---\n";
    LogicContainer app;

    ClientManager& cm = app.getClientManager();
    VehicleManager& vm = app.getVehicleManager();
    RentManager& rm = app.getRentManager();

    std::cout << "\n[1] Biezacy klienci w systemie: " << cm.findAllClients().size() << "\n";
    std::cout << "[1] Biezace pojazdy w systemie: " << vm.findAllVehicles().size() << "\n";

    std::cout << "\n--- DODAWANIE NOWYCH OBIEKTOW ---\n";
    AddressPtr addr3 = std::make_shared<Address>("Krakow", "Wawelska", "2");
    ClientPtr newClient = cm.registerClient("Piotr", "Zyla", "33333333333", addr3);
    VehiclePtr newBike = vm.registerBicycle("ROWER2", 60);
    std::cout << "Zarejestrowano klienta: " << newClient->getInfo() << "\n";

    std::cout << "\n--- WYPOZYCZANIE POJAZDU ---\n";
    RentPtr rent1 = rm.rentVehicle(newClient, newBike);
    if (rent1) {
        std::cout << "JUPI!!! Pojazd wypozyczony. Aktualna liczba wypozyczen biezacych: " << rm.findAllRents().size() << "\n";
    }

    std::cout << "\n--- WYSZUKIWANIE WYPOZYCZEN (TYLKO ROWERY) ---\n";
    auto bikeRents = rm.findRents([](RentPtr r) {
        return std::dynamic_pointer_cast<Bicycle>(r->getVehicle()) != nullptr;
    });
    std::cout << "Ile wypozyczen rowerow zostalo znalezionych: " << bikeRents.size() << "\n";

    std::cout << "\n--- ZWROT POJAZDU I ZMIANA STANU KLIENTA ---\n";
    ClientPtr jan = cm.getClient("11111111111");
    VehiclePtr janBike = vm.getVehicle("ROWER1");

    std::cout << "Przed zwrotem - max pojazdow Jana: " << jan->getMaxVehicles() << "\n";

    rm.returnVehicle(janBike);

    std::cout << "Pojazd zwrocony.\n";
    std::cout << "Po zwrocie - max pojazdow Jana: " << jan->getMaxVehicles()<<"\n";
    std::cout << "Bilans kosztow Jana: " << rm.checkClientRentBalance(jan) << " zl\n";

    std::cout << "\n--- TO JUZ JEST KONIEC ---\n";
    return 0;
}