/**
 *@file main.cpp
 *@brief glowny plik programu
*/
#include <iostream>
#include "model/Client.h"
#include "model/Address.h"

int main() {
    Address* adr1 = new Address("Lodz","Widzew","20");
    Client* client = new Client("Oskar", "Gralak", "90101012345",adr1);

    std::cout << "------Przed zmiana------\n" << client->getInfo() << std::endl;

    // testowanie setterow
    client->setFirstName("Gustavo");
    client->setLastName(""); // test pustego miejsca , tj. czy zmieni na nic

    std::cout << "-----Po zmianach-----" << std::endl;
    std::cout << "Imie: " << client->getFirstName() << std::endl;
    std::cout << "Nazwisko: " << client->getLastName() << std::endl;


    delete client;
	delete adr1;
    return 0;
}