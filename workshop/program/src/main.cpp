#include <iostream>
#include "repositories/StorageContainer.h"
#include "model/Rent.h"
#include "model/Client.h"

int main() {
    StorageContainer container;

    std::cout << "--- RAPORT POCZĄTKOWY ---\n";
    std::cout << container.getClientRepository()->report() << "\n";
    std::cout << container.getVehicleRepository()->report() << "\n";
    std::cout << container.getRentRepository()->report() << "\n";

    // Wyciągamy obiekty zeby zrobic nowe wypozyczenie
    ClientPtr c2 = container.getClientRepository()->get(1);
    VehiclePtr v2 = container.getVehicleRepository()->get(1);

    // Dodajemy nowe wypożyczenie
    if (c2 != nullptr && v2 != nullptr) {
        RentPtr r2 = std::make_shared<Rent>(2, c2, v2, boost::posix_time::second_clock::local_time());

        c2->addRent(r2);

        container.getRentRepository()->add(r2);
    }

    std::cout << "--- RAPORT PO DODANIU WYPOŻYCZENIA ---\n";
    std::cout << container.getClientRepository()->report() << "\n";
    std::cout << container.getVehicleRepository()->report() << "\n";
    std::cout << container.getRentRepository()->report() << "\n";

    return 0;
}
