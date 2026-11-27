#pragma once

#include <optional>
#include "Ticket.h"

struct TicketFilter{
    std::optional<TicketStatus> status;
};