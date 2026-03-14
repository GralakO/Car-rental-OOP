#include <iostream>
#include "model/Client.h"

int main() {
    std::cout << "--- Poczatek programu ---" << std::endl;

    std::cout << "\nTworze klienta jako zmienna lokalna:" << std::endl;

    Client localClient("Oskar", "Gralak", "90101012345");

    std::cout << "\nTworze klienta dynamicznie:" << std::endl;

    Client* dynamicClient = new Client("Jan", "Kowalski", "85022098765");

    std::cout << "\n--- Koniec programu ---" << std::endl;

    delete dynamicClient;

    return 0;
}