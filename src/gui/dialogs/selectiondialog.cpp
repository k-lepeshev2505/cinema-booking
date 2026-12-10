#include "selectiondialog.h"
#include "ui_selectiondialog.h"
#include "guihelpers.h"

SelectionDialog::SelectionDialog(QWidget* parent) : QDialog(parent), ui_(std::make_unique<Ui::SelectionDialog>()){
    ui_->setupUi(this);
}

SelectionDialog::~SelectionDialog() = default;


std::optional<int> SelectionDialog::choose(const QString& title, const QString& label,const QStringList& items, const std::vector<int>& ids){
    if(items.isEmpty()){
        Gui::info(parentWidget(), QStringLiteral("Нет доступных записей."));
        return {};
    }

    if(static_cast<std::size_t>(items.size()) != ids.size())
        throw std::invalid_argument("Selection items and IDs do not match");

    setWindowTitle(title);
    ui_->recordComboLabel->setText(label);
    ui_->recordCombo->clear();

    for(int i = 0; i < items.size(); ++i)
        ui_->recordCombo->addItem(items.at(i), ids.at(static_cast<std::size_t>(i)));

    if(exec() != QDialog::Accepted)
        return {};

    return ui_->recordCombo->currentData().toInt();
}
