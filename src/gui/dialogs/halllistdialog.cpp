#include "halllistdialog.h"
#include "ui_halllistdialog.h"
#include "guihelpers.h"

using namespace Gui;

HallListDialog::HallListDialog(QWidget* parent)
    : QDialog(parent), ui_(std::make_unique<Ui::HallListDialog>()) {
    ui_->setupUi(this);
}

HallListDialog::~HallListDialog() = default;

void HallListDialog::run(Cinema& cinema) {
    Cinema& cinema_ = cinema;
    HallListDialog& dialog = *this;
    QTableWidget* table = ui_->hallsTable;

    configureTable(table);

    const std::vector<Hall> halls = cinema_.getHalls();
    ui_->emptyLabel->setVisible(halls.empty());

    for(const Hall& hall : halls)
        appendRow(table, {num(hall.getId()), qs(hall.getName()), num(hall.getRowCount()), num(hall.getSeatsPerRow())});

    dialog.exec();
}
