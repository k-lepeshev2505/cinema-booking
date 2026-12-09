#include "addsessiondialog.h"
#include "ui_addsessiondialog.h"
#include "guihelpers.h"

using namespace Gui;

AddSessionDialog::AddSessionDialog(QWidget* parent)
    : QDialog(parent), ui_(std::make_unique<Ui::AddSessionDialog>()) {
    ui_->setupUi(this);
}

AddSessionDialog::~AddSessionDialog() = default;

void AddSessionDialog::run(Cinema& cinema) {
    Cinema& cinema_ = cinema;
    const auto halls = cinema_.getHalls();
    if (halls.empty()) { info(this, QStringLiteral("Сначала добавьте зал.")); return; }
    auto& dialog = *this;
    auto* name = ui_->titleEdit;
    auto* hall = ui_->hallCombo;
    for (const Hall& h : halls) hall->addItem(hallText(h), h.getId());
    auto* start = ui_->startEdit;
    auto* end = ui_->endEdit;
    start->setDateTime(QDateTime::currentDateTime());
    end->setDateTime(start->dateTime().addSecs(7200));
    while (dialog.exec() == QDialog::Accepted) {
        if (name->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, QStringLiteral("Проверка"), QStringLiteral("Введите название фильма."));
            continue;
        }
        try {
            const auto startsAt = DateTime::fromString(start->dateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm")).toStdString());
            const auto endsAt = DateTime::fromString(end->dateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm")).toStdString());
            if (!(startsAt < endsAt)) {
                QMessageBox::warning(this, QStringLiteral("Проверка"), QStringLiteral("Окончание должно быть позже начала."));
                continue;
            }
            const Session session = cinema_.addSession(name->text().toStdString(), hall->currentData().toInt(), startsAt, endsAt);
            info(this, QStringLiteral("Сеанс добавлен. ID: %1").arg(session.getId()));
            return;
        } catch (const std::exception& e) {
            QMessageBox::warning(this, QStringLiteral("Не удалось добавить сеанс"), QString::fromUtf8(e.what()));
        }
    }
}
