/**
 * @file main.cpp
 * @brief Główny plik prezentujący działanie systemu
 */
#include <iostream>
#include "model/Client.h"
#include "model/Address.h"
#include "model/Vehicle.h"
#include "model/Rent.h"

using namespace std;

int main() {
    cout << "========= SYSTEM WYPOZYCZALNI POJAZDOW =========" << endl;

    Address* adr1 = new Address("Lodz", "Politechniki", "1");
    Client* oskar = new Client("Oskar", "Gralak", "90101012345", adr1);

    Vehicle* v1 = new Vehicle("EL-12345", 100);
    Vehicle* v2 = new Vehicle("", -50);

    cout << "\n--- Stan poczatkowy pojazdow ---" << endl;
    cout << v1->getInfo() << endl;
    cout << v2->getInfo() << " (Autopoprawka: cena 0, rejestracja 123456)" << endl;


    cout << "\n--- Sprawdzenie statusu przed Rent ---" << endl;
    cout << "Czy " << v1->getPlateNumber() << " jest wypozyczony? " << (v1->isRented() ? "TAK" : "NIE") << endl;
    cout << "Liczba aktualnych wypozyczen Oskara: " << oskar->getCurrentRents().size() << endl;


    cout << "\n>>> Tworzenie wypozyczenia (Rent ID: 101) <<<" << endl;
    Rent* rent1 = new Rent(101, oskar, v1);

  
    cout << "\n--- Stan po stworzeniu obiektu Rent ---" << endl;
    cout << "Czy " << v1->getPlateNumber() << " jest teraz wypozyczony? " << (v1->isRented() ? "TAK" : "NIE") << endl;
    cout << "Liczba wypozyczen u Klienta: " << oskar->getCurrentRents().size() << endl;

    cout << "\n--- Prezentacja danych (getInfo vs getFullInfo) ---" << endl;
    
    cout << "[Rent getInfo]: " << rent1->getInfo() << endl; 

    cout << "\n[Client getFullInfo - pelny raport]:" << endl;
    cout << oskar->getFullInfo() << endl;

    cout << "\n========= KONIEC PREZENTACJI - CZYSZCZENIE PAMIECI =========" << endl;
    delete rent1;
    delete v1;
    delete v2;
    delete oskar;
    delete adr1;

    return 0;
}