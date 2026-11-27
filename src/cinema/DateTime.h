#pragma once

#include <string>

class DateTime{
    int dtyear_;
    int dtmonth_;
    int dtday_;
    int dthour_;
    int dtminute_;

public:
    DateTime(int year, int month, int day, int hour, int minute);

    int getYear() const;

    int getMonth() const;

    int getDay() const;

    int getHour() const;

    int getMinute() const;

    std::string getTime() const;

    std::string getDate() const;

    std::string getDateTime() const;

    static DateTime fromString(const std::string& text);

    bool operator<(const DateTime& b) const;
    
    ~DateTime();
};