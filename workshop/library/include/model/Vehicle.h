#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>


/**
*@class vehicle
*@brief Klasa reprezentujaca pojazd
*/
class Vehicle{
private:
	std::string plateNumber;
	int basePrice;
	bool rented = false;
public:
	/**
	*@brief kontstruktor pojazdu.
	*jesli plateNumber(rejestracja) jest pusty, to ustawiamy 123456, jesli baseprice < 0, ustawia 0
	*/
	Vehicle(const std::string& plateNumber, int basePrice);
	~Vehicle();
	
	std::string getInfo() const;
	
	const std::string& getPlateNumber() const;
	void setPlateNumber(const std::string& plateNumber);
	
	int getBasePrice() const;
	void setBasePrice(int basePrice);
	
	bool isRented() const;
	void setRented(bool rented);
	};

#endif