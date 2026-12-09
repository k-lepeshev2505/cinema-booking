#pragma once

#include <QMainWindow>
#include "Cinema.h"

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(Cinema& cinema, QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow* ui;
    Cinema& cinema_;

    void showHalls();
    void addHall();
    void showHallLayout();
    void deleteHall();
    void showSessions();
    void addSession();
    void openSession();
    void deleteSession();
    void openTicket();
    void showTickets();
    void showSessionTickets(int sessionId, QWidget* parent);
    void showTicket(int ticketId, QWidget* parent);
    void showSession(int sessionId, QWidget* parent);
};
