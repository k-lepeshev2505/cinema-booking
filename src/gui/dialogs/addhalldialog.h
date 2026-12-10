#pragma once
#include <QDialog>
#include <memory>
#include "Cinema.h"

namespace Ui { class AddHallDialog; }

class AddHallDialog : public QDialog {
public:
    explicit AddHallDialog(QWidget* parent = nullptr);

    ~AddHallDialog() override;

    void run(Cinema& cinema);

private:
    std::unique_ptr<Ui::AddHallDialog> ui_;
};
