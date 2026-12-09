#include "sessiondialog.h"
#include "ui_sessiondialog.h"
#include "guihelpers.h"

using namespace Gui;

SessionDialog::SessionDialog(QWidget* parent)
    : QDialog(parent), ui_(std::make_unique<Ui::SessionDialog>()) {
    ui_->setupUi(this);
}

SessionDialog::~SessionDialog() = default;

void SessionDialog::refreshSeats(Cinema& cinema, int sessionId, const Hall& hall) {
    fillSeats(ui_->seatsTable, hall, cinema.getTickets(sessionId));
}

void SessionDialog::reserveSelectedSeat(Cinema& cinema, int sessionId, const Hall& hall) {
    const QList<QTableWidgetItem*> selected = ui_->seatsTable->selectedItems();
    if (selected.isEmpty()) {
        info(this, QStringLiteral("Выберите свободное место."));
        return;
    }

    QTableWidgetItem* item = selected.first();
    if (!item->data(Qt::UserRole).toBool()) {
        info(this, QStringLiteral("Это место уже занято."));
        return;
    }

    const int row = item->row() + 1;
    const int number = item->column() + 1;
    if (!confirm(this, QStringLiteral("Забронировать ряд %1, место %2?").arg(row).arg(number))) {
        return;
    }

    const Ticket ticket = cinema.reserveSeat(sessionId, Seat{row, number});
    info(this, QStringLiteral("Место забронировано. Номер билета: %1").arg(ticket.getId()));
    refreshSeats(cinema, sessionId, hall);
}

void SessionDialog::showTickets(Cinema& cinema, int sessionId, const Hall& hall) {
    Gui::showSessionTickets(cinema, sessionId, this);
    refreshSeats(cinema, sessionId, hall);
}

void SessionDialog::run(Cinema& cinema, int sessionId) {
    const Session session = cinema.getSession(sessionId);
    const Hall hall = cinema.getHall(session.getHallId());
    ui_->headingLabel->setText(sessionText(session, hall));

    connect(ui_->reloadButton, &QPushButton::clicked, this, [this, &cinema, sessionId, &hall] {
        safely(this, [&] { refreshSeats(cinema, sessionId, hall); });
    });
    connect(ui_->ticketsButton, &QPushButton::clicked, this, [this, &cinema, sessionId, &hall] {
        safely(this, [&] { showTickets(cinema, sessionId, hall); });
    });
    connect(ui_->reserveButton, &QPushButton::clicked, this, [this, &cinema, sessionId, &hall] {
        safely(this, [&] { reserveSelectedSeat(cinema, sessionId, hall); });
    });

    refreshSeats(cinema, sessionId, hall);
    exec();
}
