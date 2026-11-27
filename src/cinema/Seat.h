#pragma once 

class Seat{
    int row_;
    int number_;

public:

    Seat(int row, int number);

    int getRow() const;
    int getNumber() const;

    ~Seat();

};