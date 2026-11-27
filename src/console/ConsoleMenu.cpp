#include "ConsoleMenu.h"
#include <iostream>
#include <string>
#include <exception>
#include <stdexcept>
#include <optional>

namespace{
    void printMainMenu(){
        std::cout << std::endl;
        std::cout << "----- СИНЕМА * БРОНИРОВАНИЕ -----" << std::endl;
        std::cout << std::endl;
        std::cout << "[1] Залы" << std::endl;
        std::cout << "[2] Сеансы" << std::endl;
        std::cout << "[3] Билеты" << std::endl;
        std::cout << std::endl;
        std::cout << "[0] Выход" << std::endl;
        std::cout << std::endl;
    }

    void printHallsMenu(){
        std::cout << std::endl;
        std::cout << "----- ЗАЛЫ -----" << std::endl;
        std::cout << std::endl;
        std::cout << "[1] Список залов" << std::endl;
        std::cout << "[2] Добавить зал" << std::endl;
        std::cout << "[3] Схема зала" << std::endl;
        std::cout << "[4] Удалить зал" << std::endl;
        std::cout << std::endl;
        std::cout << "[0] Назад" << std::endl;
        std::cout << std::endl;
    }

    void printSessionsMenu(){
        std::cout << std::endl;
        std::cout << "----- СЕАНСЫ -----" << std::endl;
        std::cout << std::endl;
        std::cout << "[1] Расписание и фильтры" << std::endl;
        std::cout << "[2] Добавить сеанс" << std::endl;
        std::cout << "[3] Открыть сеанс" << std::endl;
        std::cout << "[4] Удалить сеанс" << std::endl;
        std::cout << std::endl;
        std::cout << "[0] Назад" << std::endl;
        std::cout << std::endl;
    }

    void printTicketsMenu(){
        std::cout << std::endl;
        std::cout << "----- БИЛЕТЫ -----" << std::endl;
        std::cout << std::endl;
        std::cout << "[1] Найти билет по номеру" << std::endl;
        std::cout << "[2] Билеты выбранного сеанса" << std::endl;
        std::cout << std::endl;
        std::cout << "[0] Назад" << std::endl;
        std::cout << std::endl;
    }

    std::optional<int> readPositiveInt(const std::string& prompt){

        std::string numberString;

        while(true){
            try{
                std::cout << prompt;

                if(!std::getline(std::cin, numberString))
                    return std::nullopt;
            
                if(numberString == "назад")
                    return std::nullopt;

                std::size_t processed = 0;
                int number = std::stoi(numberString, &processed);

                if(processed != numberString.size()){
                    std::cout << "Введите целое число без лишних символов" << std::endl;
                    continue;
                }
                if(number <= 0){
                    std::cout << "Число должно быть положительным." << std::endl;
                    continue;
                }

                return number;
            }
            catch(const std::invalid_argument&){
                std::cout << "Введите целое положительное число" << std::endl;
            }
            catch(const std::out_of_range&){
                std::cout << "Число слишком большое" << std::endl;
            }
        }
    }

    std::optional<DateTime> readDateTime(const std::string& prompt){
        std::cout << prompt << std::endl;
        std::cout << "Для отмены введите 'назад'." << std::endl;

        std::string dateText;

        while(true){
            std::cout << "Дата YYYY-MM-DD: ";

            if(!std::getline(std::cin, dateText))
                return std::nullopt;
        
            if(dateText == "назад")
                return std::nullopt;

            try{
                DateTime::fromString(dateText + " 00:00");
                break;
            }
            catch(const std::invalid_argument&){
                std::cout << "Введите существующую дату в формате YYYY-MM-DD." << std::endl;
            }
        }

        std::string timeText;

        while(true){
            std::cout << "Время HH:MM: ";

            if(!std::getline(std::cin, timeText))
                return std::nullopt;
        
            if(timeText == "назад")
                return std::nullopt;

            try{
                return DateTime::fromString(dateText + " " + timeText);
            }
            catch(const std::invalid_argument&){
                std::cout << "Введите существующее время в формате HH:MM (часы 00–23, минуты 00–59)." << std::endl;
            }
        }
    }

    std::string ticketStatusLabel(TicketStatus status){
        if(status == TicketStatus::Reserved)
            return "Забронирован";
        else if(status == TicketStatus::Sold)
            return "Продан";
        else if(status == TicketStatus::Cancelled)
            return "Отменён";
        else
            throw std::invalid_argument("Unknown ticket status");
    }

