#pragma once
#include <QDialog>
#include <QStringList>
#include <memory>
#include <optional>
#include <vector>

namespace Ui { class TicketSearchDialog; }

class TicketSearchDialog : public QDialog {
public:
    explicit TicketSearchDialog(QWidget* parent = nullptr);

    ~TicketSearchDialog() override;

    std::optional<int> choose();
private:
    std::unique_ptr<Ui::TicketSearchDialog> ui_;
};
