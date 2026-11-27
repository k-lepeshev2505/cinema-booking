#pragma once

#include <string>
#include "Seat.h"

class Hall{
    int id_;
    std::string name_;
    int rowCount_;
    int seatsPerRow_;

public:

    Hall(int id, std::string name_, int rowCount, int seatsPerRow);

    int getId() const;

    std::string getName() const;

    int getRowCount() const;

    int getSeatsPerRow() const;

    bool contains(const Seat& seat) const;

    ~Hall();

};