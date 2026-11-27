#include "DateTime.h"
#include <stdexcept>
#include <sstream>
#include <iomanip>

DateTime::DateTime(int year, int month, int day, int hour, int minute)
    : dtyear_(year), dtmonth_(month), dtday_(day), dthour_(hour), dtminute_(minute){

    bool isLeapYear = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    bool isShortMonth = month == 4 || month == 6 || month == 9 || month == 11;
    int daysInMonth = 31;
    
    if(isShortMonth)
        daysInMonth = 30;
    else if(month == 2){
        if(isLeapYear)
            daysInMonth = 29;
        else
            daysInMonth = 28;
    }

    if(year < 1 || year > 9999)
        throw std::invalid_argument("Invalid year value");
    if(month < 1 || month > 12)
        throw std::invalid_argument("Invalid month value");
    if(day < 1 || day > daysInMonth)
        throw std::invalid_argument("Invalid day value");
    if(hour < 0 || hour > 23)
        throw std::invalid_argument("Invalid hour value");
    if(minute < 0 || minute > 59)
        throw std::invalid_argument("Invalid minute value");
}

int DateTime::getYear() const{
    return dtyear_;
}

int DateTime::getMonth() const{
    return dtmonth_;
}

int DateTime::getDay() const{
    return dtday_;
}

int DateTime::getHour() const{
    return dthour_;
}

int DateTime::getMinute() const{
    return dtminute_;
}

std::string DateTime::getTime() const{
    std::ostringstream out;

    out << std::setfill('0') 
    << std::setw(2) << dthour_ 
    << ":"
    << std::setw(2) << dtminute_;

    return out.str();
}

std::string DateTime::getDate() const{
    std::ostringstream out;

    out << std::setfill('0') 
        << std::setw(4) << dtyear_
        << '-'
        << std::setw(2) << dtmonth_
        << '-'
        << std::setw(2) << dtday_;

    return out.str();
}

std::string DateTime::getDateTime() const{
    return getDate() + " " + getTime(); 
}

DateTime DateTime::fromString(const std::string& text){

    int dtLength = 16;

    if(text.length() != dtLength)
        throw std::invalid_argument("String must be 16 length");

    if(text[4] != '-' || text[7] != '-' || text[10] != ' ' || text[13] != ':')
        throw std::invalid_argument("Invalid time date format");

    for(int i=0; i < dtLength; i++){
        if(i == 4 || i == 7 || i == 10 || i == 13)
            continue;
        if(text[i] < '0' || text[i] > '9')
            throw std::invalid_argument("Time and date must be in digits");
    }

    int year = std::stoi(text.substr(0, 4));
    int month = std::stoi(text.substr(5, 2));
    int day = std::stoi(text.substr(8, 2));
    int hour = std::stoi(text.substr(11, 2));
    int minute = std::stoi(text.substr(14, 2));

    return DateTime(year, month, day, hour, minute);
}

bool DateTime::operator<(const DateTime& b) const{
    if(dtyear_ != b.dtyear_)
        return dtyear_ < b.dtyear_;
    if(dtmonth_ != b.dtmonth_)
        return dtmonth_ < b.dtmonth_;
    if(dtday_ != b.dtday_)
        return dtday_ < b.dtday_;
    if(dthour_ != b.dthour_)
        return dthour_ < b.dthour_;
    
    return dtminute_ < b.dtminute_;
}

DateTime::~DateTime() = default;