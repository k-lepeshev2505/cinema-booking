#include "halllayoutdialog.h"
#include "ui_halllayoutdialog.h"
#include "guihelpers.h"

using namespace Gui;

HallLayoutDialog::HallLayoutDialog(QWidget* parent)
    : QDialog(parent), ui_(std::make_unique<Ui::HallLayoutDialog>()) {
    ui_->setupUi(this);
}

HallLayoutDialog::~HallLayoutDialog() = default;

void HallLayoutDialog::run(const Hall& hall){
    HallLayoutDialog& dialog = *this;
    ui_->headingLabel->setText(hallText(hall));
    QTableWidget* table = ui_->seatsTable;

    fillSeats(table, hall, {});
    table->setSelectionMode(QAbstractItemView::NoSelection);

    dialog.exec();
}
