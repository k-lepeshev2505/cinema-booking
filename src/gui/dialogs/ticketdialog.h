#pragma once
#include <QDialog>
#include <memory>
#include "Cinema.h"

namespace Ui { class TicketDialog; }

class TicketDialog : public QDialog {
public:
    explicit TicketDialog(QWidget* parent = nullptr);

    ~TicketDialog() override;

    void run(Cinema& cinema, int ticketId);
private:
    std::unique_ptr<Ui::TicketDialog> ui_;

    void displayTicket(Cinema& cinema, const Ticket& ticket);

    void sellTicket(Cinema& cinema, int ticketId);

    void cancelTicket(Cinema& cinema, int ticketId);
};
