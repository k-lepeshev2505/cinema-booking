#include "sessiondialog.h"
#include <QList>
#include "ui_sessiondialog.h"
#include "guihelpers.h"

using namespace Gui;

SessionDialog::SessionDialog(QWidget* parent)
    : QDialog(parent), ui_(std::make_unique<Ui::SessionDialog>()){
    ui_->setupUi(this);
}

SessionDialog::~SessionDialog() = default;

void SessionDialog::refreshSeats(Cinema& cinema, int sessionId, const Hall& hall){
    fillSeats(ui_->seatsTable, hall, cinema.getTickets(sessionId));
}

void SessionDialog::openSelectedSeat(Cinema& cinema, int sessionId, const Hall& hall){
    const QList<QTableWidgetItem*> selected = ui_->seatsTable->selectedItems();

    if(selected.isEmpty()){
        info(this, QStringLiteral("Выберите место на схеме."));
        return;
    }

    QTableWidgetItem* item = selected.first();
    const int row = item->row() + 1, number = item->column() + 1;

    const std::vector<Ticket> currentTickets = cinema.getTickets(sessionId);

    for(const Ticket& ticket : currentTickets){
        if(ticket.getStatus() != TicketStatus::Cancelled &&
           ticket.getSeat().getRow() == row && ticket.getSeat().getNumber() == number){
            Gui::showTicket(cinema, ticket.getId(), this);
            refreshSeats(cinema, sessionId, hall);
            return;
        }
    }

    if(!confirm(this, QStringLiteral("Забронировать ряд %1, место %2?").arg(row).arg(number)))
        return;

    const Ticket ticket = cinema.reserveSeat(sessionId, Seat{row, number});
    info(this, QStringLiteral("Место забронировано. Номер билета: %1").arg(ticket.getId()));
    refreshSeats(cinema, sessionId, hall);
}

void SessionDialog::run(Cinema& cinema, int sessionId){
    Cinema& cinema_ = cinema;
    const Session session = cinema_.getSession(sessionId);
    const Hall hall = cinema_.getHall(session.getHallId());
    SessionDialog& dialog = *this;
    ui_->headingLabel->setText(sessionText(session, hall));
    QTableWidget* table = ui_->seatsTable;
    QPushButton* seat = ui_->seatButton;
    QPushButton* tickets = ui_->ticketsButton;
    QPushButton* reload = ui_->reloadButton;

    connect(reload, &QPushButton::clicked, &dialog, [&] {
        safely(&dialog, [&]{refreshSeats(cinema_, sessionId, hall); });
    });
    connect(tickets, &QPushButton::clicked, &dialog, [&] {
        safely(&dialog, [&]{Gui::showSessionTickets(cinema_, sessionId, &dialog); refreshSeats(cinema_, sessionId, hall); });
    });
    connect(seat, &QPushButton::clicked, &dialog, [&] {
        safely(&dialog, [&]{openSelectedSeat(cinema_, sessionId, hall); });
    });
    connect(table, &QTableWidget::cellClicked, &dialog, [&](int row, int column){
        QTableWidgetItem* item = table->item(row, column);

        if(item && !item->data(Qt::UserRole).toBool())
            safely(&dialog, [&]{openSelectedSeat(cinema_, sessionId, hall); });
    });

    refreshSeats(cinema_, sessionId, hall);
    dialog.exec();
}
