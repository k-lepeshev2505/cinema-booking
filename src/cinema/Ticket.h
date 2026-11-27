#pragma once

#include "Seat.h"

enum class TicketStatus{Reserved, Sold, Cancelled};

class Ticket{
    int id_;
    int sessionId_;
    Seat seat_;
    TicketStatus status_ = TicketStatus::Reserved;

public:
    Ticket(
        int id, 
        int sessionId, 
        const Seat& seat, 
        TicketStatus status = TicketStatus::Reserved
    );

    int getId() const;

    int getSessionId() const;

    Seat getSeat() const;

    TicketStatus getStatus() const;

    void sell();

    void cancel();

    ~Ticket();
};