#include "ticketsearchdialog.h"
#include "ui_ticketsearchdialog.h"
#include "guihelpers.h"

TicketSearchDialog::TicketSearchDialog(QWidget* parent) : QDialog(parent), ui_(std::make_unique<Ui::TicketSearchDialog>()){
    ui_->setupUi(this);
}

TicketSearchDialog::~TicketSearchDialog() = default;

std::optional<int> TicketSearchDialog::choose(){
    if(exec() != QDialog::Accepted)
        return {};

    return ui_->ticketIdSpin->value();
}
