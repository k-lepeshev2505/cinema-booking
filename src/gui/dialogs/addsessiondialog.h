#pragma once
#include <QDialog>
#include <memory>
#include "Cinema.h"

namespace Ui { class AddSessionDialog; }

class AddSessionDialog : public QDialog {
public:
    explicit AddSessionDialog(QWidget* parent = nullptr);

    ~AddSessionDialog() override;

    void run(Cinema& cinema);
private:
    std::unique_ptr<Ui::AddSessionDialog> ui_;
};
