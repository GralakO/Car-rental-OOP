/**
 *@file main.cpp
 *@brief glowny plik programu
*/
#include <iostream>
#include "model/Client.h"

int main() {
    Client* client = new Client("Oskar", "Gralak", "90101012345");

    std::cout << "------Przed zmiana------\n" << client->getInfo() << std::endl;

    // testowanie setterow
    client->setFirstName("Gustavo");
    client->setLastName(""); // test pustego miejsca , tj. czy zmieni na nic

    std::cout << "-----Po zmianach-----" << std::endl;
    std::cout << "Imie: " << client->getFirstName() << std::endl;
    std::cout << "Nazwisko: " << client->getLastName() << std::endl;

    delete client;
    return 0;
}