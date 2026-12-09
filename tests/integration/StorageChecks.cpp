#include <cstddef>
#include <vector>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <stdexcept>
#include "TestDatabase.h"
#include "PostgresStorage.h"
#include "Cinema.h"

int main() {
    #ifdef _WIN32
        DWORD consoleMode = 0;

        if(GetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), &consoleMode) &&
           !SetConsoleOutputCP(CP_UTF8)){
            std::cerr << "Cannot set console output encoding\n";
            return 1;
        }
    #endif

    try{
        const char* connectionInfo = std::getenv("CINEMA_TEST_DB_CONNINFO");

        if(connectionInfo == nullptr || connectionInfo[0] == '\0'){
            throw std::runtime_error("CINEMA_TEST_DB_CONNINFO is not set. Specify a separate test database.");
        }

        prepareTestDatabase(connectionInfo);

        PostgresStorage storage{connectionInfo};

        Cinema cinema{storage};

        const Hall filterHall = cinema.addHall("Hall for filter checks", 3, 5);

        const Session filmA = cinema.addSession(
            "Film A",
            filterHall.getId(),
            DateTime{2026, 11, 20, 18, 0},
            DateTime{2026, 11, 20, 20, 0}
        );

        const Session filmB = cinema.addSession(
            "Film B",
            filterHall.getId(),
            DateTime{2026, 11, 20, 20, 0},
            DateTime{2026, 11, 20, 22, 0}
        );

        std::cout << "Test database preparation passed\n";

        const std::size_t countBefore = cinema.getHalls().size();
        bool rejected = false;

        try {
            cinema.addHall("Invalid hall", 0, 5);
        }
        catch (const std::runtime_error& error) {
            rejected = true;
            std::cout << "Expected rejection: " << error.what() << std::endl;
        }

        if (!rejected || cinema.getHalls().size() != countBefore) {
            throw std::runtime_error("Invalid hall check failed");
        }

        Hall added = cinema.addHall("Hall from C++", 4, 6);
        Hall loaded = cinema.getHall(added.getId());

        std::cout << "added and loaded hall: " << loaded.getId() << " | " << loaded.getName() << std::endl;

        for (const Hall& hall : cinema.getHalls()) {
            std::cout << hall.getId() << " | "
                      << hall.getName() << " | "
                      << hall.getRowCount() << " | "
                      << hall.getSeatsPerRow() << std::endl;
        }

        Session created = cinema.addSession(
            "Тестовый фильм",
            added.getId(),
            DateTime{2026, 11, 25, 18, 0},
            DateTime{2026, 11, 25, 20, 0}
        );

        Session loadedSession = cinema.getSession(created.getId());

        std::cout << "Created and loaded session: "
            << loadedSession.getId() << " | "
            << loadedSession.getFilmTitle() << " | "
            << loadedSession.getHallId() << " | "
            << loadedSession.getStartsAt().getDateTime() << " | "
            << loadedSession.getEndsAt().getDateTime() << std::endl;

        for(const Session& session : cinema.getSessions()){
            std::cout << session.getId() << " | "
                    << session.getFilmTitle() << " | "
                    << session.getHallId() << " | "
                    << session.getStartsAt().getDateTime() << " | "
                    << session.getEndsAt().getDateTime() << std::endl;
        }

        const std::size_t sessionsBefore = cinema.getSessions().size();
        bool conflictRejected = false;

        try{
            cinema.addSession(
                "Конфликтующий фильм",
                added.getId(),
                DateTime{2026, 11, 25, 19, 0},
                DateTime{2026, 11, 25, 21, 0}
            );
        }
        catch(const std::runtime_error& error){
            conflictRejected = true;
            std::cout << "Expected session rejection: " << error.what() << std::endl;
        }

        if(!conflictRejected || cinema.getSessions().size() != sessionsBefore){
            throw std::runtime_error("Session conflict check failed");
        }
        SessionFilter filter;
        filter.hallId = added.getId();

        const std::vector<Session> filteredSessions = cinema.getSessions(filter);

        std::cout << "Sessions in hall " << added.getId() << ":\n";

        for(const Session& session : filteredSessions){
            std::cout << session.getId() << " | "
                    << session.getFilmTitle() << " | "
                    << session.getHallId() << std::endl;
        }

        if(filteredSessions.size() != 1){
            throw std::runtime_error("Unexpected filtered session count");
        }

        if(filteredSessions.front().getId() != created.getId()){
            throw std::runtime_error("Hall filter returned wrong session");
        }

        SessionFilter dateFilter;
        dateFilter.startsOn = DateTime{2026, 11, 20, 12, 30};

        const std::vector<Session> sessionsByDate = cinema.getSessions(dateFilter);

        std::cout << "Sessions on 2026-11-20:\n";

        for(const Session& session : sessionsByDate){
            std::cout << session.getId() << " | "
                    << session.getFilmTitle() << " | "
                    << session.getStartsAt().getDateTime() << std::endl;

            if(session.getStartsAt().getDate() != "2026-11-20"){
                throw std::runtime_error("Date filter returned wrong session");
            }
        }

        if(sessionsByDate.size() != 2){
            throw std::runtime_error("Unexpected date filter count");
        }

        if(sessionsByDate.front().getId() != filmA.getId() || sessionsByDate.back().getId() != filmB.getId()){
            throw std::runtime_error("Date filter returned wrong sessions or order");
        }

        SessionFilter combinedFilter;
        combinedFilter.hallId = added.getId();
        combinedFilter.startsOn = DateTime{2026, 11, 25, 0, 0};

        const std::vector<Session> combinedSessions = cinema.getSessions(combinedFilter);

        if(combinedSessions.size() != 1){
            throw std::runtime_error("Unexpected combined filter count");
        }

        if(combinedSessions.front().getId() != created.getId()){
            throw std::runtime_error("Combined filter returned wrong session");
        }

        std::cout << "Combined filter passed\n";

        SessionFilter titleFilter;
        titleFilter.filmTitle = "fIlM a";

        const std::vector<Session> sessionsByTitle = cinema.getSessions(titleFilter);

        if(sessionsByTitle.size() != 1){
            throw std::runtime_error("Unexpected title filter count");
        }

        if(sessionsByTitle.front().getId() != filmA.getId() || sessionsByTitle.front().getFilmTitle() != "Film A"){
            throw std::runtime_error("Title filter returned wrong session");
        }

        std::cout << "Title filter passed\n";

        SessionFilter allFilters;
        allFilters.hallId = added.getId();
        allFilters.startsOn = DateTime{2026, 11, 25, 12, 30};
        allFilters.filmTitle = "СТОВЫЙ";

        const std::vector<Session> matchingSessions = cinema.getSessions(allFilters);

        if(matchingSessions.size() != 1){
            throw std::runtime_error("Unexpected all filters count");
        }

        if(matchingSessions.front().getId() != created.getId()){
            throw std::runtime_error("All filters returned wrong session");
        }

        std::cout << "All filters passed\n";

        SessionFilter missingTitleFilter;
        missingTitleFilter.filmTitle = "Фильм_которого_точно_нет_12345";

        if(!cinema.getSessions(missingTitleFilter).empty()){
            throw std::runtime_error("Expected empty search result");
        }

        std::cout << "Empty search result check passed\n";

        Ticket createdTicket = cinema.reserveSeat(created.getId(), Seat{1, 1});

        Ticket loadedTicket = cinema.getTicket(createdTicket.getId());

        if(loadedTicket.getId() != createdTicket.getId() ||
            loadedTicket.getSessionId() != created.getId() ||
            loadedTicket.getSeat().getRow() != 1 ||
            loadedTicket.getSeat().getNumber() != 1 ||
            loadedTicket.getStatus() != TicketStatus::Reserved){
            throw std::runtime_error("Created ticket check failed");
        }

        std::cout << "Created and loaded ticket: " << loadedTicket.getId() << " | session " << loadedTicket.getSessionId() << std::endl;

        const std::vector<Ticket> tickets = cinema.getTickets(created.getId());

        if(tickets.size() != 1){
            throw std::runtime_error("Unexpected ticket count");
        }

        if(tickets.front().getId() != createdTicket.getId()){
            throw std::runtime_error("Ticket list returned wrong ticket");
        }

        std::cout << "Ticket list check passed\n";

        TicketFilter reservedFilter;
        reservedFilter.status = TicketStatus::Reserved;

        const std::vector<Ticket> reservedTickets = cinema.getTickets(created.getId(), reservedFilter);

        if(reservedTickets.size() != 1){
            throw std::runtime_error("Unexpected reserved ticket count");
        }

        if(reservedTickets.front().getId() != createdTicket.getId()){
            throw std::runtime_error("Reserved filter returned wrong ticket");
        }

        TicketFilter soldFilter;
        soldFilter.status = TicketStatus::Sold;

        if(!cinema.getTickets(created.getId(), soldFilter).empty()){
            throw std::runtime_error("Expected no sold tickets");
        }

        std::cout << "Ticket status filter checks passed\n";

        const std::size_t ticketsBefore = cinema.getTickets(created.getId()).size();

        bool occupiedSeatRejected = false;

        try{
            cinema.reserveSeat(created.getId(), Seat{1, 1});
        }
        catch(const std::runtime_error& error){
            occupiedSeatRejected = true;
            std::cout << "Expected occupied seat rejection: " << error.what() << std::endl;
        }

        if(!occupiedSeatRejected){
            throw std::runtime_error("Occupied seat was booked twice");
        }

        if(cinema.getTickets(created.getId()).size()
        != ticketsBefore){
            throw std::runtime_error("Ticket count changed after rejection");
        }

        bool outsideSeatRejected = false;

        try{
            cinema.reserveSeat(created.getId(), Seat{added.getRowCount() + 1, 1});
        }
        catch(const std::invalid_argument& error){
            outsideSeatRejected = true;
            std::cout << "Expected outside seat rejection: " << error.what() << std::endl;
        }

        if(!outsideSeatRejected){
            throw std::runtime_error("Seat outside hall was accepted");
        }

        if(cinema.getTickets(created.getId()).size()
        != ticketsBefore){
            throw std::runtime_error("Invalid seat changed ticket count");
        }

        std::cout << "Ticket rejection checks passed\n";

        Ticket soldTicket = cinema.sellTicket(createdTicket.getId());

        if(soldTicket.getId() != createdTicket.getId() || soldTicket.getStatus() != TicketStatus::Sold){
            throw std::runtime_error("Ticket sale result check failed");
        }

        Ticket reloadedSoldTicket = cinema.getTicket(soldTicket.getId());

        if(reloadedSoldTicket.getStatus() != TicketStatus::Sold){
            throw std::runtime_error("Sold status was not saved");
        }

        std::cout << "Ticket sale checks passed\n";

        Ticket toCancel = cinema.reserveSeat(created.getId(), Seat{1, 2});

        Ticket cancelledTicket = cinema.cancelTicket(toCancel.getId());

        if(cancelledTicket.getId() != toCancel.getId() || cancelledTicket.getStatus() != TicketStatus::Cancelled){
            throw std::runtime_error("Ticket cancellation result check failed");
        }

        Ticket reloadedCancelledTicket = cinema.getTicket(cancelledTicket.getId());

        if(reloadedCancelledTicket.getStatus() != TicketStatus::Cancelled){
            throw std::runtime_error("Cancelled status was not saved");
        }

        std::cout << "Ticket cancellation checks passed\n";

        bool repeatedSaleRejected = false;

        try{
            cinema.sellTicket(soldTicket.getId());
        }
        catch(const std::logic_error&){
            repeatedSaleRejected = true;
        }

        if(!repeatedSaleRejected || cinema.getTicket(soldTicket.getId()).getStatus() != TicketStatus::Sold){
            throw std::runtime_error("Repeated sale check failed");
        }

        bool soldCancellationRejected = false;

        try{
            cinema.cancelTicket(soldTicket.getId());
        }
        catch(const std::logic_error&){
            soldCancellationRejected = true;
        }

        if(!soldCancellationRejected || cinema.getTicket(soldTicket.getId()).getStatus() != TicketStatus::Sold){
            throw std::runtime_error("Sold ticket cancellation check failed");
        }

        bool cancelledSaleRejected = false;

        try{
            cinema.sellTicket(cancelledTicket.getId());
        }
        catch(const std::logic_error&){
            cancelledSaleRejected = true;
        }

        if(!cancelledSaleRejected || cinema.getTicket(cancelledTicket.getId()).getStatus() != TicketStatus::Cancelled){
            throw std::runtime_error("Cancelled ticket sale check failed");
        }

        bool repeatedCancellationRejected = false;

        try{
            cinema.cancelTicket(cancelledTicket.getId());
        }
        catch(const std::logic_error&){
            repeatedCancellationRejected = true;
        }

        if(!repeatedCancellationRejected || cinema.getTicket(cancelledTicket.getId()).getStatus() != TicketStatus::Cancelled){
            throw std::runtime_error("Repeated cancellation check failed");
        }

        Ticket rebooked = cinema.reserveSeat(created.getId(), Seat{1, 2});

        if(rebooked.getId() == cancelledTicket.getId() || rebooked.getStatus() != TicketStatus::Reserved){
            throw std::runtime_error("Rebooking check failed");
        }

        if(cinema.getTicket(cancelledTicket.getId()).getStatus() != TicketStatus::Cancelled){
            throw std::runtime_error("Cancelled ticket history changed");
        }

        std::cout << "Ticket transition and rebooking checks passed\n";

        bool missingSaleRejected = false;

        try{
            cinema.sellTicket(0);
        }
        catch(const std::out_of_range&){
            missingSaleRejected = true;
        }

        if(!missingSaleRejected){
            throw std::runtime_error("Missing ticket sale check failed");
        }

        bool missingCancellationRejected = false;

        try{
            cinema.cancelTicket(0);
        }
        catch(const std::out_of_range&){
            missingCancellationRejected = true;
        }

        if(!missingCancellationRejected){
            throw std::runtime_error("Missing ticket cancellation check failed");
        }

        cinema.getTicket(soldTicket.getId());

        std::cout << "Missing ticket checks passed\n";

        Hall hallToDelete = cinema.addHall("Hall for deletion", 2, 3);

        cinema.deleteHall(hallToDelete.getId());

        bool deletedHallNotFound = false;

        try{
            cinema.getHall(hallToDelete.getId());
        }
        catch(const std::out_of_range&){
            deletedHallNotFound = true;
        }

        if(!deletedHallNotFound){
            throw std::runtime_error("Deleted hall is still available");
        }

        bool missingHallRejected = false;

        try{
            cinema.deleteHall(hallToDelete.getId());
        }
        catch(const std::out_of_range&){
            missingHallRejected = true;
        }

        if(!missingHallRejected){
            throw std::runtime_error("Missing hall deletion check failed");
        }

        bool usedHallRejected = false;

        try{
            cinema.deleteHall(added.getId());
        }
        catch(const std::out_of_range&){
            throw std::runtime_error("Hall unexpectedly missing");
        }
        catch(const std::logic_error&){
            usedHallRejected = true;
        }

        if(!usedHallRejected){
            throw std::runtime_error("Hall with sessions was deleted");
        }

        cinema.getHall(added.getId());
        cinema.getSession(created.getId());

        std::cout << "Hall deletion checks passed\n";

        Session sessionToDelete = cinema.addSession(
            "Session for deletion",
            added.getId(),
            DateTime{2026, 11, 25, 22, 0},
            DateTime{2026, 11, 25, 23, 0}
        );

        cinema.deleteSession(sessionToDelete.getId());

        bool deletedSessionNotFound = false;

        try{
            cinema.getSession(sessionToDelete.getId());
        }
        catch(const std::out_of_range&){
            deletedSessionNotFound = true;
        }

        if(!deletedSessionNotFound){
            throw std::runtime_error("Deleted session is still available");
        }

        bool missingSessionRejected = false;

        try{
            cinema.deleteSession(sessionToDelete.getId());
        }
        catch(const std::out_of_range&){
            missingSessionRejected = true;
        }

        if(!missingSessionRejected){
            throw std::runtime_error("Missing session deletion check failed");
        }

        bool usedSessionRejected = false;

        try{
            cinema.deleteSession(created.getId());
        }
        catch(const std::out_of_range&){
            throw std::runtime_error("Session unexpectedly missing");
        }
        catch(const std::logic_error&){
            usedSessionRejected = true;
        }

        if(!usedSessionRejected){
            throw std::runtime_error("Session with tickets was deleted");
        }

        cinema.getSession(created.getId());
        cinema.getTicket(soldTicket.getId());

        std::cout << "Session deletion checks passed\n";

        Session historySession = cinema.addSession(
            "Session with cancelled ticket",
            added.getId(),
            DateTime{2026, 11, 26, 18, 0},
            DateTime{2026, 11, 26, 20, 0}
        );

        Ticket historyTicket = cinema.reserveSeat(historySession.getId(), Seat{1, 1});

        cinema.cancelTicket(historyTicket.getId());

        bool historyDeletionRejected = false;

        try{
            cinema.deleteSession(historySession.getId());
        }
        catch(const std::out_of_range&){
            throw std::runtime_error("History session unexpectedly missing");
        }
        catch(const std::logic_error&){
            historyDeletionRejected = true;
        }

        if(!historyDeletionRejected){
            throw std::runtime_error("Session with ticket history was deleted");
        }

        cinema.getSession(historySession.getId());

        if(cinema.getTicket(historyTicket.getId()).getStatus() != TicketStatus::Cancelled){
            throw std::runtime_error("Cancelled ticket history changed");
        }

        std::cout << "Session history protection check passed\n";
    }
    catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;
        return 1;
    }
}