#include "Seat.h"
#include <stdexcept>

Seat::Seat(int row, int number): row_(row), number_(number){
    if(row <= 0)
        throw std::invalid_argument("Row number must be positive");
    if(number <= 0)
        throw std::invalid_argument("Seat number must be positive");
}

int Seat::getRow() const{
    return row_;
}

int Seat::getNumber() const{
    return number_;
}

Seat::~Seat() = default;