    void printTicketCard(const Ticket& ticket, const Session& session, const Hall& hall){
        std::cout << std::endl
            << "Выбран билет: "
            << ticket.getId()
            << " | "
            << session.getFilmTitle()
            << " | "
            << hall.getId()
            << " | "
            << hall.getName()
            << " | "
            << session.getStartsAt().getDateTime()
            << " | "
            << ticket.getSeat().getRow()
            << " ряд | "
            << ticket.getSeat().getNumber()
            << " место | "
            << ticketStatusLabel(ticket.getStatus())
            << std::endl;
    }

    void printSessionCard(const Session& session, const Hall& hall){
        std::cout << std::endl
            << "Выбран сеанс: "
            << session.getId()
            << " | "
            << session.getFilmTitle()
            << " | "
            << hall.getId()
            << " | "
            << hall.getName()
            << " | "
            << session.getStartsAt().getDateTime()
            << " | "
            << session.getEndsAt().getDateTime()
            << std::endl;
    }

    void printTicketMenu(const Ticket& ticket, const Session& session, const Hall& hall){
        printTicketCard(ticket, session, hall);

        std::cout << std::endl;
        std::cout << "[1] Подтвердить выкуп" << std::endl;
        std::cout << "[2] Отменить бронь" << std::endl;

        std::cout << std::endl;
        std::cout << "[0] Назад" << std::endl;
        std::cout << std::endl;
    }

    void printTicketStatusMenu(){
        std::cout << std::endl;
        std::cout << "[1] Все статусы" << std::endl;
        std::cout << "[2] Забронированные" << std::endl;
        std::cout << "[3] Проданные" << std::endl;
        std::cout << "[4] Отменённые" << std::endl;

        std::cout << std::endl;
        std::cout << "[0] Назад" << std::endl;
        std::cout << std::endl;
    }

    void printSessionTicketsMenu(){
        std::cout << "[1] Забронировать место" << std::endl;
        std::cout << "[2] Билеты сеанса" << std::endl;

        std::cout << std::endl;
        std::cout << "[0] Назад" << std::endl;
        std::cout << std::endl;
    }

    bool confirmAction(const std::string& prompt){
        while(true){
            std::cout << prompt << " [Y/y] Да, [N/n] Отмена: ";

            std::string answer;

            if(!std::getline(std::cin, answer))
                return false;

            if(answer == "Y" || answer == "y"){
                return true;
            }
            if(answer == "N" || answer == "n" || answer == "назад"){
                return false;
            }
            else{
                std::cout << "Некорректный ввод. Введите Y или N." << std::endl;
                std::cout << std::endl;
            }
        }
    }
}

ConsoleMenu::ConsoleMenu(Cinema& cinema) : cinema_(cinema){}

void ConsoleMenu::addHall(){
    std::cout << "Добавление зала." << std::endl;
    std::cout << "Для отмены введите 'назад'." << std::endl;
    std::cout << std::endl;

    std::string name;

    while(true){
        std::cout << "Название зала: ";

        if(!std::getline(std::cin, name))
            return;
        
        if(name == "назад"){
            printHallsMenu();
            std::cout << "Добавление зала отменено." << std::endl;
            std::cout << std::endl;
            return;
        }

        if(name.find_first_not_of(" \t\r\n\f\v") == std::string::npos){
            std::cout << "Название не должно быть пустым." << std::endl;
            continue;
        }

        break;
    }

    const auto rowCount = readPositiveInt("Количество рядов: ");

    if(!rowCount){
        if(std::cin){
            printHallsMenu();
            std::cout << "Добавление зала отменено." << std::endl;
            std::cout << std::endl;
        }
        return;
    }

    const auto seatsPerRow = readPositiveInt("Количество мест в ряду: ");

    if(!seatsPerRow){
        if(std::cin){
            printHallsMenu();
            std::cout << "Добавление зала отменено." << std::endl;
            std::cout << std::endl;
        }
        return;
    }

    try{
        Hall hall = cinema_.addHall(name, *rowCount, *seatsPerRow);
        
        printHallsMenu();
        std::cout << "Зал добавлен. ID: " << hall.getId() << std::endl;
        std::cout << std::endl;
    }
    catch(const std::exception& error){
        printHallsMenu();
        std::cout << "Не удалось добавить зал: " << error.what() << std::endl;
        std::cout << std::endl;
    }
    
}

