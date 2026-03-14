#include <iostream>
#include "model/Client.h"

int main() {
    std::cout << "--- Poczatek programu ---" << std::endl;

    std::cout << "\nTworze klienta jako zmienna lokalna (na stosie):" << std::endl;
    Client localClient;
    // Wywołanie za pomocą kropki
    std::cout << localClient.getInfo() << std::endl;

    std::cout << "\nTworze klienta dynamicznie (na stercie przy uzyciu 'new'):" << std::endl;
    Client* dynamicClient = new Client();

    // Wywołanie za pomocą strzałki dla wskaźnika
    std::cout << dynamicClient->getInfo() << std::endl;

    std::cout << "\n--- Koniec programu ---" << std::endl;
    return 0;
}