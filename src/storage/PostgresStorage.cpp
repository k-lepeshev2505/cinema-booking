#include "PostgresStorage.h"
#include <stdexcept>

namespace{
    TicketStatus ticketStatusFromString(const std::string& text){
        if(text == "Reserved")
            return TicketStatus::Reserved;
        if(text == "Sold")
            return TicketStatus::Sold;
        if(text == "Cancelled")
            return TicketStatus::Cancelled;
        else
            throw std::runtime_error("Unknown ticket status in database");
    }

    std::string ticketStatusToString(TicketStatus status){
        if(status == TicketStatus::Reserved)
            return "Reserved";
        if(status == TicketStatus::Sold)
            return "Sold";
        if(status == TicketStatus::Cancelled)
            return "Cancelled";
        else
            throw std::invalid_argument("Invalid ticket status");
    }
}

PostgresStorage::PostgresStorage(const std::string& connectionInfo)
    : connection_(PQconnectdb(connectionInfo.c_str()), &PQfinish){

    if (!connection_) {
        throw std::runtime_error("Cannot allocate connection object");
    }

    if (PQstatus(connection_.get()) != CONNECTION_OK) {
        throw std::runtime_error(PQerrorMessage(connection_.get()));
    }

    if (PQsetClientEncoding(connection_.get(), "UTF8") != 0) {
        throw std::runtime_error(PQerrorMessage(connection_.get()));
    }
}

void PostgresStorage::executeCommand(const char* sql){
    std::unique_ptr<PGresult, decltype(&PQclear)> result(
        PQexec(connection_.get(), sql), &PQclear
    );

    if (!result) {
        throw std::runtime_error(PQerrorMessage(connection_.get()));
    }

    if (PQresultStatus(result.get()) != PGRES_COMMAND_OK) {
        throw std::runtime_error(PQresultErrorMessage(result.get()));
    }
}

Hall PostgresStorage::createHall(const std::string& name, int rowCount, int seatsPerRow){
    std::string rowCountText = std::to_string(rowCount);
    std::string seatsPerRowText = std::to_string(seatsPerRow);

    const char* parameters[] = {name.c_str(), rowCountText.c_str(), seatsPerRowText.c_str()};

    executeCommand("BEGIN");

    try{
        std::unique_ptr<PGresult, decltype(&PQclear)> result(
            PQexecParams(
                connection_.get(),
                "INSERT INTO public.halls (name, row_count, seats_per_row) "
                "VALUES ($1, $2, $3) "
                "RETURNING id, name, row_count, seats_per_row",
                3, // передача трёх параметров
                nullptr, // PostgreSQL определяет тип параметра из запроса
                parameters, // массив значений
                nullptr, // длины для текстовых параметров не требуется
                nullptr, // параметры передаются текстом
                0 // результат получаем текстом
            ),
            &PQclear
        );

        if(!result) {
            throw std::runtime_error(PQerrorMessage(connection_.get()));
        }

        if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
            throw std::runtime_error(PQresultErrorMessage(result.get()));
        }

        if(PQntuples(result.get()) != 1)
            throw std::runtime_error("Expected one inserted hall");

        int storedId = std::stoi(PQgetvalue(result.get(), 0, 0));
        std::string storedName = PQgetvalue(result.get(), 0, 1);
        int storedRowCount = std::stoi(PQgetvalue(result.get(), 0, 2));
        int storedSeatsPerRow = std::stoi(PQgetvalue(result.get(), 0, 3));

        Hall hall{storedId, storedName, storedRowCount, storedSeatsPerRow};

        executeCommand("COMMIT");
        return hall;
    }
    catch(...){
        try{
            executeCommand("ROLLBACK");
        }
        
        catch(...){
            // Сохраняем исходную ошибку.
        }

        throw;
    }
}

