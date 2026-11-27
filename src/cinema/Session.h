#pragma once

#include <string>
#include "DateTime.h"

class Session{
    int id_;
    std::string filmTitle_;
    int hallId_;
    DateTime startsAt_;
    DateTime endsAt_;

public:
    Session(int id, std::string filmTitle, int hallId, const DateTime& startsAt, const DateTime& endsAt);

    int getId() const;

    std::string getFilmTitle() const;

    int getHallId() const;

    DateTime getStartsAt() const;

    DateTime getEndsAt() const;

    ~Session();
};