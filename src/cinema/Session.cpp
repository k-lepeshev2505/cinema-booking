#include "Session.h"
#include <stdexcept>

Session::Session(int id, std::string filmTitle, int hallId, const DateTime& startsAt, const DateTime& endsAt)
    : id_(id), filmTitle_(filmTitle), hallId_(hallId), startsAt_(startsAt), endsAt_(endsAt){
       
    if(id <= 0)
        throw std::invalid_argument("ID must be positive");
    if (filmTitle.find_first_not_of(" \t\r\n\f\v") == std::string::npos)
        throw std::invalid_argument("Film title must contain non-whitespace characters");
    if(hallId <= 0)
        throw std::invalid_argument("Hall ID below or equal zero");
    if(!(startsAt < endsAt))
        throw std::invalid_argument("End time must be after start time");
    

}

int Session::getId() const{
    return id_;
}

std::string Session::getFilmTitle() const{
    return filmTitle_;
}

int Session::getHallId() const{
    return hallId_;
}

DateTime Session::getStartsAt() const{
    return startsAt_;
}

DateTime Session::getEndsAt() const{
    return endsAt_;
}

Session::~Session() = default;