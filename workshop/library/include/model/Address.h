//
// Created by brudson on 3/23/26.
//

#ifndef ADDRESS_H
#define ADDRESS_H
#include <string>

class Address {
private:
    std::string Town;
    std::string Street;
    std::string Number;
    Address();
public:
Address(const std::string& Town,const std::string& Street,const std::string& Number);
    ~Address();
    std::string getInfo() const;
	
    const std::string& getTown() const;
    const std::string& getStreet() const;
    const std::string& getNumber() const;
	
};
#endif //ADDRESS_H