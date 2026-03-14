//
// Created by brudson on 3/14/26.
//

#ifndef CLIENT_H
#define CLIENT_H
#include <string>

class Client {
private:
    std::string firstName;
    std::string lastName;
    std::string personalID;

    Client();

public:
    Client(std::string firstName, std::string lastName, std::string personalID);

    ~Client();

    std::string getInfo();
};

#endif //CLIENT_H