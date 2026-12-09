#pragma once
#include <QDialog>
#include <memory>
#include "Cinema.h"

namespace Ui { class SessionListDialog; }

class SessionListDialog : public QDialog {
public:
    explicit SessionListDialog(QWidget* parent = nullptr);

    ~SessionListDialog() override;

    void run(Cinema& cinema);
private:
    std::unique_ptr<Ui::SessionListDialog> ui_;

    void refreshSessions(Cinema& cinema);

    void openSelectedSession(Cinema& cinema);
};