void ConsoleMenu::deleteHall(){
    std::cout << "Удаление зала." << std::endl;
    std::cout << "Для отмены введите 'назад'." << std::endl;
    std::cout << std::endl;

    const auto hallId = readPositiveInt("ID зала: ");

    if(!hallId){
        if(std::cin){
            printHallsMenu();
            std::cout << "Удаление зала отменено." << std::endl;
            std::cout << std::endl;
        }
        return;
    }
    
    try{
        Hall hall = cinema_.getHall(*hallId);

        std::cout << "Выбран зал: "
                << hall.getId()
                << " | "
                << hall.getName()
                << " | "
                << hall.getRowCount()
                << " рядов | "
                << hall.getSeatsPerRow()
                << " мест в ряду" << std::endl;

        std::string confirm;

        while(true){
            std::cout << "Удалить этот зал? [Y/y] Да, [N/n] Отмена: ";

            if(!std::getline(std::cin, confirm))
                return;

            if(confirm == "N" || confirm == "n" || confirm == "назад"){
                if(std::cin){
                    printHallsMenu();
                    std::cout << "Удаление зала отменено." << std::endl;
                    std::cout << std::endl;
                }
                return;
            }
            else if(confirm == "Y" || confirm == "y")
                break;
            else{
                std::cout << "Некорректный ввод" << std::endl;
                std::cout << std::endl;
                continue;
            }
        }

        cinema_.deleteHall(*hallId);
        printHallsMenu();
        std::cout << "Зал успешно удалён." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::out_of_range&){
        printHallsMenu();
        std::cout << "Зал с указанным ID не найден." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::logic_error&){
        printHallsMenu();
        std::cout << "Нельзя удалить зал: для него существуют сеансы." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::exception& error){
        printHallsMenu();
        std::cout << "Не удалось удалить зал: " << error.what() << std::endl << std::endl;
    }

}

void ConsoleMenu::showHallLayout(){
    std::cout << "Просмотр схемы зала." << std::endl;
    std::cout << "Для отмены введите 'назад'." << std::endl;
    std::cout << std::endl;

    const auto hallId = readPositiveInt("ID зала: ");

    if(!hallId){
        if(std::cin){
            std::cout << "Просмотр схемы зала отменён." << std::endl;
            std::cout << std::endl;
        }
        return;
    }

    try{
        Hall hall = cinema_.getHall(*hallId);

        std::cout << std::endl;
        std::cout << "Зал " << hall.getId() << " - " << hall.getName() << std::endl;
        std::cout << std::endl;
        std::cout << "------------ ЭКРАН -------------" << std::endl;
        std::cout << std::endl;

        for(int row = 1; row <= hall.getRowCount(); row++){
            std::cout << "Ряд " << row << " ";

            for(int number = 1; number <= hall.getSeatsPerRow(); number++){
                std::cout << "[" << number << "] ";
            }

            std::cout << std::endl;
        }
        std::cout << std::endl;
        std::cout << "Показано расположение мест. ";
        std::cout << "Занятость доступна в выбранном сеансе." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::out_of_range&){
        std::cout << "Зал с указанным ID не найден." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::exception& error){
        std::cout << "Не удалось показать схему зала: " << error.what() << std::endl << std::endl;
    }

}

void ConsoleMenu::showHalls(){
    const auto halls = cinema_.getHalls();

    if(halls.empty()){
        std::cout << "Залы пока не добавлены." << std::endl;
        return;
    }

    std::cout << "ID | Название | Рядов | Мест в ряду" << std::endl;
    std::cout << std::endl;
    
    for(const Hall& hall : halls){
        std::cout 
            << hall.getId()
            << " | "
            << hall.getName()
            << " | "
            << hall.getRowCount()
            << " | "
            << hall.getSeatsPerRow()
            << std::endl;
    }
    std::cout << std::endl;
}

void ConsoleMenu::runHallsMenu(){
    bool firstRun = true;
    while(true){
        if(firstRun){
            printHallsMenu();
            firstRun = false;
        }

        std::cout << "Введите номер команды: ";

        std::string command;
        if(!std::getline(std::cin, command))
            return;
        
        if(command == "1"){
            printHallsMenu();
            try{
                showHalls();
            }
            catch(const std::exception& error){
                std::cout << "Не удалось получить список залов" << error.what() << std::endl;
            }
        }
        else if(command == "2"){
            printHallsMenu();
            addHall();

            if(!std::cin)
                return;
        }
        else if(command == "3"){
            printHallsMenu();
            showHallLayout();

            if(!std::cin)
                return;
        }
        else if(command == "4"){
            printHallsMenu();
            deleteHall();

            if(!std::cin)
                return;
        }
        else if(command == "0"){
            printMainMenu();
            std::cout << "Возврат в главное меню..." << std::endl;
            std::cout << std::endl;
            return;
        }
        else{
            printHallsMenu();
            std::cout << "Неизвестная команда. Введите число от 0 до 4." << std::endl;
            std::cout << std::endl;
        }
    }
}

