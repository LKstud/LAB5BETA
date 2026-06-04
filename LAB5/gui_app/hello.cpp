#include "hello.h"
#include "ui_hello.h"
#include <QDir>
#include <QRandomGenerator>
#include <QPixmap>
#include <logger.hpp>
#include "mainwindow.h"

Hello::Hello(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Hello)
{
    ui->setupUi(this);
    ui->label->setPixmap(QPixmap("photos/zagl.png"));
}

Hello::~Hello()
{
    delete ui;
}

void Hello::on_btnRandomPhoto_clicked()
{
    QDir dir("photos");
    QStringList photos = dir.entryList( {"*.png"},QDir::Files);
    int randomIndex = QRandomGenerator::global()->bounded(photos.size());
    QString photoPath ="photos/" + photos[randomIndex];
    QPixmap pixmap(photoPath);
    ui->label->setPixmap(pixmap);
    Logger::info("Выбрано случайное фото");
}


void Hello::on_BackToMain_clicked()
{
    MainWindow* mnw = new MainWindow();
    mnw->show();
    this->close();
    Logger::info("Произошел переход на главное окно");
}