void PostgresStorage::deleteHall(int hallId){
    std::string hallIdText = std::to_string(hallId);

    const char *parameters[] = {hallIdText.c_str()};

    executeCommand("BEGIN");

    try{
        std::unique_ptr<PGresult, decltype(&PQclear)> result(
            PQexecParams(
                connection_.get(),
                "DELETE FROM public.halls "
                "WHERE id = $1 "
                "RETURNING id",
                1, // передача одного параметра
                nullptr, // PostgreSQL определяет тип параметра из запроса
                parameters, // массив значений
                nullptr, // длины для текстовых параметров не требуется
                nullptr, // параметры передаются текстом
                0 // результат получаем текстом
            ),
            &PQclear
        );

        if(!result) {
            throw std::runtime_error(PQerrorMessage(connection_.get()));
        }

        if(PQresultStatus(result.get()) != PGRES_TUPLES_OK){
            const char* sqlState = PQresultErrorField(
                result.get(),
                PG_DIAG_SQLSTATE
            );

            if(sqlState != nullptr && std::string(sqlState) == "23503"){
                throw std::logic_error(
                    "Cannot delete hall with existing sessions"
                );
            }

            throw std::runtime_error(PQresultErrorMessage(result.get()));
        }

        if(PQntuples(result.get()) == 0)
            throw std::out_of_range("Hall not found");

        if(PQntuples(result.get()) != 1){
            throw std::runtime_error("Expected one deleted hall");
        }

        executeCommand("COMMIT");
    }
    catch(...){
        try{
            executeCommand("ROLLBACK");
        }
        
        catch(...){
            // Сохраняем исходную ошибку.
        }

        throw;
    }

}

Hall PostgresStorage::getHall(int hallId){
    std::string idText = std::to_string(hallId);
    const char* parameters[] = {idText.c_str()};

    std::unique_ptr<PGresult, decltype(&PQclear)> result(
        PQexecParams(
            connection_.get(),
            "SELECT id, name, row_count, seats_per_row "
            "FROM public.halls "
            "WHERE id = $1",
            1, // передача одного параметра
            nullptr, // PostgreSQL определяет тип параметра из запроса
            parameters, // массив значений
            nullptr, // длины для текстовых параметров не требуется
            nullptr, // параметры передаются текстом
            0 // результат получаем текстом
        ),
        &PQclear
    );

    if(!result) {
        throw std::runtime_error(PQerrorMessage(connection_.get()));
    }

    if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
        throw std::runtime_error(PQresultErrorMessage(result.get()));
    }

    if(PQntuples(result.get()) == 0)
        throw std::out_of_range("Hall not found");
    
    int id = std::stoi(PQgetvalue(result.get(), 0, 0));
    std::string name = PQgetvalue(result.get(), 0, 1);
    int rowCount = std::stoi(PQgetvalue(result.get(), 0, 2));
    int seatsPerRow = std::stoi(PQgetvalue(result.get(), 0, 3));

    Hall hall{id, name, rowCount, seatsPerRow};

    return hall;
}   

std::vector<Hall> PostgresStorage::getHalls(){
    std::unique_ptr<PGresult, decltype(&PQclear)> result(
        PQexec(
            connection_.get(),
            "SELECT id, name, row_count, seats_per_row "
            "FROM public.halls "
            "ORDER BY id"
        ),
        &PQclear
    );

    if(!result) {
        throw std::runtime_error(PQerrorMessage(connection_.get()));
    }

    if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
        throw std::runtime_error(PQresultErrorMessage(result.get()));
    }

    std::vector<Hall> halls;

    const int resultRowCount = PQntuples(result.get());

    for(int row = 0; row < resultRowCount; row++){
        int id = std::stoi(PQgetvalue(result.get(), row, 0));
        std::string name = PQgetvalue(result.get(), row, 1);
        int rowCount = std::stoi(PQgetvalue(result.get(), row, 2));
        int seatsPerRow = std::stoi(PQgetvalue(result.get(), row, 3));

        Hall hall{id, name, rowCount, seatsPerRow};
        halls.push_back(hall);
    }

    return halls;
}

