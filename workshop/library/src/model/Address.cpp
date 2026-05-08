//
// Created by brudson on 3/23/26.
//

#include "model/Address.h"
#include <iostream>

Address::Address(const std::string& Town, const std::string& Street, const std::string& Number)
    : Town(Town), Street(Street), Number(Number) {
}

Address::~Address() {
}

std::string Address::getInfo() const {
    return "Miasto: " + Town + ", Ulica: " + Street + ", Nr ulicy: " + Number;
}

const std::string& Address::getTown() const { return Town; }
const std::string& Address::getStreet() const { return Street; }
const std::string& Address::getNumber() const { return Number; }

