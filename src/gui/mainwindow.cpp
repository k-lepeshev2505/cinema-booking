#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QAbstractItemView>
#include <QCheckBox>
#include <QComboBox>
#include <QDateEdit>
#include <QDate>
#include <QDateTime>
#include <QDateTimeEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QColor>
#include <QVariant>
#include <QString>
#include <QStringList>
#include <QStatusBar>
#include <exception>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {
QString qs(const std::string& value) { return QString::fromStdString(value); }
QString num(int value) { return QString::number(value); }

// Exceptions from the domain/storage layers must not escape Qt event handlers.
template<class F>
void safely(QWidget* parent, F&& action) {
    try { std::forward<F>(action)(); }
    catch (const std::exception& e) {
        QMessageBox::warning(parent, QStringLiteral("Ошибка"),
                             QString::fromUtf8(e.what()));
    }
}

bool confirm(QWidget* parent, const QString& text) {
    return QMessageBox::question(parent, QStringLiteral("Подтверждение"), text,
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes;
}

void info(QWidget* parent, const QString& text) {
    QMessageBox::information(parent, QStringLiteral("Кинотеатр"), text);
}

QString statusText(TicketStatus status) {
    switch (status) {
    case TicketStatus::Reserved: return QStringLiteral("Забронирован");
    case TicketStatus::Sold: return QStringLiteral("Продан");
    case TicketStatus::Cancelled: return QStringLiteral("Отменён");
    }
    return QStringLiteral("Неизвестный статус");
}

QString hallText(const Hall& hall) {
    return QStringLiteral("%1 — %2 (%3 × %4)")
        .arg(hall.getId()).arg(qs(hall.getName()))
        .arg(hall.getRowCount()).arg(hall.getSeatsPerRow());
}

QString sessionText(const Session& session, const Hall& hall) {
    return QStringLiteral("Сеанс №%1 — %2\nЗал: %3\nНачало: %4\nОкончание: %5")
        .arg(session.getId()).arg(qs(session.getFilmTitle()))
        .arg(qs(hall.getName())).arg(qs(session.getStartsAt().getDateTime()))
        .arg(qs(session.getEndsAt().getDateTime()));
}

void configureTable(QTableWidget* table, const QStringList& headings) {
    table->setColumnCount(headings.size());
    table->setHorizontalHeaderLabels(headings);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->verticalHeader()->hide();
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table->horizontalHeader()->setStretchLastSection(true);
}

void appendRow(QTableWidget* table, const QStringList& values) {
    const int row = table->rowCount();
    table->insertRow(row);
    for (int col = 0; col < values.size(); ++col)
        table->setItem(row, col, new QTableWidgetItem(values.at(col)));
}

void addClose(QDialog& dialog, QVBoxLayout* layout) {
    auto* box = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
    QObject::connect(box, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout->addWidget(box);
}

void addOkCancel(QDialog& dialog, QFormLayout* layout) {
    auto* box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    QObject::connect(box, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(box, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout->addRow(box);
}

std::optional<int> chooseId(QWidget* parent, const QString& title, const QString& label,
                            const QStringList& items, const std::vector<int>& ids) {
    if (items.isEmpty()) { info(parent, QStringLiteral("Нет доступных записей.")); return {}; }
    QDialog dialog(parent);
    dialog.setWindowTitle(title);
    auto* form = new QFormLayout(&dialog);
    auto* combo = new QComboBox(&dialog);
    for (int i = 0; i < items.size(); ++i)
        combo->addItem(items.at(i), ids.at(static_cast<std::size_t>(i)));
    form->addRow(label, combo);
    addOkCancel(dialog, form);
    if (dialog.exec() != QDialog::Accepted) return {};
    return combo->currentData().toInt();
}

std::optional<int> chooseHall(Cinema& cinema, QWidget* parent) {
    QStringList items;
    std::vector<int> ids;
    for (const Hall& hall : cinema.getHalls()) {
        items << hallText(hall);
        ids.push_back(hall.getId());
    }
    return chooseId(parent, QStringLiteral("Выбор зала"), QStringLiteral("Зал:"), items, ids);
}

std::optional<int> chooseSession(Cinema& cinema, QWidget* parent) {
    QStringList items;
    std::vector<int> ids;
    for (const Session& session : cinema.getSessions()) {
        items << QStringLiteral("%1 — %2 | %3 | %4")
            .arg(session.getId()).arg(qs(session.getFilmTitle()))
            .arg(qs(cinema.getHall(session.getHallId()).getName()))
            .arg(qs(session.getStartsAt().getDateTime()));
        ids.push_back(session.getId());
    }
    return chooseId(parent, QStringLiteral("Выбор сеанса"), QStringLiteral("Сеанс:"), items, ids);
}

void setupSeatTable(QTableWidget* table, const Hall& hall) {
    // Avoid allocating an unbounded table if the database contains a huge hall.
    const auto cells = static_cast<long long>(hall.getRowCount()) * hall.getSeatsPerRow();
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

// A hall is geometry only; occupied states belong to a particular session.
void fillSeats(QTableWidget* table, const Hall& hall, const std::vector<Ticket>& tickets) {
    setupSeatTable(table, hall);
    std::map<std::pair<int, int>, TicketStatus> occupied;
    for (const Ticket& ticket : tickets) {
        if (ticket.getStatus() != TicketStatus::Cancelled)
            occupied.insert_or_assign({ticket.getSeat().getRow(), ticket.getSeat().getNumber()},
                                      ticket.getStatus());
    }
    for (int row = 1; row <= hall.getRowCount(); ++row) {
        for (int seat = 1; seat <= hall.getSeatsPerRow(); ++seat) {
            auto* item = new QTableWidgetItem(num(seat));
            item->setTextAlignment(Qt::AlignCenter);
            const auto found = occupied.find({row, seat});
            const bool free = found == occupied.end();
            item->setData(Qt::UserRole, free);
            if (free) {
                item->setBackground(QColor("#d8eddb"));
                item->setToolTip(QStringLiteral("Свободно"));
            } else if (found->second == TicketStatus::Reserved) {
                item->setBackground(QColor("#ffe2a8"));
                item->setText(QStringLiteral("%1 Б").arg(seat));
                item->setToolTip(QStringLiteral("Забронировано"));
            } else {
                item->setBackground(QColor("#f4b9b9"));
                item->setText(QStringLiteral("%1 П").arg(seat));
                item->setToolTip(QStringLiteral("Продано"));
            }
            item->setForeground(QColor("#202020"));
            table->setItem(row - 1, seat - 1, item);
        }
    }
    table->clearSelection();
    table->setCurrentCell(-1, -1);
}
} // namespace

MainWindow::MainWindow(Cinema& cinema, QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), cinema_(cinema) {
    ui->setupUi(this);
    ui->pagesStack->setCurrentWidget(ui->mainMenuPage);
    connect(ui->hallsButton, &QPushButton::clicked, this, [this] {
        ui->pagesStack->setCurrentWidget(ui->hallsPage);
    });
    connect(ui->sessionsButton, &QPushButton::clicked, this, [this] {
        ui->pagesStack->setCurrentWidget(ui->sessionsPage);
    });
    connect(ui->ticketsButton, &QPushButton::clicked, this, [this] {
        ui->pagesStack->setCurrentWidget(ui->ticketsPage);
    });
    const auto back = [this] { ui->pagesStack->setCurrentWidget(ui->mainMenuPage); };
    connect(ui->hallsBackButton, &QPushButton::clicked, this, back);
    connect(ui->sessionsBackButton, &QPushButton::clicked, this, back);
    connect(ui->ticketsBackButton, &QPushButton::clicked, this, back);
    connect(ui->exitButton, &QPushButton::clicked, this, [this] { close(); });

    // All ten action buttons in the existing Designer form.
    const auto bind = [this](QPushButton* button, void (MainWindow::*action)()) {
        connect(button, &QPushButton::clicked, this, [this, action] {
            safely(this, [this, action] { (this->*action)(); });
        });
    };
    bind(ui->showHallsButton, &MainWindow::showHalls);
    bind(ui->addHallButton, &MainWindow::addHall);
    bind(ui->showHallLayoutButton, &MainWindow::showHallLayout);
    bind(ui->deleteHallButton, &MainWindow::deleteHall);
    bind(ui->showSessionsButton, &MainWindow::showSessions);
    bind(ui->addSessionButton, &MainWindow::addSession);
    bind(ui->openSessionButton, &MainWindow::openSession);
    bind(ui->deleteSessionButton, &MainWindow::deleteSession);
    bind(ui->openTicketButton, &MainWindow::openTicket);
    bind(ui->showTicketsButton, &MainWindow::showTickets);
    statusBar()->showMessage(QStringLiteral("Подключение к PostgreSQL установлено"));
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::showHalls() {
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Список залов"));
    dialog.resize(640, 380);
    auto* layout = new QVBoxLayout(&dialog);
    auto* table = new QTableWidget(&dialog);
    configureTable(table, {QStringLiteral("ID"), QStringLiteral("Название"),
                           QStringLiteral("Рядов"), QStringLiteral("Мест в ряду")});
    const auto halls = cinema_.getHalls();
    if (halls.empty()) layout->addWidget(new QLabel(QStringLiteral("Залы пока не добавлены."), &dialog));
    for (const Hall& hall : halls)
        appendRow(table, {num(hall.getId()), qs(hall.getName()), num(hall.getRowCount()), num(hall.getSeatsPerRow())});
    layout->addWidget(table);
    addClose(dialog, layout);
    dialog.exec();
}

void MainWindow::addHall() {
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Добавить зал"));
    auto* form = new QFormLayout(&dialog);
    auto* name = new QLineEdit(&dialog);
    auto* rows = new QSpinBox(&dialog);
    auto* seats = new QSpinBox(&dialog);
    rows->setRange(1, std::numeric_limits<int>::max());
    seats->setRange(1, std::numeric_limits<int>::max());
    rows->setValue(6); seats->setValue(10);
    form->addRow(QStringLiteral("Название:"), name);
    form->addRow(QStringLiteral("Рядов:"), rows);
    form->addRow(QStringLiteral("Мест в ряду:"), seats);
    addOkCancel(dialog, form);
    while (dialog.exec() == QDialog::Accepted) {
        if (name->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, QStringLiteral("Проверка"), QStringLiteral("Название не должно быть пустым."));
            continue;
        }
        try {
            const Hall hall = cinema_.addHall(name->text().toStdString(), rows->value(), seats->value());
            info(this, QStringLiteral("Зал добавлен. ID: %1").arg(hall.getId()));
            return;
        } catch (const std::exception& e) {
            QMessageBox::warning(this, QStringLiteral("Не удалось добавить зал"), QString::fromUtf8(e.what()));
        }
    }
}

void MainWindow::showHallLayout() {
    const auto id = chooseHall(cinema_, this);
    if (!id) return;
    const Hall hall = cinema_.getHall(*id);
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Схема зала"));
    dialog.resize(760, 500);
    auto* layout = new QVBoxLayout(&dialog);
    auto* heading = new QLabel(hallText(hall), &dialog);
    heading->setTextFormat(Qt::PlainText);
    layout->addWidget(heading);
    auto* screen = new QLabel(QStringLiteral("──────── ЭКРАН ────────"), &dialog);
    screen->setAlignment(Qt::AlignCenter);
    layout->addWidget(screen);
    auto* table = new QTableWidget(&dialog);
    fillSeats(table, hall, {});
    table->setSelectionMode(QAbstractItemView::NoSelection);
    layout->addWidget(table);
    layout->addWidget(new QLabel(QStringLiteral("Только схема. Занятость доступна в конкретном сеансе."), &dialog));
    addClose(dialog, layout);
    dialog.exec();
}

void MainWindow::deleteHall() {
    const auto id = chooseHall(cinema_, this);
    if (!id) return;
    const Hall hall = cinema_.getHall(*id);
    if (!confirm(this, QStringLiteral("Удалить зал %1?").arg(hallText(hall)))) return;
    cinema_.deleteHall(*id);
    info(this, QStringLiteral("Зал удалён."));
}

void MainWindow::showSessions() {
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Расписание и фильтры"));
    dialog.resize(850, 500);
    auto* layout = new QVBoxLayout(&dialog);
    auto* form = new QFormLayout;
    auto* halls = new QComboBox(&dialog);
    halls->addItem(QStringLiteral("Все залы"), 0);
    for (const Hall& hall : cinema_.getHalls()) halls->addItem(hallText(hall), hall.getId());
    auto* date = new QDateEdit(QDate::currentDate(), &dialog);
    date->setCalendarPopup(true);
    date->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
    auto* useDate = new QCheckBox(QStringLiteral("Учитывать дату"), &dialog);
    date->setEnabled(false);
    connect(useDate, &QCheckBox::toggled, date, &QDateEdit::setEnabled);
    auto* dateRow = new QHBoxLayout;
    dateRow->addWidget(useDate); dateRow->addWidget(date);
    auto* title = new QLineEdit(&dialog);
    title->setPlaceholderText(QStringLiteral("Любое название"));
    form->addRow(QStringLiteral("Зал:"), halls);
    form->addRow(QStringLiteral("Дата:"), dateRow);
    form->addRow(QStringLiteral("Фильм:"), title);
    layout->addLayout(form);
    auto* apply = new QPushButton(QStringLiteral("Применить фильтры"), &dialog);
    layout->addWidget(apply);
    auto* table = new QTableWidget(&dialog);
    configureTable(table, {QStringLiteral("ID"), QStringLiteral("Фильм"), QStringLiteral("ID зала"),
                           QStringLiteral("Зал"), QStringLiteral("Начало"), QStringLiteral("Окончание")});
    layout->addWidget(table);
    auto* count = new QLabel(&dialog);
    layout->addWidget(count);
    auto* open = new QPushButton(QStringLiteral("Открыть выбранный сеанс"), &dialog);
    layout->addWidget(open);
    const auto refresh = [&] {
        SessionFilter filter;
        if (halls->currentData().toInt() > 0) filter.hallId = halls->currentData().toInt();
        if (useDate->isChecked())
            filter.startsOn = DateTime::fromString((date->date().toString(QStringLiteral("yyyy-MM-dd")) + QStringLiteral(" 00:00")).toStdString());
        if (!title->text().trimmed().isEmpty()) filter.filmTitle = title->text().toStdString();
        const auto sessions = cinema_.getSessions(filter);
        table->setRowCount(0);
        for (const Session& session : sessions) {
            const Hall hall = cinema_.getHall(session.getHallId());
            appendRow(table, {num(session.getId()), qs(session.getFilmTitle()), num(hall.getId()), qs(hall.getName()),
                qs(session.getStartsAt().getDateTime()), qs(session.getEndsAt().getDateTime())});
        }
        count->setText(QStringLiteral("Найдено сеансов: %1").arg(table->rowCount()));
    };
    connect(apply, &QPushButton::clicked, &dialog, [&] { safely(&dialog, refresh); });
    connect(open, &QPushButton::clicked, &dialog, [&] {
        safely(&dialog, [&] {
            if (table->currentRow() < 0) { info(&dialog, QStringLiteral("Выберите сеанс в таблице.")); return; }
            showSession(table->item(table->currentRow(), 0)->text().toInt(), &dialog);
        });
    });
    refresh();
    addClose(dialog, layout);
    dialog.exec();
}

void MainWindow::addSession() {
    const auto halls = cinema_.getHalls();
    if (halls.empty()) { info(this, QStringLiteral("Сначала добавьте зал.")); return; }
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Добавить сеанс"));
    auto* form = new QFormLayout(&dialog);
    auto* name = new QLineEdit(&dialog);
    auto* hall = new QComboBox(&dialog);
    for (const Hall& h : halls) hall->addItem(hallText(h), h.getId());
    auto* start = new QDateTimeEdit(QDateTime::currentDateTime(), &dialog);
    auto* end = new QDateTimeEdit(QDateTime::currentDateTime().addSecs(7200), &dialog);
    for (auto* edit : {start, end}) {
        edit->setCalendarPopup(true);
        edit->setDisplayFormat(QStringLiteral("yyyy-MM-dd HH:mm"));
    }
    form->addRow(QStringLiteral("Фильм:"), name);
    form->addRow(QStringLiteral("Зал:"), hall);
    form->addRow(QStringLiteral("Начало:"), start);
    form->addRow(QStringLiteral("Окончание:"), end);
    addOkCancel(dialog, form);
    while (dialog.exec() == QDialog::Accepted) {
        if (name->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, QStringLiteral("Проверка"), QStringLiteral("Введите название фильма."));
            continue;
        }
        try {
            const auto startsAt = DateTime::fromString(start->dateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm")).toStdString());
            const auto endsAt = DateTime::fromString(end->dateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm")).toStdString());
            if (!(startsAt < endsAt)) {
                QMessageBox::warning(this, QStringLiteral("Проверка"), QStringLiteral("Окончание должно быть позже начала."));
                continue;
            }
            const Session session = cinema_.addSession(name->text().toStdString(), hall->currentData().toInt(), startsAt, endsAt);
            info(this, QStringLiteral("Сеанс добавлен. ID: %1").arg(session.getId()));
            return;
        } catch (const std::exception& e) {
            QMessageBox::warning(this, QStringLiteral("Не удалось добавить сеанс"), QString::fromUtf8(e.what()));
        }
    }
}

void MainWindow::openSession() {
    const auto id = chooseSession(cinema_, this);
    if (id) showSession(*id, this);
}

void MainWindow::deleteSession() {
    const auto id = chooseSession(cinema_, this);
    if (!id) return;
    const Session session = cinema_.getSession(*id);
    if (!confirm(this, QStringLiteral("Удалить сеанс?\n%1").arg(sessionText(session, cinema_.getHall(session.getHallId()))))) return;
    cinema_.deleteSession(*id);
    info(this, QStringLiteral("Сеанс удалён."));
}

void MainWindow::showSession(int sessionId, QWidget* parent) {
    const Session session = cinema_.getSession(sessionId);
    const Hall hall = cinema_.getHall(session.getHallId());
    QDialog dialog(parent);
    dialog.setWindowTitle(QStringLiteral("Сеанс и бронирование"));
    dialog.resize(800, 570);
    auto* layout = new QVBoxLayout(&dialog);
    auto* heading = new QLabel(sessionText(session, hall), &dialog);
    heading->setTextFormat(Qt::PlainText);
    heading->setWordWrap(true);
    layout->addWidget(heading);
    auto* screen = new QLabel(QStringLiteral("──────── ЭКРАН ────────"), &dialog);
    screen->setAlignment(Qt::AlignCenter);
    layout->addWidget(screen);
    auto* table = new QTableWidget(&dialog);
    layout->addWidget(table);
    layout->addWidget(new QLabel(QStringLiteral("Зелёный — свободно; жёлтый (Б) — бронь; красный (П) — продано."), &dialog));
    auto* buttons = new QHBoxLayout;
    auto* reserve = new QPushButton(QStringLiteral("Забронировать выбранное место"), &dialog);
    auto* tickets = new QPushButton(QStringLiteral("Билеты сеанса"), &dialog);
    auto* reload = new QPushButton(QStringLiteral("Обновить"), &dialog);
    buttons->addWidget(reserve); buttons->addWidget(tickets); buttons->addWidget(reload);
    layout->addLayout(buttons);
    const auto refresh = [&] { fillSeats(table, hall, cinema_.getTickets(sessionId)); };
    connect(reload, &QPushButton::clicked, &dialog, [&] { safely(&dialog, refresh); });
    connect(tickets, &QPushButton::clicked, &dialog, [&] {
        safely(&dialog, [&] { showSessionTickets(sessionId, &dialog); refresh(); });
    });
    connect(reserve, &QPushButton::clicked, &dialog, [&] {
        safely(&dialog, [&] {
            const auto selected = table->selectedItems();
            if (selected.isEmpty()) { info(&dialog, QStringLiteral("Выберите свободное место.")); return; }
            auto* item = selected.first();
            if (!item->data(Qt::UserRole).toBool()) { info(&dialog, QStringLiteral("Это место уже занято.")); return; }
            const int row = item->row() + 1, number = item->column() + 1;
            if (!confirm(&dialog, QStringLiteral("Забронировать ряд %1, место %2?").arg(row).arg(number))) return;
            // The domain/storage layers remain the final authority on availability.
            const Ticket ticket = cinema_.reserveSeat(sessionId, Seat{row, number});
            info(&dialog, QStringLiteral("Место забронировано. Номер билета: %1").arg(ticket.getId()));
            refresh();
        });
    });
    refresh();
    addClose(dialog, layout);
    dialog.exec();
}

void MainWindow::openTicket() {
    bool ok = false;
    const int id = QInputDialog::getInt(this, QStringLiteral("Найти билет"), QStringLiteral("Номер билета:"),
                                      1, 1, std::numeric_limits<int>::max(), 1, &ok);
    if (ok) showTicket(id, this);
}

void MainWindow::showTickets() {
    const auto id = chooseSession(cinema_, this);
    if (id) showSessionTickets(*id, this);
}

void MainWindow::showTicket(int ticketId, QWidget* parent) {
    QDialog dialog(parent);
    dialog.setWindowTitle(QStringLiteral("Карточка билета"));
    auto* layout = new QVBoxLayout(&dialog);
    auto* label = new QLabel(&dialog);
    label->setTextFormat(Qt::PlainText);
    label->setWordWrap(true);
    layout->addWidget(label);
    auto* sell = new QPushButton(QStringLiteral("Подтвердить выкуп"), &dialog);
    auto* cancel = new QPushButton(QStringLiteral("Отменить бронь"), &dialog);
    layout->addWidget(sell); layout->addWidget(cancel);
    const auto display = [&](const Ticket& ticket) {
        const Session session = cinema_.getSession(ticket.getSessionId());
        const Hall hall = cinema_.getHall(session.getHallId());
        label->setText(QStringLiteral("Билет №%1\n%2\nРяд: %3\nМесто: %4\nСтатус: %5")
            .arg(ticket.getId()).arg(sessionText(session, hall)).arg(ticket.getSeat().getRow())
            .arg(ticket.getSeat().getNumber()).arg(statusText(ticket.getStatus())));
        const bool reserved = ticket.getStatus() == TicketStatus::Reserved;
        sell->setEnabled(reserved); cancel->setEnabled(reserved);
    };
    connect(sell, &QPushButton::clicked, &dialog, [&] {
        safely(&dialog, [&] {
            if (!confirm(&dialog, QStringLiteral("Подтвердить выкуп билета?"))) return;
            const Ticket ticket = cinema_.sellTicket(ticketId);
            info(&dialog, QStringLiteral("Выкуп подтверждён."));
            display(ticket);
        });
    });
    connect(cancel, &QPushButton::clicked, &dialog, [&] {
        safely(&dialog, [&] {
            if (!confirm(&dialog, QStringLiteral("Отменить бронирование?"))) return;
            const Ticket ticket = cinema_.cancelTicket(ticketId);
            info(&dialog, QStringLiteral("Бронь отменена. Место освобождено."));
            display(ticket);
        });
    });
    display(cinema_.getTicket(ticketId));
    addClose(dialog, layout);
    dialog.resize(480, 320);
    dialog.exec();
}

void MainWindow::showSessionTickets(int sessionId, QWidget* parent) {
    const Session session = cinema_.getSession(sessionId);
    const Hall hall = cinema_.getHall(session.getHallId());
    QDialog dialog(parent);
    dialog.setWindowTitle(QStringLiteral("Билеты сеанса"));
    dialog.resize(660, 440);
    auto* layout = new QVBoxLayout(&dialog);
    auto* label = new QLabel(sessionText(session, hall), &dialog);
    label->setTextFormat(Qt::PlainText);
    label->setWordWrap(true);
    layout->addWidget(label);
    auto* filter = new QComboBox(&dialog);
    filter->addItem(QStringLiteral("Все статусы"));
    filter->addItem(QStringLiteral("Забронированные"));
    filter->addItem(QStringLiteral("Проданные"));
    filter->addItem(QStringLiteral("Отменённые"));
    layout->addWidget(filter);
    auto* table = new QTableWidget(&dialog);
    configureTable(table, {QStringLiteral("ID"), QStringLiteral("Ряд"), QStringLiteral("Место"), QStringLiteral("Статус")});
    layout->addWidget(table);
    auto* count = new QLabel(&dialog);
    layout->addWidget(count);
    auto* open = new QPushButton(QStringLiteral("Открыть выбранный билет"), &dialog);
    layout->addWidget(open);
    const auto refresh = [&] {
        TicketFilter f;
        switch (filter->currentIndex()) {
        case 1: f.status = TicketStatus::Reserved; break;
        case 2: f.status = TicketStatus::Sold; break;
        case 3: f.status = TicketStatus::Cancelled; break;
        default: break;
        }
        const auto tickets = cinema_.getTickets(sessionId, f);
        table->setRowCount(0);
        for (const Ticket& t : tickets)
            appendRow(table, {num(t.getId()), num(t.getSeat().getRow()), num(t.getSeat().getNumber()), statusText(t.getStatus())});
        count->setText(QStringLiteral("Найдено билетов: %1").arg(table->rowCount()));
    };
    connect(filter, QOverload<int>::of(&QComboBox::currentIndexChanged), &dialog, [&](int) { safely(&dialog, refresh); });
    connect(open, &QPushButton::clicked, &dialog, [&] {
        safely(&dialog, [&] {
            if (table->currentRow() < 0) { info(&dialog, QStringLiteral("Выберите билет в таблице.")); return; }
            showTicket(table->item(table->currentRow(), 0)->text().toInt(), &dialog);
            refresh();
        });
    });
    refresh();
    addClose(dialog, layout);
    dialog.exec();
}
