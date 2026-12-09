#include "ticketdialog.h"
#include "ui_ticketdialog.h"
#include "guihelpers.h"

using namespace Gui;

TicketDialog::TicketDialog(QWidget* parent)
    : QDialog(parent), ui_(std::make_unique<Ui::TicketDialog>()){
    ui_->setupUi(this);
}

TicketDialog::~TicketDialog() = default;

void TicketDialog::displayTicket(Cinema& cinema, const Ticket& ticket){
    QLabel* label = ui_->detailsLabel;
    QPushButton* sell = ui_->sellButton;
    QPushButton* cancel = ui_->cancelButton;

    const Session session = cinema.getSession(ticket.getSessionId());
    const Hall hall = cinema.getHall(session.getHallId());

    label->setText(QStringLiteral("Билет №%1\n%2\nРяд: %3\nМесто: %4\nСтатус: %5")
        .arg(ticket.getId()).arg(sessionText(session, hall)).arg(ticket.getSeat().getRow())
        .arg(ticket.getSeat().getNumber()).arg(statusText(ticket.getStatus())));

    const bool reserved = ticket.getStatus() == TicketStatus::Reserved;
    sell->setEnabled(reserved); cancel->setEnabled(reserved);
}

void TicketDialog::sellTicket(Cinema& cinema, int ticketId){
    if(!confirm(this, QStringLiteral("Подтвердить выкуп билета?")))
        return;

    const Ticket ticket = cinema.sellTicket(ticketId);
    info(this, QStringLiteral("Выкуп подтверждён."));
    displayTicket(cinema, ticket);
}

void TicketDialog::cancelTicket(Cinema& cinema, int ticketId){
    if(!confirm(this, QStringLiteral("Отменить бронирование?")))
        return;

    const Ticket ticket = cinema.cancelTicket(ticketId);
    info(this, QStringLiteral("Бронь отменена. Место освобождено."));
    displayTicket(cinema, ticket);
}

void TicketDialog::run(Cinema& cinema, int ticketId){
    Cinema& cinema_ = cinema;
    TicketDialog& dialog = *this;
    QPushButton* sell = ui_->sellButton;
    QPushButton* cancel = ui_->cancelButton;

    connect(sell, &QPushButton::clicked, &dialog, [&]{
        safely(&dialog, [&]{sellTicket(cinema_, ticketId); });
    });

    connect(cancel, &QPushButton::clicked, &dialog, [&]{
        safely(&dialog, [&]{cancelTicket(cinema_, ticketId); });
    });

    displayTicket(cinema_, cinema_.getTicket(ticketId));
    dialog.exec();
}
