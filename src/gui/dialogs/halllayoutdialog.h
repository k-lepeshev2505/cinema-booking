#pragma once
#include <QDialog>
#include <memory>
#include "Cinema.h"

namespace Ui { class HallLayoutDialog; }

class HallLayoutDialog : public QDialog {
public:
    explicit HallLayoutDialog(QWidget* parent = nullptr);

    ~HallLayoutDialog() override;

    void run(const Hall& hall);
private:
    std::unique_ptr<Ui::HallLayoutDialog> ui_;
};
