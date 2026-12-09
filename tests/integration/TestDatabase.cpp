#include "TestDatabase.h"
#include <libpq-fe.h>
#include <memory>
#include <stdexcept>
#include <fstream>
#include <sstream>

namespace{
    void executeTestCommand(PGconn* connection, const char* sql){
        std::unique_ptr<PGresult, decltype(&PQclear)> result(PQexec(connection, sql), &PQclear);

        if(!result){
            throw std::runtime_error(PQerrorMessage(connection));
        }

        if(PQresultStatus(result.get()) != PGRES_COMMAND_OK){
            throw std::runtime_error(PQresultErrorMessage(result.get()));
        }
    }
}

void prepareTestDatabase(const std::string& connectionInfo){
    char* errorMessage = nullptr;

    std::unique_ptr<PQconninfoOption, decltype(&PQconninfoFree)> options(
        PQconninfoParse(connectionInfo.c_str(), &errorMessage),
        &PQconninfoFree
    );

    std::unique_ptr<char, decltype(&PQfreemem)> parseError(errorMessage, &PQfreemem);

    if(!options){
        throw std::invalid_argument("Invalid test database connection string");
    }

    std::string databaseName;

    for(int i = 0; options.get()[i].keyword != nullptr; i++){
        const PQconninfoOption& option = options.get()[i];

        if(std::string(option.keyword) == "dbname" && option.val != nullptr){
            databaseName = option.val;
            break;
        }
    }

    if(databaseName != "cinema_booking_test"){
        throw std::invalid_argument("Integration checks require dbname=cinema_booking_test");
    }

    std::ifstream schemaFile(CINEMA_TEST_SCHEMA_FILE);

    if(!schemaFile.is_open()){
        throw std::runtime_error("Cannot open test database schema file");
    }

    std::ostringstream schemaBuffer;
    schemaBuffer << schemaFile.rdbuf();

    if(schemaFile.bad() || schemaBuffer.bad()){
        throw std::runtime_error("Cannot read test database schema file");
    }

    const std::string schemaSql = schemaBuffer.str();

    if(schemaSql.empty()){
        throw std::runtime_error("Test database schema file is empty");
    }

    const char* keywords[] = {"dbname", "dbname", nullptr};
    const char* values[] = {connectionInfo.c_str(), "postgres", nullptr};

    std::unique_ptr<PGconn, decltype(&PQfinish)> connection(PQconnectdbParams(keywords, values, 1),&PQfinish);

    if(!connection){
        throw std::runtime_error("Cannot allocate maintenance connection object");
    }

    if(PQstatus(connection.get()) != CONNECTION_OK){
        throw std::runtime_error(PQerrorMessage(connection.get()));
    }

    const char* parameters[] = {databaseName.c_str()};

    std::unique_ptr<PGresult, decltype(&PQclear)> result(
        PQexecParams(
            connection.get(),
            "SELECT 1 FROM pg_catalog.pg_database WHERE datname = $1",
            1,
            nullptr,
            parameters,
            nullptr,
            nullptr,
            0
        ),
        &PQclear
    );

    if(!result){
        throw std::runtime_error(PQerrorMessage(connection.get()));
    }

    if(PQresultStatus(result.get()) != PGRES_TUPLES_OK){
        throw std::runtime_error(PQresultErrorMessage(result.get()));
    }

    if(PQntuples(result.get()) == 0){
        std::unique_ptr<PGresult, decltype(&PQclear)> created(
            PQexec(connection.get(), "CREATE DATABASE cinema_booking_test TEMPLATE template0"),
            &PQclear
        );

        if(!created){
            throw std::runtime_error(PQerrorMessage(connection.get()));
        }

        if(PQresultStatus(created.get()) != PGRES_COMMAND_OK){
            throw std::runtime_error(PQresultErrorMessage(created.get()));
        }
    }

    std::unique_ptr<PGconn, decltype(&PQfinish)> testConnection(PQconnectdb(connectionInfo.c_str()),&PQfinish);

    if(!testConnection){
        throw std::runtime_error("Cannot allocate test connection object");
    }

    if(PQstatus(testConnection.get()) != CONNECTION_OK){
        throw std::runtime_error(PQerrorMessage(testConnection.get()));
    }

    if(std::string(PQdb(testConnection.get())) != "cinema_booking_test"){
        throw std::runtime_error("Connected database is not cinema_booking_test");
    }

    if(PQsetClientEncoding(testConnection.get(), "UTF8") != 0){
        throw std::runtime_error(PQerrorMessage(testConnection.get()));
    }

    executeTestCommand(testConnection.get(), "BEGIN");

    try{
        executeTestCommand(testConnection.get(), "SET LOCAL search_path TO public");

        executeTestCommand(
            testConnection.get(),
            "DROP TABLE IF EXISTS public.tickets, public.sessions, public.halls"
        );

        executeTestCommand(testConnection.get(), schemaSql.c_str());
        executeTestCommand(testConnection.get(), "COMMIT");
    }
    catch(...){
        try{
            executeTestCommand(testConnection.get(), "ROLLBACK");
        }
        catch(...){
            // сохраняем исходную ошибку
        }

        throw;
    }
}
