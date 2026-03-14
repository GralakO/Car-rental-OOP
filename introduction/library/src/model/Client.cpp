#include "model/Client.h"
#include <iostream>
using namespace std;

Client::Client() {
    cout<<"wywolano konstruktor obiektu client"<<endl;
}
Client::~Client() {
    cout<<"Wywolano destruktor obiektu client"<<endl;
}

string Client::getInfo() {
    return "Client: " + firstName + " " + lastName + " " + personalID;
}