void ConsoleMenu::addSession(){
    std::cout << "Добавление сеанса." << std::endl;
    std::cout << "Для отмены введите 'назад'." << std::endl;
    std::cout << std::endl;

    std::string name;

    while(true){
        std::cout << "Название фильма: ";

        if(!std::getline(std::cin, name))
            return;
        
        if(name == "назад"){
            printSessionsMenu();
            std::cout << "Добавление сеанса отменено." << std::endl;
            std::cout << std::endl;
            return;
        }

        if(name.find_first_not_of(" \t\r\n\f\v") == std::string::npos){
            std::cout << "Название не должно быть пустым." << std::endl;
            continue;
        }

        break;
    }

    std::optional<int> hallId;

    while(true){
        hallId = readPositiveInt("ID зала: ");

        if(!hallId){
            if(std::cin){
                printSessionsMenu();
                std::cout << "Добавление сеанса отменено." << std::endl;
                std::cout << std::endl;
            }
            return;
        }

        try{
            Hall hall = cinema_.getHall(*hallId);
            
            std::cout << std::endl;
            std::cout << "Выбран зал: "
                << hall.getId()
                << " | "
                << hall.getName()
                << std::endl;
            std::cout << std::endl;

            break;
        }
        catch(const std::out_of_range&){
            std::cout << "Зал с указанным ID не найден. Попробуйте другой ID." << std::endl;
        }
        catch(const std::exception& error){
            std::cout << "Не удалось получить зал: " << error.what() << std::endl;
            std::cout << std::endl;
            return;
        }
    }

    const auto startsAt = readDateTime("Начало сеанса");

    if(!startsAt){
        if(std::cin){
            printSessionsMenu();
            std::cout << "Добавление сеанса отменено." << std::endl;
            std::cout << std::endl; 
        }
        return;
    }

    std::optional<DateTime> endsAt;

    while(true){
        endsAt = readDateTime("Окончание сеанса");

        if(!endsAt){
            if(std::cin){
                printSessionsMenu();
                std::cout << "Добавление сеанса отменено." << std::endl;
                std::cout << std::endl; 
            }
            return;
        }

        if(!(*startsAt < *endsAt)){
            std::cout << "Окончание должно быть позже начала сеанса." << std::endl;
            continue;
        }

        break;
    }

    try{
        Session session = cinema_.addSession(name, *hallId, *startsAt, *endsAt);

        printSessionsMenu();
        std::cout << "Сеанс добавлен. ID: " << session.getId() << std::endl;
        std::cout << std::endl;
    }
    catch(const std::exception& error){
        printSessionsMenu();
        std::cout << "Не удалось добавить сеанс: " << error.what() << std::endl;
        std::cout << std::endl;
    }

}

