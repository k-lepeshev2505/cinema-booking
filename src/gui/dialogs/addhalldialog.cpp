#include "addhalldialog.h"
#include "ui_addhalldialog.h"
#include "guihelpers.h"

using namespace Gui;

AddHallDialog::AddHallDialog(QWidget* parent)
    : QDialog(parent), ui_(std::make_unique<Ui::AddHallDialog>()) {
    ui_->setupUi(this);
}

AddHallDialog::~AddHallDialog() = default;

void AddHallDialog::run(Cinema& cinema) {
    Cinema& cinema_ = cinema;
    auto& dialog = *this;
    auto* name = ui_->nameEdit;
    auto* rows = ui_->rowsSpin;
    auto* seats = ui_->seatsSpin;
    while (dialog.exec() == QDialog::Accepted) {
        if (name->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, QStringLiteral("Проверка"), QStringLiteral("Название не должно быть пустым."));
            continue;
        }
        try {
            const Hall hall = cinema_.addHall(name->text().toStdString(), rows->value(), seats->value());
            info(this, QStringLiteral("Зал добавлен. ID: %1").arg(hall.getId()));
            return;
        } catch (const std::exception& e) {
            QMessageBox::warning(this, QStringLiteral("Не удалось добавить зал"), QString::fromUtf8(e.what()));
        }
    }
}
