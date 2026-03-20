#include "delete2.h"
#include "ui_delete2.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

delete2::delete2(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::delete2)
{
    ui->setupUi(this);
    ui->comboBox->addItem("Private Number",1);
    ui->comboBox->addItem("Course Code", 3);
    ui->comboBox->addItem("Title", 6);
}

delete2::~delete2()
{
    delete ui;
}

void delete2::on_deleteptn_clicked()
{
    QString key = ui->deleteline->text().trimmed();

    if (key.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Enter value to delete");
        return;
    }

    int column = ui->comboBox->currentData().toInt();

    QFile file("library.csv");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Cannot open books.csv");
        return;
    }

    QTextStream in(&file);
    QStringList lines;
    bool deleted = false;
    bool firstLine = true;

    while (!in.atEnd()) {
        QString line = in.readLine();

        if (firstLine) {
            lines << line;
            firstLine = false;
            continue;
        }

        QStringList d = line.split(",");

        if (d.size() > column) {
            QString value = d[column];
            value = value.trimmed();
            value.remove('"');

            if (value.compare(key, Qt::CaseInsensitive) == 0) {
                deleted = true;
                continue;
            }
        }

        lines << line;
    }

    file.close();

    if (!deleted) {
        QMessageBox::information(this, "Result", "Book not found");
        return;
    }

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QMessageBox::critical(this, "Error", "Cannot write file");
        return;
    }

    QTextStream out(&file);
    for (const QString &l : lines)
        out << l << "\n";

    file.close();

    QMessageBox::information(this, "Done", "Book deleted successfully");
    ui->deleteline->clear();
}