Session PostgresStorage::createSession(const std::string& filmTitle, int hallId, const DateTime& startsAt, const DateTime& endsAt){
    std::string hallIdText = std::to_string(hallId);
    std::string startsAtText = startsAt.getDateTime();
    std::string endsAtText = endsAt.getDateTime();

    const char* parameters[] = {filmTitle.c_str(), hallIdText.c_str(), startsAtText.c_str(), endsAtText.c_str()};

    executeCommand("BEGIN");

    try{
        std::unique_ptr<PGresult, decltype(&PQclear)> result(
            PQexecParams(
                connection_.get(),
                "INSERT INTO public.sessions (film_title, hall_id, starts_at, ends_at) "
                "VALUES ($1, $2, $3, $4) "
                "RETURNING id, film_title, hall_id, "
                "to_char(starts_at, 'YYYY-MM-DD HH24:MI') AS starts_at_text, "
                "to_char(ends_at, 'YYYY-MM-DD HH24:MI') AS ends_at_text",
                4, // передача четырёх параметров
                nullptr, // PostgreSQL определяет тип параметра из запроса
                parameters, // массив значений
                nullptr, // длины для текстовых параметров не требуется
                nullptr, // параметры передаются текстом
                0 // результат получаем текстом
            ),
            &PQclear
        );

        if(!result) {
            throw std::runtime_error(PQerrorMessage(connection_.get()));
        }

        if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
            throw std::runtime_error(PQresultErrorMessage(result.get()));
        }

        if(PQntuples(result.get()) != 1)
            throw std::runtime_error("Expected one inserted session");

        int storedId = std::stoi(PQgetvalue(result.get(), 0, 0));
        std::string storedFilmTitle = PQgetvalue(result.get(), 0, 1);
        int storedHallId = std::stoi(PQgetvalue(result.get(), 0, 2));
        DateTime storedStartsAt = DateTime::fromString(PQgetvalue(result.get(), 0, 3));
        DateTime storedEndsAt = DateTime::fromString(PQgetvalue(result.get(), 0, 4));

        Session session{storedId, storedFilmTitle, storedHallId, storedStartsAt, storedEndsAt};

        executeCommand("COMMIT");
        return session;
    }
    catch(...){
        try{
            executeCommand("ROLLBACK");
        }
        
        catch(...){
            // Сохраняем исходную ошибку.
        }

        throw;
    }
}

void PostgresStorage::deleteSession(int sessionId){
    std::string sessionIdText = std::to_string(sessionId);

    const char *parameters[] = {sessionIdText.c_str()};

    executeCommand("BEGIN");

    try{
        std::unique_ptr<PGresult, decltype(&PQclear)> result(
            PQexecParams(
                connection_.get(),
                "DELETE FROM public.sessions "
                "WHERE id = $1 "
                "RETURNING id",
                1, // передача одного параметра
                nullptr, // PostgreSQL определяет тип параметра из запроса
                parameters, // массив значений
                nullptr, // длины для текстовых параметров не требуется
                nullptr, // параметры передаются текстом
                0 // результат получаем текстом
            ),
            &PQclear
        );

        if(!result) {
            throw std::runtime_error(PQerrorMessage(connection_.get()));
        }

        if(PQresultStatus(result.get()) != PGRES_TUPLES_OK){
            const char* sqlState = PQresultErrorField(
                result.get(),
                PG_DIAG_SQLSTATE
            );

            if(sqlState != nullptr && std::string(sqlState) == "23503"){
                throw std::logic_error(
                    "Cannot delete session with existing tickets"
                );
            }

            throw std::runtime_error(PQresultErrorMessage(result.get()));
        }

        if(PQntuples(result.get()) == 0)
            throw std::out_of_range("Session not found");

        if(PQntuples(result.get()) != 1){
            throw std::runtime_error("Expected one deleted session");
        }

        executeCommand("COMMIT");
    }
    catch(...){
        try{
            executeCommand("ROLLBACK");
        }
        
        catch(...){
            // Сохраняем исходную ошибку.
        }

        throw;
    }

}

Session PostgresStorage::getSession(int sessionId){
    std::string idText = std::to_string(sessionId);
    const char* parameters[] = {idText.c_str()};

    std::unique_ptr<PGresult, decltype(&PQclear)> result(
        PQexecParams(
            connection_.get(),
            "SELECT id, film_title, hall_id, "
            "to_char(starts_at, 'YYYY-MM-DD HH24:MI') AS starts_at_text, "
            "to_char(ends_at, 'YYYY-MM-DD HH24:MI') AS ends_at_text "
            "FROM public.sessions "
            "WHERE id = $1",
            1, // передача одного параметра
            nullptr, // PostgreSQL определяет тип параметра из запроса
            parameters, // массив значений
            nullptr, // длины для текстовых параметров не требуется
            nullptr, // параметры передаются текстом
            0 // результат получаем текстом
        ),
        &PQclear
    );

    if(!result) {
        throw std::runtime_error(PQerrorMessage(connection_.get()));
    }

    if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
        throw std::runtime_error(PQresultErrorMessage(result.get()));
    }

    if(PQntuples(result.get()) == 0)
        throw std::out_of_range("Session not found");
    
    int id = std::stoi(PQgetvalue(result.get(), 0, 0));
    std::string filmTitle = PQgetvalue(result.get(), 0, 1);
    int hallId = std::stoi(PQgetvalue(result.get(), 0, 2));
    DateTime startsAt = DateTime::fromString(PQgetvalue(result.get(), 0, 3));
    DateTime endsAt = DateTime::fromString(PQgetvalue(result.get(), 0, 4));

    Session session{id, filmTitle, hallId, startsAt, endsAt};

    return session;
}   

