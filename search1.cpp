#include "search1.h"
#include "ui_search1.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QRegularExpression>

search1::search1(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::search1)
{
    ui->setupUi(this);

    // إعداد comboBox للاختيار
    ui->comboBox->addItem("Private Number", 1);
    ui->comboBox->addItem("Course Code", 3);
    ui->comboBox->addItem("Subject Headings", 4);
    ui->comboBox->addItem("Book Contents", 5);
    ui->comboBox->addItem("Title", 6);

    // إعداد الجدول
    ui->tableWidget->setColumnCount(17);
    ui->tableWidget->setHorizontalHeaderLabels({
        "Public number",
        "Private Number",
        "Characteristics of the scientific field",
        "Course Code",
        "Subject Headings",
        "Book Contents",
        "Title",
        "Author",
        "Mutual Author",
        "Publisher",
        "Place of Publication",
        "Publication Date",
        "Edition number",
        "International Number",
        "Language",
        "Section",
        "Type"
    });

    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
}

search1::~search1()
{
    delete ui;
}

// دالة لتطبيع النصوص (للبحث)
QString normalizeText(QString text)
{
    text = text.toLower().trimmed().simplified();
    text.replace("أ", "ا");
    text.replace("إ", "ا");
    text.replace("آ", "ا");
    text.replace("ة", "ه");
    text.replace("ى", "ي");

    QRegularExpression tashkeel("[\\u064B-\\u0652]");
    text.remove(tashkeel);

    text.remove(" "); // إزالة المسافات الداخلية أيضاً
    return text;
}

// دالة لتطبيع الرقم الخاص (حذف مسافات وأصفار زائدة)
QString normalizeNumber(QString num)
{
    num = num.trimmed().remove(" ");
    while (num.startsWith("0") && num.length() > 1)
        num.remove(0,1);
    return num;
}

void search1::on_pushButton_clicked()
{
    QString key = ui->lineEdit->text().trimmed();
    if (key.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Enter data to search");
        return;
    }

    int column = ui->comboBox->currentData().toInt();

    QFile file("library.csv");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Cannot open file");
        return;
    }

    ui->tableWidget->setSortingEnabled(false);
    ui->tableWidget->setRowCount(0);

    QTextStream in(&file);
    bool found = false;

    QString searchKey = (column == 1) ? normalizeNumber(key) : normalizeText(key);

    while (!in.atEnd())
    {
        QString line = in.readLine().replace("\r", "").replace("\n", "");
        if (line.isEmpty()) continue;

        // استخدم فاصل ثابت (مثلاً ',')، أو عدل حسب CSV الخاص بك
        QStringList data = line.split(",", Qt::KeepEmptyParts);

        // إذا بعض الأسطر فيها أقل من 17 عمود، أكمل بشكل آمن
        while (data.size() < 17)
            data.append("");

        bool match = false;

        if (column == 1)  // البحث بالرقم الخاص
        {
            QString fileNum = normalizeNumber(data[1]);
            if (fileNum.contains(searchKey)) // بحث جزئي لتغطية كل الحالات
                match = true;
        }
        else
        {
            QString cell = normalizeText(data[column]);
            if (cell.contains(searchKey))
                match = true;
        }

        if (match)
        {
            int row = ui->tableWidget->rowCount();
            ui->tableWidget->insertRow(row);

            for (int i = 0; i < 17; i++)
            {
                ui->tableWidget->setItem(row, i, new QTableWidgetItem(data[i].trimmed()));
            }
            found = true;
        }
    }

    file.close();
    ui->tableWidget->setSortingEnabled(true);

    if (!found)
    {
        QMessageBox::information(this, "Result", "No matching records found");
    }
}
