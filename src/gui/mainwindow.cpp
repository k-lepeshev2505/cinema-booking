#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "guihelpers.h"
#include <QStatusBar>
#include "dialogs/halllistdialog.h"
#include "dialogs/addhalldialog.h"
#include "dialogs/halllayoutdialog.h"
#include "dialogs/sessionlistdialog.h"
#include "dialogs/addsessiondialog.h"
#include "dialogs/ticketsearchdialog.h"

using namespace Gui;

MainWindow::MainWindow(Cinema& cinema, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , cinema_(cinema)
{
    ui->setupUi(this);

    ui->pagesStack->setCurrentWidget(ui->mainMenuPage);

    bindPage(ui->hallsButton, ui->hallsPage);
    bindPage(ui->sessionsButton, ui->sessionsPage);
    bindPage(ui->ticketsButton, ui->ticketsPage);

    bindPage(ui->hallsBackButton, ui->mainMenuPage);
    bindPage(ui->sessionsBackButton, ui->mainMenuPage);
    bindPage(ui->ticketsBackButton, ui->mainMenuPage);

    connect(ui->exitButton, &QPushButton::clicked, this, &QWidget::close);

    bindAction(ui->showHallsButton, &MainWindow::showHalls);
    bindAction(ui->addHallButton, &MainWindow::addHall);
    bindAction(ui->showHallLayoutButton, &MainWindow::showHallLayout);
    bindAction(ui->deleteHallButton, &MainWindow::deleteHall);

    bindAction(ui->showSessionsButton, &MainWindow::showSessions);
    bindAction(ui->addSessionButton, &MainWindow::addSession);
    bindAction(ui->openSessionButton, &MainWindow::openSession);
    bindAction(ui->deleteSessionButton, &MainWindow::deleteSession);

    bindAction(ui->openTicketButton, &MainWindow::openTicket);
    bindAction(ui->showTicketsButton, &MainWindow::showTickets);

    statusBar()->showMessage(QStringLiteral("Подключение к PostgreSQL установлено"));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::bindPage(QPushButton* button, QWidget* page){
    connect(button, &QPushButton::clicked, this, [this, page]{
        ui->pagesStack->setCurrentWidget(page);
    });
}

void MainWindow::bindAction(QPushButton* button, void (MainWindow::*action)()){
    connect(button, &QPushButton::clicked, this, [this, action]{
        safely(this, [this, action]{
            (this->*action)();
        });
    });
}

void MainWindow::showHalls() {
    HallListDialog dialog(this);
    dialog.run(cinema_);
}

void MainWindow::addHall() {
    AddHallDialog dialog(this);
    dialog.run(cinema_);
}

void MainWindow::showHallLayout() {
    const std::optional<int> id = chooseHall(cinema_, this);

    if(!id)
        return;

    HallLayoutDialog dialog(this);
    dialog.run(cinema_.getHall(*id));
}

void MainWindow::showSessions() {
    SessionListDialog dialog(this);
    dialog.run(cinema_);
}

void MainWindow::addSession() {
    AddSessionDialog dialog(this);
    dialog.run(cinema_);
}

void MainWindow::openSession() {
    const std::optional<int> id = chooseSession(cinema_, this);

    if(id)
        showSession(cinema_, *id, this);
}

void MainWindow::openTicket() {
    TicketSearchDialog dialog(this);
    const std::optional<int> id = dialog.choose();

    if(id)
        showTicket(cinema_, *id, this);
}

void MainWindow::showTickets() {
    const std::optional<int> id = chooseSession(cinema_, this);

    if(id)
        showSessionTickets(cinema_, *id, this);
}

void MainWindow::deleteHall() {
    const std::optional<int> id = chooseHall(cinema_, this);

    if(!id)
        return;
    const Hall hall = cinema_.getHall(*id);

    if(!confirm(this, QStringLiteral("Удалить зал %1?").arg(hallText(hall))))
        return;

    cinema_.deleteHall(*id);
    info(this, QStringLiteral("Зал удалён."));
}

void MainWindow::deleteSession() {
    const std::optional<int> id = chooseSession(cinema_, this);

    if(!id)
        return;

    const Session session = cinema_.getSession(*id);

    if(!confirm(this, QStringLiteral("Удалить сеанс?\n%1").arg(sessionText(session, cinema_.getHall(session.getHallId())))))
        return;

    cinema_.deleteSession(*id);
    info(this, QStringLiteral("Сеанс удалён."));
}
