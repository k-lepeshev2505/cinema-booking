#pragma once 

#include <string>
#include <vector>
#include "Hall.h"
#include "Session.h"
#include "SessionFilter.h"
#include "Ticket.h"
#include "TicketFilter.h"

class ICinemaStorage{
    public:
        virtual ~ICinemaStorage() = default;

        virtual Hall createHall(
            const std::string& name,
            int rowCount,
            int seatsPerRow
        ) = 0;

        virtual void deleteHall(int hallId) = 0;

        virtual Hall getHall(int hallId) = 0;
        virtual std::vector<Hall> getHalls() = 0;

        virtual Session createSession(
            const std::string& filmTitle,
            int hallId,
            const DateTime& startsAt,
            const DateTime& endsAt
        ) = 0;

        virtual void deleteSession(int sessionId) = 0;

        virtual Session getSession(int sessionId) = 0;
        virtual std::vector<Session> getSessions(const SessionFilter& filter) = 0;

        virtual Ticket createTicket(int sessionId, const Seat& seat) = 0;

        virtual Ticket getTicket(int ticketId) = 0;
        virtual std::vector<Ticket> getTickets(int sessionId, const TicketFilter& filter) = 0;
        virtual Ticket sellTicket(int ticketId) = 0;
        virtual Ticket cancelTicket(int ticketId) = 0;
};