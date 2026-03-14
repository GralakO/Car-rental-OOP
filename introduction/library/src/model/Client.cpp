#include "model/Client.h"
#include <iostream>

using namespace std;


Client::Client() {
    cout << "Wywolano prywatny konstruktor bezparametrowy" << endl;
}


Client::Client(std::string firstName, std::string lastName, std::string personalID)
    : firstName(firstName), lastName(lastName), personalID(personalID) {

    cout << "Wywolano konstruktor parametrowy dla: " << getInfo() << endl;
}

Client::~Client() {
    cout << "Wywolano destruktor dla: " << getInfo() << endl;
}

std::string Client::getInfo() {
    return "Client: " + firstName + " " + lastName + " " + personalID;
}