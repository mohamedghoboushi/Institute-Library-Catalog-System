#include "suppo.h"
#include "ui_suppo.h"

suppo::suppo(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::suppo)
{
    ui->setupUi(this);
}

suppo::~suppo()
{
    delete ui;
}
