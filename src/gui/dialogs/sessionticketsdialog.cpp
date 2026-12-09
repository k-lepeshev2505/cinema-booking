#include "sessionticketsdialog.h"
#include "ui_sessionticketsdialog.h"
#include "guihelpers.h"

using namespace Gui;

SessionTicketsDialog::SessionTicketsDialog(QWidget* parent)
    : QDialog(parent), ui_(std::make_unique<Ui::SessionTicketsDialog>()){
    ui_->setupUi(this);
}

SessionTicketsDialog::~SessionTicketsDialog() = default;

void SessionTicketsDialog::refreshTickets(Cinema& cinema, int sessionId){
    QComboBox* filter = ui_->statusCombo;
    QTableWidget* table = ui_->ticketsTable;
    QLabel* count = ui_->countLabel;

    TicketFilter f;

    switch(filter->currentIndex()){
        case 1:
            f.status = TicketStatus::Reserved;
            break;

        case 2:
            f.status = TicketStatus::Sold;
            break;

        case 3:
            f.status = TicketStatus::Cancelled;
            break;

        default:
            break;

    }
    const std::vector<Ticket> tickets = cinema.getTickets(sessionId, f);
    table->setRowCount(0);

    for(const Ticket& t : tickets)
        appendRow(table, {num(t.getId()), num(t.getSeat().getRow()), num(t.getSeat().getNumber()), statusText(t.getStatus())});

    count->setText(QStringLiteral("Найдено билетов: %1").arg(table->rowCount()));
}

void SessionTicketsDialog::openSelectedTicket(Cinema& cinema, int sessionId){
    QTableWidget* table = ui_->ticketsTable;

    if(table->currentRow() < 0){
        info(this, QStringLiteral("Выберите билет в таблице."));
        return;
    }

    Gui::showTicket(cinema, table->item(table->currentRow(), 0)->text().toInt(), this);
    refreshTickets(cinema, sessionId);
}

void SessionTicketsDialog::run(Cinema& cinema, int sessionId){
    Cinema& cinema_ = cinema;
    const Session session = cinema_.getSession(sessionId);
    const Hall hall = cinema_.getHall(session.getHallId());

    SessionTicketsDialog& dialog = *this;
    ui_->headingLabel->setText(sessionText(session, hall));

    QComboBox* filter = ui_->statusCombo;
    QTableWidget* table = ui_->ticketsTable;
    configureTable(table);

    QPushButton* open = ui_->openButton;

    connect(filter, QOverload<int>::of(&QComboBox::currentIndexChanged), &dialog, [&](int){safely(&dialog, [&]{refreshTickets(cinema_, sessionId); }); });

    connect(open, &QPushButton::clicked, &dialog, [&]{
        safely(&dialog, [&]{openSelectedTicket(cinema_, sessionId); });
    });

    refreshTickets(cinema_, sessionId);
    dialog.exec();
}
