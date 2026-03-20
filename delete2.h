#ifndef DELETE2_H
#define DELETE2_H

#include <QDialog>

namespace Ui {
class delete2;
}

class delete2 : public QDialog
{
    Q_OBJECT

public:
    explicit delete2(QWidget *parent = nullptr);
    ~delete2();

private slots:
    void on_deleteptn_clicked();

private:
    Ui::delete2 *ui;
};

#endif // DELETE2_H
