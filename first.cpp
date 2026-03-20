#include "first.h"
#include "ui_first.h"
#include <QPainter>
#include <QPaintEvent>
#include "store.h"
#include "search1.h"
#include "edit.h"
#include "delete2.h"
#include "suppo.h"
#include "about.h"

first::first(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::first)
{
    ui->setupUi(this);

}
first::~first()
{
    delete ui;
}
void first::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QPixmap cover_2("moon.jpg");

    painter.drawPixmap(0, 0, this->width(), this->height(), cover_2);

    QMainWindow::paintEvent(event);
}


void first::on_storeptn_clicked()
{
    store *b = new store();
    b->show();
}


void first::on_searchptn_clicked()
{
    search1 *t = new search1();
    t->show();
}


void first::on_editptn_clicked()
{
    edit *e = new edit();
    e->show();
}
void first::on_deleteptn1_clicked()
{
    delete2 *r = new delete2();
    r->show();
}


void first::on_suppor_clicked()
{
    suppo *s = new suppo();
    s->show();
}


void first::on_about1_clicked()
{
    About *a = new About();
    a->show();
}

