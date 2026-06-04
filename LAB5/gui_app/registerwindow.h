#ifndef REGISTERWINDOW_H
#define REGISTERWINDOW_H

#include <QWidget>

namespace Ui {
class registerwindow;
}

class registerwindow : public QWidget
{
    Q_OBJECT

public:
    explicit registerwindow(QWidget *parent = nullptr);
    ~registerwindow();

private slots:
    void on_acceptLogin_clicked();

    void on_BackToMain_clicked();

private:
    Ui::registerwindow *ui;
};

#endif // REGISTERWINDOW_H
