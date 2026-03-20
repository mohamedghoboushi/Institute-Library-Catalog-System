#ifndef SUPPO_H
#define SUPPO_H

#include <QDialog>

namespace Ui {
class suppo;
}

class suppo : public QDialog
{
    Q_OBJECT

public:
    explicit suppo(QWidget *parent = nullptr);
    ~suppo();

private:
    Ui::suppo *ui;
};

#endif // SUPPO_H
