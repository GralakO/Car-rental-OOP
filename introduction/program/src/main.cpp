#include <iostream>
#include "model/Client.h"

int main() {
    std::cout << "--- Poczatek programu ---" << std::endl;

    std::cout << "\nTworze klienta jako zmienna lokalna (na stosie):" << std::endl;
    Client localClient;

    std::cout << "\nTworze klienta dynamicznie (na stercie przy uzyciu 'new'):" << std::endl;
    Client* dynamicClient = new Client();

    std::cout << "\n--- Koniec programu ---" << std::endl;
    return 0;
}