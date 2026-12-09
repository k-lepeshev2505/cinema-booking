#include "sessionlistdialog.h"
#include "ui_sessionlistdialog.h"
#include "guihelpers.h"

using namespace Gui;

SessionListDialog::SessionListDialog(QWidget* parent)
    : QDialog(parent), ui_(std::make_unique<Ui::SessionListDialog>()){
    ui_->setupUi(this);
}

SessionListDialog::~SessionListDialog() = default;

void SessionListDialog::refreshSessions(Cinema& cinema){
    QComboBox* halls = ui_->hallCombo;
    QDateEdit* date = ui_->dateEdit;
    QCheckBox* useDate = ui_->useDateCheck;
    QLineEdit* title = ui_->titleEdit;
    QTableWidget* table = ui_->sessionsTable;
    QLabel* count = ui_->countLabel;

    SessionFilter filter;

    if(halls->currentData().toInt() > 0)
        filter.hallId = halls->currentData().toInt();
    if(useDate->isChecked())
        filter.startsOn = DateTime::fromString((date->date().toString(QStringLiteral("yyyy-MM-dd")) + QStringLiteral(" 00:00")).toStdString());
    if(!title->text().trimmed().isEmpty())
        filter.filmTitle = title->text().toStdString();

    const std::vector<Session> sessions = cinema.getSessions(filter);
    table->setRowCount(0);

    for(const Session& session : sessions){
        const Hall hall = cinema.getHall(session.getHallId());
        appendRow(table, {num(session.getId()), qs(session.getFilmTitle()), num(hall.getId()), qs(hall.getName()),
            qs(session.getStartsAt().getDateTime()), qs(session.getEndsAt().getDateTime())});
    }

    count->setText(QStringLiteral("Найдено сеансов: %1").arg(table->rowCount()));
}

void SessionListDialog::openSelectedSession(Cinema& cinema){
    QTableWidget* table = ui_->sessionsTable;

    if(table->currentRow() < 0){
        info(this, QStringLiteral("Выберите сеанс в таблице."));
        return;
    }

    Gui::showSession(cinema, table->item(table->currentRow(), 0)->text().toInt(), this);
}

void SessionListDialog::run(Cinema& cinema){
    Cinema& cinema_ = cinema;
    SessionListDialog& dialog = *this;
    QComboBox* halls = ui_->hallCombo;

    halls->addItem(QStringLiteral("Все залы"), 0);

    for(const Hall& hall : cinema_.getHalls())
        halls->addItem(hallText(hall), hall.getId());

    QDateEdit* date = ui_->dateEdit;
    date->setDate(QDate::currentDate());

    QCheckBox* useDate = ui_->useDateCheck;
    connect(useDate, &QCheckBox::toggled, date, &QDateEdit::setEnabled);

    QTableWidget* table = ui_->sessionsTable;
    configureTable(table);

    QPushButton* apply = ui_->applyButton;
    QPushButton* open = ui_->openButton;

    connect(apply, &QPushButton::clicked, &dialog, [&]{safely(&dialog, [&]{refreshSessions(cinema_); }); });
    connect(open, &QPushButton::clicked, &dialog, [&]{
        safely(&dialog, [&]{openSelectedSession(cinema_); });
    });

    refreshSessions(cinema_);
    dialog.exec();
}
