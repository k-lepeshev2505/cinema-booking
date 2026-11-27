#include "Ticket.h"
#include <stdexcept>

Ticket::Ticket(int id, int sessionId, const Seat& seat, TicketStatus status) 
    : id_(id), sessionId_(sessionId), seat_(seat), status_(status){

    if(id <= 0)
        throw std::invalid_argument("ID must be positive");
    if(sessionId <= 0)
        throw std::invalid_argument("Session ID must be positive");
    
    if(status != TicketStatus::Reserved &&
        status != TicketStatus::Sold &&
        status != TicketStatus::Cancelled){
        throw std::invalid_argument("Invalid ticket status");
    }
}

int Ticket::getId() const{
    return id_;
}

int Ticket::getSessionId() const{
    return sessionId_;
}

Seat Ticket::getSeat() const{
    return seat_;
}

TicketStatus Ticket::getStatus() const{
    return status_;
}

void Ticket::sell(){
    if(status_ == TicketStatus::Reserved)
        status_ = TicketStatus::Sold;
    else
        throw std::logic_error("Sold/Cancelled ticket cannot be sold");
}

void Ticket::cancel(){
    if(status_ == TicketStatus::Reserved)
        status_ = TicketStatus::Cancelled;
    else
        throw std::logic_error("Sold/Cancelled ticket cannot be cancelled");
}

Ticket::~Ticket() = default;