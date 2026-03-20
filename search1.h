#ifndef SEARCH1_H
#define SEARCH1_H

#include <QDialog>

namespace Ui {
class search1;
}

class search1 : public QDialog
{
    Q_OBJECT

public:
    explicit search1(QWidget *parent = nullptr);
    ~search1();

private slots:
    void on_pushButton_clicked();

private:
    Ui::search1 *ui;
};

#endif // SEARCH1_H
