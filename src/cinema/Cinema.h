#pragma once

#include <vector>
#include <string>
#include "Hall.h"
#include "Session.h"
#include "SessionFilter.h"
#include "Ticket.h"
#include "TicketFilter.h"
#include "ICinemaStorage.h"

class Cinema{
    ICinemaStorage& storage_;
public:
    explicit Cinema(ICinemaStorage& storage);

    Hall addHall(const std::string& name, int rowCount, int seatsPerRow);

    void deleteHall(int hallId);

    Hall getHall(int hallId) const;

    std::vector<Hall> getHalls() const;

    Session addSession(const std::string& filmTitle, int hallId, const DateTime& startsAt, const DateTime& endsAt);

    void deleteSession(int sessionId);

    Session getSession(int sessionId) const;

    std::vector<Session> getSessions(const SessionFilter& filter = {}) const;

    Ticket reserveSeat(int sessionId, const Seat& seat);

    Ticket getTicket(int ticketId) const;

    std::vector<Ticket> getTickets(int sessionId, const TicketFilter& filter = {}) const;

    Ticket sellTicket(int ticketId);

    Ticket cancelTicket(int ticketId);

    ~Cinema();
};