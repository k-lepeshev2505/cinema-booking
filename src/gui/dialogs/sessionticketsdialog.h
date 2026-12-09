#pragma once
#include <QDialog>
#include <memory>
#include "Cinema.h"

namespace Ui { class SessionTicketsDialog; }

class SessionTicketsDialog : public QDialog {
public:
    explicit SessionTicketsDialog(QWidget* parent = nullptr);

    ~SessionTicketsDialog() override;

    void run(Cinema& cinema, int sessionId);
private:
    std::unique_ptr<Ui::SessionTicketsDialog> ui_;

    void refreshTickets(Cinema& cinema, int sessionId);

    void openSelectedTicket(Cinema& cinema, int sessionId);
};
