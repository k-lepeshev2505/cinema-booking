#include "Hall.h"
#include <stdexcept>

Hall::Hall(int id, std::string name, int rowCount, int seatsPerRow)
    : id_(id), name_(name), rowCount_(rowCount), seatsPerRow_(seatsPerRow){
    if(id <= 0)
        throw std::invalid_argument("ID must be positive");
    if(name.empty())
        throw std::invalid_argument("Name must be non empty");
    if (name.find_first_not_of(" \t\r\n\f\v") == std::string::npos)
        throw std::invalid_argument("Hall name must contain non-whitespace characters");
    if(rowCount <= 0)
        throw std::invalid_argument("Row count must be positive");
    if(seatsPerRow <= 0)
        throw std::invalid_argument("Seats per Row count must be positive");

}

int Hall::getId() const{
    return id_;
}

std::string Hall::getName() const{
    return name_;
}

int Hall::getRowCount() const{
    return rowCount_;
}

int Hall::getSeatsPerRow() const{
    return seatsPerRow_;
}

bool Hall::contains(const Seat& seat) const{
    return seat.getRow() <= rowCount_ && seat.getNumber() <= seatsPerRow_;
}

Hall::~Hall() = default;

