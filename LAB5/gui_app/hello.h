#ifndef HELLO_H
#define HELLO_H

#include <QWidget>

namespace Ui {
class Hello;
}

class Hello : public QWidget
{
    Q_OBJECT

public:
    explicit Hello(QWidget *parent = nullptr);
    ~Hello();

private slots:
    void on_btnRandomPhoto_clicked();

    void on_BackToMain_clicked();

private:
    Ui::Hello *ui;
};

#endif // HELLO_H
