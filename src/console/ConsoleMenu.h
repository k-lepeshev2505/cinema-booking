#pragma once

#include "Cinema.h"

class ConsoleMenu{
    Cinema& cinema_;

    void runHallsMenu();

    void addHall();

    void deleteHall();

    void showHallLayout();

    void showHalls();

    void runSessionsMenu();

    void addSession();

    void openSession();

    void deleteSession();

    void showSessions();

    void showSessionLayout(const Session& session, const Hall& hall);

    void runTicketsMenu();

    void openTicket();

    void showTickets();

    void showSessionTickets(int sessionId);

    void reserveSeat(int sessionId);
public:
    explicit ConsoleMenu(Cinema& cinema);

    void run();
};