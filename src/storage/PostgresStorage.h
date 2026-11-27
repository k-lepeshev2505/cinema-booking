#pragma once

#include <memory>
#include <string>
#include <vector>
#include <libpq-fe.h>
#include "ICinemaStorage.h"

class PostgresStorage : public ICinemaStorage{
    std::unique_ptr<PGconn, decltype(&PQfinish)> connection_;

    void executeCommand(const char* sql);

public:
    explicit PostgresStorage(const std::string& connectionInfo);

    Hall createHall(const std::string& name, int rowCount, int seatsPerRow) override;

    void deleteHall(int hallId) override;

    Hall getHall(int hallId) override;

    std::vector<Hall> getHalls() override;

    Session createSession(const std::string& filmTitle, int hallId, const DateTime& startsAt, const DateTime& endsAt) override;

    void deleteSession(int sessionId) override;

    Session getSession(int sessionId) override;

    std::vector<Session> getSessions(const SessionFilter& filter) override;

    Ticket createTicket(int sessionId, const Seat& seat) override;

    Ticket getTicket(int ticketId) override;
    std::vector<Ticket> getTickets(int sessionId, const TicketFilter& filter) override;

    Ticket sellTicket(int ticketId) override;
    Ticket cancelTicket(int ticketId) override;

    ~PostgresStorage() override = default;
};