#include "guihelpers.h"
#include "dialogs/selectiondialog.h"
#include "dialogs/sessiondialog.h"
#include "dialogs/ticketdialog.h"
#include "dialogs/sessionticketsdialog.h"

namespace Gui {

QString qs(const std::string& value){
    return QString::fromStdString(value);
}

QString num(int value){
    return QString::number(value);
}

bool confirm(QWidget* parent, const QString& text){
    return QMessageBox::question(parent, QStringLiteral("Подтверждение"), text,
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes;
}

void info(QWidget* parent, const QString& text){
    QMessageBox::information(parent, QStringLiteral("Кинотеатр"), text);
}

QString statusText(TicketStatus status){
    switch(status){
    case TicketStatus::Reserved:
        return QStringLiteral("Забронирован");

    case TicketStatus::Sold:
        return QStringLiteral("Продан");

    case TicketStatus::Cancelled:
        return QStringLiteral("Отменён");
    }

    return QStringLiteral("Неизвестный статус");
}

QString hallText(const Hall& hall){
    return QStringLiteral("%1 — %2 (%3 × %4)")
        .arg(hall.getId()).arg(qs(hall.getName()))
        .arg(hall.getRowCount()).arg(hall.getSeatsPerRow());
}

QString sessionText(const Session& session, const Hall& hall){
    return QStringLiteral("Сеанс №%1 — %2\nЗал: %3\nНачало: %4\nОкончание: %5")
        .arg(session.getId()).arg(qs(session.getFilmTitle()))
        .arg(qs(hall.getName())).arg(qs(session.getStartsAt().getDateTime()))
        .arg(qs(session.getEndsAt().getDateTime()));
}

void configureTable(QTableWidget* table){
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->verticalHeader()->hide();
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table->horizontalHeader()->setStretchLastSection(true);
}

void appendRow(QTableWidget* table, const QStringList& values){
    const int row = table->rowCount();
    table->insertRow(row);

    for(int col = 0; col < values.size(); ++col)
        table->setItem(row, col, new QTableWidgetItem(values.at(col)));
}

std::optional<int> chooseId(QWidget* parent, const QString& title, const QString& label, const QStringList& items, const std::vector<int>& ids){
    SelectionDialog dialog(parent);
    return dialog.choose(title, label, items, ids);
}

std::optional<int> chooseHall(Cinema& cinema, QWidget* parent){
    QStringList items;
    std::vector<int> ids;

    for(const Hall& hall : cinema.getHalls()){
        items << hallText(hall);
        ids.push_back(hall.getId());
    }

    return chooseId(parent, QStringLiteral("Выбор зала"), QStringLiteral("Зал:"), items, ids);
}

std::optional<int> chooseSession(Cinema& cinema, QWidget* parent){
    QStringList items;
    std::vector<int> ids;

    for(const Session& session : cinema.getSessions()){
        items << QStringLiteral("%1 — %2 | %3 | %4")
            .arg(session.getId()).arg(qs(session.getFilmTitle()))
            .arg(qs(cinema.getHall(session.getHallId()).getName()))
            .arg(qs(session.getStartsAt().getDateTime()));
        ids.push_back(session.getId());
    }

    return chooseId(parent, QStringLiteral("Выбор сеанса"), QStringLiteral("Сеанс:"), items, ids);
}

void setupSeatTable(QTableWidget* table, const Hall& hall){
    const long long cells = static_cast<long long>(hall.getRowCount()) * hall.getSeatsPerRow();

    if (hall.getRowCount() <= 0 || hall.getSeatsPerRow() <= 0 || cells > 100000)
        throw std::runtime_error("Hall dimensions are invalid or too large to display (max 100000 seats).");

    table->clear();
    table->setRowCount(hall.getRowCount());
    table->setColumnCount(hall.getSeatsPerRow());
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectItems);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    table->horizontalHeader()->setDefaultSectionSize(52);
    table->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    table->verticalHeader()->setDefaultSectionSize(34);
}


void fillSeats(QTableWidget* table, const Hall& hall, const std::vector<Ticket>& tickets){
    setupSeatTable(table, hall);
    std::map<std::pair<int, int>, TicketStatus> occupied;

    for(const Ticket& ticket : tickets){
        if (ticket.getStatus() != TicketStatus::Cancelled)
            occupied.insert_or_assign({ticket.getSeat().getRow(), ticket.getSeat().getNumber()}, ticket.getStatus());
    }

    for(int row = 1; row <= hall.getRowCount(); ++row){
        for(int seat = 1; seat <= hall.getSeatsPerRow(); ++seat){
            QTableWidgetItem* item = new QTableWidgetItem(num(seat));
            item->setTextAlignment(Qt::AlignCenter);

            const std::map<std::pair<int, int>, TicketStatus>::iterator found = occupied.find({row, seat});
            const bool free = found == occupied.end();
            item->setData(Qt::UserRole, free);
            if(free){
                item->setBackground(QColor("#d8eddb"));
                item->setToolTip(QStringLiteral("Свободно"));
            }
            else if(found->second == TicketStatus::Reserved){
                item->setBackground(QColor("#ffe2a8"));
                item->setText(QStringLiteral("Б"));
                item->setToolTip(QStringLiteral("Забронировано"));
            }
            else{
                item->setBackground(QColor("#f4b9b9"));
                item->setText(QStringLiteral("П"));
                item->setToolTip(QStringLiteral("Продано"));
            }

            item->setForeground(QColor("#202020"));
            table->setItem(row - 1, seat - 1, item);
        }
    }

    // The .ui layout centers this table; the surrounding QScrollArea handles large halls.
    table->ensurePolished();
    table->horizontalHeader()->setFixedHeight(table->horizontalHeader()->sizeHint().height());
    table->verticalHeader()->setFixedWidth(table->verticalHeader()->sizeHint().width());
    table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    const int width = hall.getSeatsPerRow() * table->horizontalHeader()->defaultSectionSize()
        + table->verticalHeader()->width() + 2 * table->frameWidth();
    const int height = hall.getRowCount() * table->verticalHeader()->defaultSectionSize()
        + table->horizontalHeader()->height() + 2 * table->frameWidth();
    table->setFixedSize(width, height);

    table->clearSelection();
    table->setCurrentCell(-1, -1);
}

void showSession(Cinema& cinema, int id, QWidget* parent){
    SessionDialog dialog(parent); dialog.run(cinema, id);
}

void showTicket(Cinema& cinema, int id, QWidget* parent){
    TicketDialog dialog(parent); dialog.run(cinema, id);
}

void showSessionTickets(Cinema& cinema, int id, QWidget* parent){
    SessionTicketsDialog dialog(parent); dialog.run(cinema, id);
}
}
