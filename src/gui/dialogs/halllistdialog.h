#pragma once
#include <QDialog>
#include <memory>
#include "Cinema.h"

namespace Ui { class HallListDialog; }

class HallListDialog : public QDialog {
public:
    explicit HallListDialog(QWidget* parent = nullptr);

    ~HallListDialog() override;

    void run(Cinema& cinema);
private:
    std::unique_ptr<Ui::HallListDialog> ui_;
};
