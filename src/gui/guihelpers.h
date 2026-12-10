#pragma once
#include "Cinema.h"
#include <QAbstractItemView>
#include <QCheckBox>
#include <QComboBox>
#include <QDateEdit>
#include <QDateTimeEdit>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QColor>
#include <QVariant>
#include <QStringList>
#include <exception>
#include <stdexcept>
#include <limits>
#include <map>
#include <optional>
#include <utility>
#include <vector>

namespace Gui {

template<class F> void safely(QWidget* parent, F&& action){
    try{
        std::forward<F>(action)();
    }
    catch(const std::exception& e){
        QMessageBox::warning(parent, QStringLiteral("Ошибка"), QString::fromUtf8(e.what()));
    }
}

QString qs(const std::string& value);

QString num(int value);

bool confirm(QWidget* parent, const QString& text);

void info(QWidget* parent, const QString& text);

QString statusText(TicketStatus status);

QString hallText(const Hall& hall);

QString sessionText(const Session& session, const Hall& hall);

void configureTable(QTableWidget* table);

void appendRow(QTableWidget* table, const QStringList& values);

std::optional<int> chooseHall(Cinema& cinema, QWidget* parent);

std::optional<int> chooseSession(Cinema& cinema, QWidget* parent);

void fillSeats(QTableWidget* table, const Hall& hall, const std::vector<Ticket>& tickets);

void showSession(Cinema& cinema, int id, QWidget* parent);

void showTicket(Cinema& cinema, int id, QWidget* parent);

void showSessionTickets(Cinema& cinema, int id, QWidget* parent);
}