std::vector<Session> PostgresStorage::getSessions(const SessionFilter& filter){
    std::string hallIdText;
    const char* hallIdParametr = nullptr;

    std::string startsOnText;
    const char* startsOnParameter = nullptr;

    const char* filmTitleParameter = nullptr;

    if(filter.hallId){
        hallIdText = std::to_string(*filter.hallId);
        hallIdParametr = hallIdText.c_str();
    }

    if(filter.startsOn){
        startsOnText = filter.startsOn->getDate();
        startsOnParameter = startsOnText.c_str();
    }

    if(filter.filmTitle){
        filmTitleParameter = filter.filmTitle->c_str();
    }

    const char* parameters[] = {
        hallIdParametr, 
        startsOnParameter,
        filmTitleParameter
    };

    std::unique_ptr<PGresult, decltype(&PQclear)> result(
        PQexecParams(
            connection_.get(),
            "SELECT id, film_title, hall_id, "
            "to_char(starts_at, 'YYYY-MM-DD HH24:MI') AS starts_at_text, "
            "to_char(ends_at, 'YYYY-MM-DD HH24:MI') AS ends_at_text "
            "FROM public.sessions "
            "WHERE ($1::integer IS NULL OR hall_id = $1::integer) "
            "AND ($2::date IS NULL OR starts_at::date = $2::date) "
            "AND ($3::text IS NULL "
            "OR strpos(lower(film_title), lower($3::text)) > 0) "
            "ORDER BY starts_at, id",
            3,
            nullptr,
            parameters,
            nullptr,
            nullptr,
            0
        ),
        &PQclear
    );

    if(!result) {
        throw std::runtime_error(PQerrorMessage(connection_.get()));
    }

    if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
        throw std::runtime_error(PQresultErrorMessage(result.get()));
    }

    std::vector<Session> sessions;

    const int resultRowCount = PQntuples(result.get());

    for(int row = 0; row < resultRowCount; row++){
        int id = std::stoi(PQgetvalue(result.get(), row, 0));
        std::string filmTitle = PQgetvalue(result.get(), row, 1);
        int hallId = std::stoi(PQgetvalue(result.get(), row, 2));
        DateTime startsAt = DateTime::fromString(PQgetvalue(result.get(), row, 3));
        DateTime endsAt = DateTime::fromString(PQgetvalue(result.get(), row, 4));

        Session session{id, filmTitle, hallId, startsAt, endsAt};
        sessions.push_back(session);
    }

    return sessions;
}

Ticket PostgresStorage::createTicket(int sessionId, const Seat& seat){
    Session session = getSession(sessionId);
    Hall hall = getHall(session.getHallId());

    if(!hall.contains(seat)){
        throw std::invalid_argument("Seat is outside hall bounds");
    }

    std::string sessionIdText = std::to_string(sessionId);
    std::string seatRowText = std::to_string(seat.getRow());
    std::string seatNumberText = std::to_string(seat.getNumber());

    const char *parameters[] = {
        sessionIdText.c_str(),
        seatRowText.c_str(),
        seatNumberText.c_str(),
    };

    executeCommand("BEGIN");

    try{
        std::unique_ptr<PGresult, decltype(&PQclear)> result(
            PQexecParams(
                connection_.get(),
                "INSERT INTO public.tickets (session_id, seat_row, seat_number) "
                "VALUES ($1, $2, $3) "
                "RETURNING id, session_id, seat_row, seat_number, status",
                3, // передача трёх параметров
                nullptr, // PostgreSQL определяет тип параметра из запроса
                parameters, // массив значений
                nullptr, // длины для текстовых параметров не требуется
                nullptr, // параметры передаются текстом
                0 // результат получаем текстом
            ),
            &PQclear
        );

        if(!result) {
            throw std::runtime_error(PQerrorMessage(connection_.get()));
        }

        if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
            throw std::runtime_error(PQresultErrorMessage(result.get()));
        }

        if(PQntuples(result.get()) != 1)
            throw std::runtime_error("Expected one inserted ticket");

        int storedId = std::stoi(PQgetvalue(result.get(), 0, 0));
        int storedSessionId = std::stoi(PQgetvalue(result.get(), 0, 1));
        int storedSeatRow = std::stoi(PQgetvalue(result.get(), 0, 2));
        int storedSeatNumber = std::stoi(PQgetvalue(result.get(), 0, 3));
        TicketStatus storedStatus = ticketStatusFromString(PQgetvalue(result.get(), 0, 4));

        Seat storedSeat{storedSeatRow, storedSeatNumber};
        Ticket ticket{storedId, storedSessionId, storedSeat, storedStatus};

        executeCommand("COMMIT");
        return ticket;
    }
    catch(...){
        try{
            executeCommand("ROLLBACK");
        }
        
        catch(...){
            // Сохраняем исходную ошибку.
        }

        throw;
    }
}

