#include "edit.h"
#include "ui_edit.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

edit::edit(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::edit)
{
    ui->setupUi(this);
    ui->comboBox->addItem("Private Number",1);
    ui->comboBox->addItem("Course Code", 3);
    ui->comboBox->addItem("Title", 6);
}

edit::~edit()
{
    delete ui;
}

void edit::on_searchptn_clicked()
{
    QString key = ui->searchline->text().trimmed();

    if (key.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Enter value to search");
        return;
    }

    int column = ui->comboBox->currentData().toInt(); // 1=Private Number, 3=Course Code, 6=Title

    QFile file("library.csv");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Cannot open library.csv");
        return;
    }

    QTextStream in(&file);
    bool found = false;

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList d = line.split(",");

        if (d.size() < 17)
            continue;

        if (d[column].compare(key, Qt::CaseInsensitive) == 0) {
            found = true;

            // حط القيمة اللي كتبتها في البحث في الـ QLineEdit المناسب
            if (column == 1) ui->editpn->setText(key);        // Private Number
            if (column == 3) ui->editcc->setText(key);        // Course Code
            if (column == 6) ui->editti->setText(key);        // Title

            // باقي القيم من CSV
            if (column != 1) ui->editpn->setText(d.at(0));
            if (column != 3) ui->editcc->setText(d.at(3));
            if (column != 6) ui->editti->setText(d.at(6));

            ui->editpn->setText(d.at(0));
            ui->editpub->setText(d.at(1));
             ui->editcocf->setText(d.at(2))
          ; ui->editcc->setText(d.at(3)); ui->editsh->setText(d.at(4)); ui->editbc->setText(d.at(5)); ui->editti->setText(d.at(6)); ui->editou->setText(d.at(7)); ui->editmou->setText(d.at(8)); ui->editpubl->setText(d.at(9)); ui->editplacepul->setText(d.at(10)); ui->editpubldate->setText(d.at(11)); ui->editen->setText(d.at(12)); ui->editintern->setText(d.at(13)); ui->editlang->setText(d.at(14)); ui->editsection->setText(d.at(15)); ui->edittype->setText(d.at(16)); break;
            break;
        }
    }

    file.close();

    if (!found)
        QMessageBox::information(this, "Result", "Book not found");
}


void edit::on_editptn_clicked()
{
    QFile file("library.csv");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Cannot open file");
        return;
    }

    QStringList lines;
    QTextStream in(&file);

    QString key = ui->searchline->text().trimmed();
    int column = ui->comboBox->currentData().toInt();

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList d = line.split(",");

        if (d.size() == 17 && d[column] == key) {
            d = {
                ui->editpn->text(),
                ui->editpub->text(),
                ui->editcocf->text(),
                ui->editcc->text(),
                ui->editsh->text(),
                ui->editbc->text(),
                ui->editti->text(),
                ui->editou->text(),
                ui->editmou->text(),
                ui->editpubl->text(),
                ui->editplacepul->text(),
                ui->editpubldate->text(),
                ui->editen->text(),
                ui->editintern->text(),
                ui->editlang->text(),
                ui->editsection->text(),
                ui->edittype->text()
            };
            line = d.join(",");
        }

        lines << line;
    }

    file.close();

    file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate);
    QTextStream out(&file);
    for (const QString &l : lines)
        out << l << "\n";

    file.close();

    QMessageBox::information(this, "Saved", "Book updated successfully");
}


void edit::on_clearptn_clicked()
{
    ui->editpn->clear();
    ui->editpub->clear();
    ui->editcocf->clear();
    ui->editcc->clear();
    ui->editsh->clear();
    ui->editbc->clear();
    ui->editti->clear();
    ui->editou->clear();
    ui->editmou->clear();
    ui->editpubl->clear();
    ui->editplacepul->clear();
    ui->editpubldate->clear();
    ui->editen->clear();
    ui->editintern->clear();
    ui->editlang->clear();
    ui->editsection->clear();
    ui->edittype->clear();
}

