#include "store.h"
#include "ui_store.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

store::store(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::store)
{
    ui->setupUi(this);
}

store::~store()
{
    delete ui;
}

void store::on_savebtn_clicked()
{
    QString public_number =ui->storepub->text();
    QString private_number =ui->storepn->text();
    QString cocf =ui->storecocf->text();
    QString cource_code =ui->storecc->text();
    QString subject_headings =ui->storesh->text();
    QString book_contents =ui->storebc->text();
    QString title =ui->storeti->text();
    QString outher =ui->storeou->text();
    QString mutual_outher =ui->storemou->text();
    QString publisher =ui->storepubl->text();
    QString palceof_publication =ui->storeplacepul->text();
    QString publication_date =ui->storepubldate->text();
    QString edition_num=ui->storeen->text();
    QString international_number =ui->storeintern->text();
    QString language =ui->storelang->text();
    QString section =ui->storesection->text();
    QString type =ui->storetype->text();
    QFile file("library.csv");

    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Cannot open file");
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    if (file.size() == 0) {
        out << "\xEF\xBB\xBF";
    }
    auto clean = [](QString s) {
        s.replace("\r", " ");
        s.replace("\n", " ");
        s.replace("\"", "\"\"");
        return "\"" + s.trimmed() + "\"";
    };

    out

        << ui->storepub->text() << ","
        << ui->storepn->text() << ","
        << ui->storecocf->text() << ","
        << ui->storecc->text() << ","
        << ui->storesh->text() << ","
        << ui->storebc->text() << ","
        << ui->storeti->text() << ","
        << ui->storeou->text() << ","
        << ui->storemou->text() << ","
        << ui->storepubl->text() << ","
        << ui->storeplacepul->text() << ","
        << ui->storepubldate->text() << ","
        << ui->storeen->text() << ","
        << ui->storeintern->text() << ","
        << ui->storelang->text() << ","
        << ui->storesection->text() << ","
        << ui->storetype->text()
        << "\n";

    file.close();

    QMessageBox::information(this, "Saved", "Data saved successfully ✔");
}