Ticket PostgresStorage::getTicket(int ticketId){
    std::string idText = std::to_string(ticketId);
    const char* parameters[] = {idText.c_str()};

    std::unique_ptr<PGresult, decltype(&PQclear)> result(
        PQexecParams(
            connection_.get(),
            "SELECT id, session_id, seat_row, seat_number, status "
            "FROM public.tickets "
            "WHERE id = $1",
            1, // передача одного параметра
            nullptr, // PostgreSQL определяет тип параметра из запроса
            parameters, // массив значений
            nullptr, // длины для текстовых параметров не требуется
            nullptr, // параметры передаются текстом
            0 // результат получаем текстом
        ),
        &PQclear
    );

    if(!result) {
        throw std::runtime_error(PQerrorMessage(connection_.get()));
    }

    if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
        throw std::runtime_error(PQresultErrorMessage(result.get()));
    }

    if(PQntuples(result.get()) == 0)
        throw std::out_of_range("Ticket not found");
    
    int id = std::stoi(PQgetvalue(result.get(), 0, 0));
    int sessionId = std::stoi(PQgetvalue(result.get(), 0, 1));
    int seatRow = std::stoi(PQgetvalue(result.get(), 0, 2));
    int seatNumber = std::stoi(PQgetvalue(result.get(), 0, 3));
    TicketStatus status = ticketStatusFromString(PQgetvalue(result.get(), 0, 4));

    Seat seat{seatRow, seatNumber};
    Ticket ticket{id, sessionId, seat, status};

    return ticket;
}   

std::vector<Ticket> PostgresStorage::getTickets(int sessionId, const TicketFilter& filter){
    std::string sessionIdText = std::to_string(sessionId);

    std::string statusText;
    const char* statusParameter = nullptr;

    if(filter.status){
        statusText = ticketStatusToString(*filter.status);
        statusParameter = statusText.c_str();
    }

    const char *parameters[] = {
        sessionIdText.c_str(),
        statusParameter
    };

    std::unique_ptr<PGresult, decltype(&PQclear)> result(
        PQexecParams(
            connection_.get(),
            "SELECT id, session_id, seat_row, seat_number, status "
            "FROM public.tickets "
            "WHERE session_id = $1::integer "
            "AND ($2::text IS NULL OR status = $2::text) "
            "ORDER BY id",
            2,
            nullptr,
            parameters,
            nullptr,
            nullptr,
            0
        ),
        &PQclear
    );

    if(!result) {
        throw std::runtime_error(PQerrorMessage(connection_.get()));
    }

    if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
        throw std::runtime_error(PQresultErrorMessage(result.get()));
    }

    std::vector<Ticket> tickets;

    const int resultRowCount = PQntuples(result.get());

    for(int row = 0; row < resultRowCount; row++){
        int id = std::stoi(PQgetvalue(result.get(), row, 0));
        int sessionId = std::stoi(PQgetvalue(result.get(), row, 1));
        int seatRow = std::stoi(PQgetvalue(result.get(), row, 2));
        int seatNumber = std::stoi(PQgetvalue(result.get(), row, 3));
        TicketStatus status = ticketStatusFromString(PQgetvalue(result.get(), row, 4));

        Seat seat{seatRow, seatNumber};
        Ticket ticket{id, sessionId, seat, status};
        tickets.push_back(ticket);
    }

    return tickets;
}

