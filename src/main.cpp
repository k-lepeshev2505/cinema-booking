#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <exception>
#include <memory>
#include <string>
#include <stdexcept>

#include "PostgresStorage.h"
#include "Cinema.h"
#include "ConsoleMenu.h"

void printRepeatConnectionMenu(){
        // std::cout << std::endl;
        std::cout << "[1] Повторить подключение" << std::endl;
        std::cout << "[0] Выход" << std::endl;
        std::cout << std::endl;
    }

int main(void){
    #ifdef _WIN32
        if(!SetConsoleOutputCP(CP_UTF8)){
            std::cerr << "Cannot set console output encoding\n";
            return 1;
        }
        if(!SetConsoleCP(CP_UTF8)){
            std::cerr << "Cannot set console input encoding\n";
            return 1;
        }
    #endif

    try{
        std::unique_ptr<PostgresStorage> storage;
        while(true){
            try{
                storage = std::make_unique<PostgresStorage>(
                    "host=127.0.0.1 port=5432 "
                    "dbname=cinema_booking connect_timeout=5"
                );

                break;
            }
            catch(const std::runtime_error& error){
                std::cout << "Не удалось подключиться к базе данных." << std::endl;
                std::cout << "Причина: " << error.what() << std::endl;
                std::cout << std::endl;
            }

            bool first_run = true;

            while(true){
                if(first_run){
                    printRepeatConnectionMenu();

                    first_run = false;
                }

                std::cout << "Введите номер команды: ";

                std::string command;
                if(!std::getline(std::cin, command))
                    return 0;
                
                if(command == "0"){
                    printRepeatConnectionMenu();
                    std::cout << "Выход..." << std::endl;
                    std::cout << std::endl;
                    return 0;
                }
                else if(command == "1")
                    break;
                else{
                    printRepeatConnectionMenu();

                    std::cout << "Неизвестная команда. Введите число от 0 до 1." << std::endl;
                    std::cout << std::endl;
                }
            }

        }

        Cinema cinema{*storage};
        ConsoleMenu menu{cinema};

        menu.run();
    }
    catch(const std::exception& error){
        std::cerr << error.what() << std::endl;
        return 1;
    }

    return 0;
}