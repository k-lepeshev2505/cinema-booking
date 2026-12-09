#pragma once
#include <QDialog>
#include <memory>
#include "Cinema.h"
namespace Ui { class SessionDialog; }

class SessionDialog : public QDialog {
public:
    explicit SessionDialog(QWidget* parent = nullptr);
    ~SessionDialog() override;
    void run(Cinema& cinema, int sessionId);
private:
    std::unique_ptr<Ui::SessionDialog> ui_;

    void refreshSeats(Cinema& cinema, int sessionId, const Hall& hall);
    void reserveSelectedSeat(Cinema& cinema, int sessionId, const Hall& hall);
    void showTickets(Cinema& cinema, int sessionId, const Hall& hall);
};
