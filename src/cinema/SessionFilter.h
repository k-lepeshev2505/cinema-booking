#pragma once

#include <optional>
#include <string>
#include "DateTime.h"

struct SessionFilter{
    std::optional<int> hallId;
    std::optional<DateTime> startsOn;
    std::optional<std::string> filmTitle;
};