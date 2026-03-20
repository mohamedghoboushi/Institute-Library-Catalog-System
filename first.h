#ifndef FIRST_H
#define FIRST_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class first;
}
QT_END_NAMESPACE

class first : public QMainWindow
{
    Q_OBJECT

public:
    first(QWidget *parent = nullptr);
    ~first();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void on_storeptn_clicked();

    void on_searchptn_clicked();

    void on_editptn_clicked();

    void on_deleteptn1_clicked();

    void on_suppor_clicked();

    void on_about1_clicked();

private:
    Ui::first *ui;
};
#endif // FIRST_H
