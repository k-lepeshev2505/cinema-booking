#pragma once
#include <QDialog>
#include <QStringList>
#include <memory>
#include <optional>
#include <vector>

namespace Ui { class SelectionDialog; }
class SelectionDialog : public QDialog {
public:
    explicit SelectionDialog(QWidget* parent = nullptr);

    ~SelectionDialog() override;

    std::optional<int> choose(const QString& title, const QString& label, const QStringList& items, const std::vector<int>& ids);
private:
    std::unique_ptr<Ui::SelectionDialog> ui_;
};