void ConsoleMenu::showSessionLayout(const Session& session, const Hall& hall){

    const auto tickets = cinema_.getTickets(session.getId());

    std::cout << std::endl;
    std::cout << "------------ ЭКРАН -------------" << std::endl;
    std::cout << std::endl;

    std::cout << "      ";

    for(int number = 1; number <= hall.getSeatsPerRow(); ++number){
        std::cout << " " << number << "  ";
    }

    std::cout << std::endl;

    for(int row = 1; row <= hall.getRowCount(); row++){
        std::cout << "Ряд " << row << " ";

        for(int number = 1; number <= hall.getSeatsPerRow(); number++){
            std::string mark = "[.]";

            for(const Ticket& ticket : tickets){
                if(ticket.getStatus() == TicketStatus::Cancelled)
                    continue;
                
                if(ticket.getSeat().getRow() == row && ticket.getSeat().getNumber() == number){
                    if(ticket.getStatus() == TicketStatus::Reserved)
                        mark = "[Б]";
                    else if(ticket.getStatus() == TicketStatus::Sold)
                        mark = "[П]";

                    break;
                }
            }

            std::cout << mark << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
    std::cout << "[.] — свободно, " << "[Б] — забронировано, " << "[П] — продано." << std::endl;
    std::cout << std::endl;
}

void ConsoleMenu::reserveSeat(int sessionId){
    std::cout << "Бронирование места." << std::endl;
    std::cout << "Для отмены введите 'назад'." << std::endl;
    std::cout << std::endl;

    Session session = cinema_.getSession(sessionId);
    Hall hall = cinema_.getHall(session.getHallId());

    try{

        std::optional<int> row;
        std::optional<int> number;

        while(true){
            row = readPositiveInt("Ряд: ");

            if(!row){
                if(std::cin){
                    printSessionCard(session, hall);

                    showSessionLayout(session, hall);

                    printSessionTicketsMenu();
                    std::cout << "Бронирование отменено." << std::endl;
                    std::cout << std::endl;
                }
                return;
            }

            if(*row > hall.getRowCount()){
                std::cout << "В этом зале ряды от 1 до " << hall.getRowCount() 
                          << ". Повторите попытку." << std::endl;
                std::cout << std::endl;
                continue;
            }

            break;
        }

        while(true){
            number = readPositiveInt("Номер места: ");

            if(!number){
                if(std::cin){
                    printSessionCard(session, hall);

                    showSessionLayout(session, hall);

                    printSessionTicketsMenu();
                    std::cout << "Бронирование отменено." << std::endl;
                    std::cout << std::endl;
                }
                return;
            }

            if(*number > hall.getSeatsPerRow()){
                std::cout << "В этом зале количество мест в ряду от 1 до " << hall.getSeatsPerRow() 
                          << ". Повторите попытку." << std::endl;
                std::cout << std::endl;
                continue;
            }

            break;
        }

        Seat seat{*row, *number};

        std::cout << std::endl
            << "Сеанс: "
            << session.getId()
            << " | "
            << session.getFilmTitle()
            << " | "
            << hall.getName()
            << " | "
            << session.getStartsAt().getDateTime()
            << std::endl;
        std::cout << std::endl;

        const bool confirmed = confirmAction("Забронировать выбранное место?");

        if(!std::cin)
            return;

        if(!confirmed){
            printSessionCard(session, hall);

            showSessionLayout(session, hall);

            printSessionTicketsMenu();
            std::cout << "Бронирование отменено. Билет не создан." << std::endl;
            std::cout << std::endl;
            return;
        }

        Ticket ticket = cinema_.reserveSeat(sessionId, seat);

        printSessionCard(session, hall);

        showSessionLayout(session, hall);

        printSessionTicketsMenu();

        std::cout << "Место забронировано. Номер билета: " << ticket.getId() << std::endl;
        std::cout << std::endl;

    }
    catch(const std::exception& error){
        printSessionCard(session, hall);

        showSessionLayout(session, hall);

        printSessionTicketsMenu();
        std::cout << "Не удалось забронировать место: " << error.what() << std::endl;
        std::cout << std::endl;
    }
}

void ConsoleMenu::openSession(){
    std::cout << "Просмотр сеанса." << std::endl;
    std::cout << "Для отмены введите 'назад'." << std::endl;
    std::cout << std::endl;

    const auto sessionId = readPositiveInt("ID сеанса: ");

    if(!sessionId){
        if(std::cin){
            printSessionsMenu();
            std::cout << "Просмотр сеанса отменен." << std::endl;
            std::cout << std::endl;
        }
        return;
    }
    
    try{
        Session session = cinema_.getSession(*sessionId);
        Hall hall = cinema_.getHall(session.getHallId());

        bool first_run = true;

        while(true){

            if(first_run){
                printSessionCard(session, hall);

                showSessionLayout(session, hall);

                printSessionTicketsMenu();

                first_run = false;
            }

            std::cout << "Введите номер команды: ";

            std::string command;
            if(!std::getline(std::cin, command))
                return;

            if(command == "0" || command == "назад"){
                printSessionsMenu();
                std::cout << "Просмотр сеанса отменен." << std::endl;
                std::cout << std::endl; 
                return;
            }
            else if(command == "1"){
                printSessionCard(session, hall);

                showSessionLayout(session, hall);
                
                printSessionTicketsMenu();

                reserveSeat(session.getId());

                if(!std::cin)
                    return;
    
            }
            else if(command == "2"){
                showSessionTickets(session.getId());

                if(!std::cin)
                    return;
            }
            else{
                printSessionCard(session, hall);

                showSessionLayout(session, hall);
                
                printSessionTicketsMenu();
                std::cout << "Неизвестная команда. Введите число от 0 до 2." << std::endl;
                std::cout << std::endl;
            }
        }



    }
    catch(const std::out_of_range&){
        printSessionsMenu();
        std::cout << "Сеанс с указанным ID не найден." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::exception& error){
        printSessionsMenu();
        std::cout << "Не удалось открыть сеанс: " << error.what() << std::endl;
        std::cout << std::endl;
    }
}

void ConsoleMenu::deleteSession(){
    std::cout << "Удаление сеанса." << std::endl;
    std::cout << "Для отмены введите 'назад'." << std::endl;
    std::cout << std::endl;

    const auto sessionId = readPositiveInt("ID сеанса: ");

    if(!sessionId){
        if(std::cin){
            printSessionsMenu();
            std::cout << "Удаление сеанса отменено." << std::endl;
            std::cout << std::endl;
        }
        return;
    }
    
    try{
        Session session = cinema_.getSession(*sessionId);
        Hall hall = cinema_.getHall(session.getHallId());

        std::cout << "Выбран сеанс: "
                << session.getId()
                << " | "
                << session.getFilmTitle()
                << " | "
                << hall.getId()
                << " | "
                << hall.getName()
                << " | "
                << session.getStartsAt().getDateTime()
                << " | "
                << session.getEndsAt().getDateTime()
                << std::endl;

        std::string confirm;

        while(true){
            std::cout << "Удалить этот сеанс? [Y/y] Да, [N/n] Отмена: ";

            if(!std::getline(std::cin, confirm))
                return;

            if(confirm == "N" || confirm == "n" || confirm == "назад"){
                if(std::cin){
                    printSessionsMenu();
                    std::cout << "Удаление сеанса отменено." << std::endl;
                    std::cout << std::endl;
                }
                return;
            }
            else if(confirm == "Y" || confirm == "y")
                break;
            else{
                std::cout << "Некорректный ввод" << std::endl;
                std::cout << std::endl;
                continue;
            }
        }

        cinema_.deleteSession(*sessionId);
        printSessionsMenu();
        std::cout << "Сеанс успешно удалён." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::out_of_range&){
        printSessionsMenu();
        std::cout << "Сеанс с указанным ID не найден." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::logic_error&){
        printSessionsMenu();
        std::cout << "Нельзя удалить сеанс: для него существуют билеты, включая отмененные." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::exception& error){
        printSessionsMenu();
        std::cout << "Не удалось удалить сеанс: " << error.what() << std::endl << std::endl;
    }
}

void ConsoleMenu::showSessions(){
    SessionFilter filter;
    std::string hallIdText;

    while(true){
        std::cout << "ID зала (Enter — все залы, 'назад' — отмена): ";

        if(!std::getline(std::cin, hallIdText))
            return;
        
        if(hallIdText == "назад")
            return;

        if(hallIdText.empty())
            break;

        try{

            std::size_t processed = 0;
            int hallId = std::stoi(hallIdText, &processed);

            if(processed != hallIdText.size()){
                std::cout << "Введите ID без лишних символов" << std::endl;
                continue;
            }
            if(hallId <= 0){
                std::cout << "ID должно быть положительным." << std::endl;
                continue;
            }

            filter.hallId = hallId;
            break;
        }
        catch(const std::invalid_argument&){
            std::cout << "Введите целое положительное число" << std::endl;
        }
        catch(const std::out_of_range&){
            std::cout << "Число слишком большое" << std::endl;
        }

    }   

    std::string dateTime;

    while(true){
        std::cout << "Дата начала YYYY-MM-DD (Enter — любая дата, 'назад' — отмена): ";

        if(!std::getline(std::cin, dateTime))
            return;
        
        if(dateTime == "назад")
            return;

        if(dateTime.empty())
            break;

        try{

            filter.startsOn = DateTime::fromString(dateTime + " 00:00");
            break;
        }
        catch(const std::invalid_argument&){
            std::cout << "Введите существующую дату в формате YYYY-MM-DD.\n";
        }

    }

    std::string filmTitle;

    std::cout << "Часть названия фильма (Enter — любое название, 'назад' — отмена): ";

    if(!std::getline(std::cin, filmTitle)){
        return;
    }

    if(filmTitle == "назад")
        return;

    if(!filmTitle.empty())
        filter.filmTitle = filmTitle;

    const auto sessions = cinema_.getSessions(filter);

    if(sessions.empty()){
        std::cout << "Сеансы по выбранным условиям не найдены." << std::endl;
        std::cout << std::endl;
        return;
    }

    std::cout << std::endl;

    std::cout << "ID | Фильм | ID зала | Название зала | Начало | Окончание" << std::endl;

    std::cout << std::endl;
    
    for(const Session& session : sessions){
        Hall hall = cinema_.getHall(session.getHallId());
        std::cout 
            << session.getId()
            << " | "
            << session.getFilmTitle()
            << " | "
            << hall.getId()
            << " | "
            << hall.getName()
            << " | "
            << session.getStartsAt().getDateTime()
            << " | "
            << session.getEndsAt().getDateTime()
            << std::endl;
    }
    std::cout << std::endl;
}

void ConsoleMenu::runSessionsMenu(){
    bool firstRun = true;
    while(true){
        if(firstRun){
            printSessionsMenu();
            firstRun = false;
        }

        std::cout << "Введите номер команды: ";

        std::string command;
        if(!std::getline(std::cin, command))
            return;
        
        if(command == "1"){
            printSessionsMenu();
            try{
                showSessions();
            }
            catch(const std::exception& error){
                std::cout << "Не удалось получить расписание: " << error.what() << std::endl;
                std::cout << std::endl;
            }

            if(!std::cin){
                return;
            }
        }
        else if(command == "2"){
            printSessionsMenu();
            addSession();

            if(!std::cin)
                return;
        }
        else if(command == "3"){
            printSessionsMenu();
            openSession();

            if(!std::cin)
                return;
        }
        else if(command == "4"){
            printSessionsMenu();
            deleteSession();

            if(!std::cin)
                return;
        }
        else if(command == "0"){
            printMainMenu();
            std::cout << "Возврат в главное меню..." << std::endl;
            std::cout << std::endl;
            return;
        }
        else{
            printSessionsMenu();
            std::cout << "Неизвестная команда. Введите число от 0 до 4." << std::endl;
            std::cout << std::endl;
        }
    }
}

void ConsoleMenu::openTicket(){
    std::cout << "Просмотр билета." << std::endl;
    std::cout << "Для отмены введите 'назад'." << std::endl;
    std::cout << std::endl;

    const auto ticketId = readPositiveInt("ID билета: ");

    if(!ticketId){
        if(std::cin){
            printTicketsMenu();
            std::cout << "Просмотр билета отменен." << std::endl;
            std::cout << std::endl;
        }
        return;
    }

    bool first_run = true;
    
    try{
        Ticket ticket = cinema_.getTicket(*ticketId);
        Session session = cinema_.getSession(ticket.getSessionId());
        Hall hall = cinema_.getHall(session.getHallId());

        while(true){

            if(first_run){
                printTicketMenu(ticket, session, hall);

                first_run = false;
            }

            std::cout << "Введите номер команды: ";

            std::string command;
            if(!std::getline(std::cin, command))
                return;
            
            if(command == "0"){
                printTicketsMenu();
                std::cout << "Возврат в меню билетов..." << std::endl;
                std::cout << std::endl;
                return;
            }
            else if(command == "1" || command == "2"){
                if(ticket.getStatus() != TicketStatus::Reserved){
                    printTicketMenu(ticket, session, hall);

                    std::cout << "Операция недоступна: билет " << ticketStatusLabel(ticket.getStatus());
                    std::cout << ". Доступен только возврат - 0" << std::endl;
                    std::cout << std::endl;
                    continue;
                }

                if(command == "1"){
                    const bool confirmed = confirmAction("Подтвердить выкуп билета?");

                    if(!std::cin)
                        return;

                    if(!confirmed){
                        printTicketMenu(ticket, session, hall);

                        std::cout << "Выкуп отменён. Бронь сохранена" << std::endl;
                        std::cout << std::endl;
                        continue;
                    }

                    try{
                        ticket = cinema_.sellTicket(ticket.getId());

                        printTicketMenu(ticket, session, hall);
                        std::cout << "Выкуп подтверждён." << std::endl;
                        std::cout << std::endl;
                    }
                    catch(const std::exception& error){
                        printTicketMenu(ticket, session, hall);
                        std::cout << "Не удалось подтвердить выкуп: " << error.what() << std::endl;
                        std::cout << std::endl;
                    }
                }
                else{
                    const bool confirmed = confirmAction("Отменить бронирование билета?");

                    if(!std::cin)
                        return;

                    if(!confirmed){
                        printTicketMenu(ticket, session, hall);

                        std::cout << "Операция отменена. Бронь сохранена" << std::endl;
                        std::cout << std::endl;
                        continue;
                    }

                    try{
                        ticket = cinema_.cancelTicket(ticket.getId());

                        printTicketMenu(ticket, session, hall);
                        std::cout << "Бронирование отменено. Место освобождено." << std::endl;
                        std::cout << std::endl;
                    }
                    catch(const std::exception& error){
                        printTicketMenu(ticket, session, hall);
                        std::cout << "Не удалось отменить бронирование: " << error.what() << std::endl;
                        std::cout << std::endl;
                    }
                }
            }
            else{
                printTicketMenu(ticket, session, hall);

                std::cout << "Неизвестная команда. Выберите доступное действие." << std::endl;
                std::cout << std::endl;
            }
        }
    }
    catch(const std::out_of_range&){
        printTicketsMenu();
        std::cout << "Билет с указанным номером не найден." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::exception& error){
        printTicketsMenu();
        std::cout << "Не удалось открыть билет: " << error.what() << std::endl;
        std::cout << std::endl;
    }
}

void ConsoleMenu::showSessionTickets(int sessionId){
    Session session = cinema_.getSession(sessionId);
    Hall hall = cinema_.getHall(session.getHallId());

    TicketFilter filter;

    bool first_run = true;

    std::cout << std::endl;
    std::cout << "Сеанс " << session.getId()
        << " | " << session.getFilmTitle()
        << " | " << hall.getName()
        << " | " << session.getStartsAt().getDateTime()
        << std::endl;

    while(true){

        if(first_run){
            printTicketStatusMenu();

            first_run = false;
        }

        std::cout << "Введите номер команды: ";

        std::string command;
        if(!std::getline(std::cin, command))
            return;

        if(command == "1")
            break;
        else if(command == "2"){
            filter.status = TicketStatus::Reserved;
            break;
        }
        else if(command == "3"){
            filter.status = TicketStatus::Sold;
            break;
        }
        else if(command == "4"){
            filter.status = TicketStatus::Cancelled;
            break;
        }
        else if(command == "0" || command == "назад"){
            return;
        }
        else{
            printTicketStatusMenu();
            std::cout << "Неизвестная команда. Введите число от 0 до 4." << std::endl;
            std::cout << std::endl;
        }

    }

    const auto tickets = cinema_.getTickets(sessionId, filter);

    if(tickets.empty()){
        std::cout << "Билеты по выбранным условиям/сессии не найдены." << std::endl;
        std::cout << std::endl;
        return;
    }

    std::cout << std::endl;
    std::cout << "ID | Ряд | Место | Статус" << std::endl;
    std::cout << std::endl;

    for(const Ticket&ticket : tickets){
        std::cout << ticket.getId()
            << " | "
            << ticket.getSeat().getRow()
            << " | "
            << ticket.getSeat().getNumber()
            << " | "
            << ticketStatusLabel(ticket.getStatus())
            << std::endl;
    }
    std::cout << std::endl;
}

void ConsoleMenu::showTickets(){
    std::cout << "Билеты сеанса." << std::endl;
    std::cout << "Для отмены введите 'назад'." << std::endl;
    std::cout << std::endl;

    const auto sessionId = readPositiveInt("ID сеанса: ");

    if(!sessionId){
        if(std::cin){
            printTicketsMenu();
            std::cout << "Просмотр билетов сеанса отменён." << std::endl;
            std::cout << std::endl;
        }
        return;
    }

    try{
        cinema_.getSession(*sessionId);
        showSessionTickets(*sessionId);
    }
    catch(const std::out_of_range&){
        printTicketsMenu();
        std::cout << "Сеанс с указанным ID не найден." << std::endl;
        std::cout << std::endl;
    }
    catch(const std::exception& error){
        printTicketsMenu();
        std::cout << "Не удалось получить билеты сеанса: " << error.what() << std::endl;
        std::cout << std::endl;
    }
}

void ConsoleMenu::runTicketsMenu(){
    bool firstRun = true;
    while(true){
        if(firstRun){
            printTicketsMenu();
            firstRun = false;
        }

        std::cout << "Введите номер команды: ";

        std::string command;
        if(!std::getline(std::cin, command))
            return;
        
        if(command == "1"){
            printTicketsMenu();
            openTicket();

            if(!std::cin){
                return;
            }
        }
        else if(command == "2"){
            printTicketsMenu();
            showTickets();

            if(!std::cin)
                return;
        }
        else if(command == "0"){
            printMainMenu();
            std::cout << "Возврат в главное меню..." << std::endl;
            std::cout << std::endl;
            return;
        }
        else{
            printTicketsMenu();
            std::cout << "Неизвестная команда. Введите число от 0 до 2." << std::endl;
            std::cout << std::endl;
        }
    }
}

void ConsoleMenu::run(){
    bool firstRun = true;
    while(true){
        if(firstRun){
            printMainMenu();
            firstRun = false;
        }
        std::cout << "Введите номер команды: ";

        std::string command;
        if(!std::getline(std::cin, command))
            return;
        
        if(command == "1"){
            runHallsMenu();

            if(!std::cin)
                return;
        }
        else if(command == "2"){
            runSessionsMenu();

            if(!std::cin)
                return;

        }
        else if(command == "3"){
            runTicketsMenu();

            if(!std::cin){
                return;
            }

        }
        else if(command == "0"){
            printMainMenu();
            std::cout << "Выход..." << std::endl;
            std::cout << std::endl;
            return;
        }
        else{
            printMainMenu();
            std::cout << "Неизвестная команда. Введите число от 0 до 3." << std::endl;
            std::cout << std::endl;
        }
    }
}