Ticket PostgresStorage::sellTicket(int ticketId){
    std::string ticketIdText = std::to_string(ticketId);
    const char* parameters[] = {ticketIdText.c_str()};

    executeCommand("BEGIN");

    try{
        std::unique_ptr<PGresult, decltype(&PQclear)> result(
            PQexecParams(
                connection_.get(),
                "UPDATE public.tickets "
                "SET status = 'Sold' "
                "WHERE id = $1 AND status = 'Reserved' "
                "RETURNING id, session_id, seat_row, seat_number, status",
                1, // передача одного параметров
                nullptr, // PostgreSQL определяет тип параметра из запроса
                parameters, // массив значений
                nullptr, // длины для текстовых параметров не требуется
                nullptr, // параметры передаются текстом
                0 // результат получаем текстом
            ),
            &PQclear
        );

        if(!result) {
            throw std::runtime_error(PQerrorMessage(connection_.get()));
        }

        if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
            throw std::runtime_error(PQresultErrorMessage(result.get()));
        }

        if(PQntuples(result.get()) == 0){
            getTicket(ticketId);
            throw std::logic_error("Only reserved tickets can be sold");
        }

        if(PQntuples(result.get()) != 1)
            throw std::runtime_error("Expected one updated ticket");

        int storedId = std::stoi(PQgetvalue(result.get(), 0, 0));
        int storedSessionId = std::stoi(PQgetvalue(result.get(), 0, 1));
        int storedSeatRow = std::stoi(PQgetvalue(result.get(), 0, 2));
        int storedSeatNumber = std::stoi(PQgetvalue(result.get(), 0, 3));
        TicketStatus storedStatus = ticketStatusFromString(PQgetvalue(result.get(), 0, 4));

        Seat storedSeat{storedSeatRow, storedSeatNumber};
        Ticket ticket{storedId, storedSessionId, storedSeat, storedStatus};

        executeCommand("COMMIT");
        return ticket;
    }
    catch(...){
        try{
            executeCommand("ROLLBACK");
        }
        
        catch(...){
            // Сохраняем исходную ошибку.
        }

        throw;
    }
}

Ticket PostgresStorage::cancelTicket(int ticketId){
    std::string ticketIdText = std::to_string(ticketId);
    const char* parameters[] = {ticketIdText.c_str()};

    executeCommand("BEGIN");

    try{
        std::unique_ptr<PGresult, decltype(&PQclear)> result(
            PQexecParams(
                connection_.get(),
                "UPDATE public.tickets "
                "SET status = 'Cancelled' "
                "WHERE id = $1 AND status = 'Reserved' "
                "RETURNING id, session_id, seat_row, seat_number, status",
                1, // передача одного параметров
                nullptr, // PostgreSQL определяет тип параметра из запроса
                parameters, // массив значений
                nullptr, // длины для текстовых параметров не требуется
                nullptr, // параметры передаются текстом
                0 // результат получаем текстом
            ),
            &PQclear
        );

        if(!result) {
            throw std::runtime_error(PQerrorMessage(connection_.get()));
        }

        if(PQresultStatus(result.get()) != PGRES_TUPLES_OK) {
            throw std::runtime_error(PQresultErrorMessage(result.get()));
        }

        if(PQntuples(result.get()) == 0){
            getTicket(ticketId);
            throw std::logic_error("Only reserved tickets can be cancelled");
        }

        if(PQntuples(result.get()) != 1)
            throw std::runtime_error("Expected one updated ticket");

        int storedId = std::stoi(PQgetvalue(result.get(), 0, 0));
        int storedSessionId = std::stoi(PQgetvalue(result.get(), 0, 1));
        int storedSeatRow = std::stoi(PQgetvalue(result.get(), 0, 2));
        int storedSeatNumber = std::stoi(PQgetvalue(result.get(), 0, 3));
        TicketStatus storedStatus = ticketStatusFromString(PQgetvalue(result.get(), 0, 4));

        Seat storedSeat{storedSeatRow, storedSeatNumber};
        Ticket ticket{storedId, storedSessionId, storedSeat, storedStatus};

        executeCommand("COMMIT");
        return ticket;
    }
    catch(...){
        try{
            executeCommand("ROLLBACK");
        }
        
        catch(...){
            // Сохраняем исходную ошибку.
        }

        throw;
    }
}

