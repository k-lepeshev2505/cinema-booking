#pragma once

#include <QMainWindow>
#include "Cinema.h"

namespace Ui { class MainWindow; }

class QPushButton;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(Cinema& cinema, QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow* ui;
    Cinema& cinema_;

    void bindPage(QPushButton* button, QWidget* page);
    void bindAction(QPushButton* button, void (MainWindow::*action)());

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
};
