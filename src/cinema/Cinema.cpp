#include <Cinema.h>

Cinema::Cinema(ICinemaStorage& storage)
    : storage_(storage){}

Hall Cinema::getHall(int hallId) const{
    return storage_.getHall(hallId);
}

std::vector<Hall> Cinema::getHalls() const{
    return storage_.getHalls();
}

Hall Cinema::addHall(const std::string& name, int rowCount, int seatsPerRow){
    return storage_.createHall(name, rowCount, seatsPerRow);
}

void Cinema::deleteHall(int hallId){
    storage_.deleteHall(hallId);
}

Session Cinema::addSession(const std::string& filmTitle, int hallId, const DateTime& startsAt, const DateTime& endsAt){
    return storage_.createSession(filmTitle, hallId, startsAt, endsAt);
}

void Cinema::deleteSession(int sessionId){
    storage_.deleteSession(sessionId);
}

Session Cinema::getSession(int sessionId) const{
    return storage_.getSession(sessionId);
}

std::vector<Session> Cinema::getSessions(const SessionFilter& filter) const{
    return storage_.getSessions(filter);
}

Ticket Cinema::reserveSeat(int sessionId, const Seat& seat){
    return storage_.createTicket(sessionId, seat);
}

Ticket Cinema::getTicket(int ticketId) const{
    return storage_.getTicket(ticketId);
}

std::vector<Ticket> Cinema::getTickets(int sessionId, const TicketFilter& filter) const{
    return storage_.getTickets(sessionId, filter);
}

Ticket Cinema::sellTicket(int ticketId){
    return storage_.sellTicket(ticketId);
}

Ticket Cinema::cancelTicket(int ticketId){
    return storage_.cancelTicket(ticketId);
}

Cinema::~Cinema() = default;


