#include "registerwindow.h"
#include "ui_registerwindow.h"
#include "logger.hpp"
#include "mainwindow.h"

registerwindow::registerwindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::registerwindow)
{
    ui->setupUi(this);
}

registerwindow::~registerwindow()
{
    delete ui;
}

void registerwindow::on_acceptLogin_clicked()
{
    QString login = ui->loginEditforReg->text();
    QString password = ui->passEditforReg->text();
    if(UserManager::registerUser(login, password)){
        Logger::info("User registered");
        ui->labelStatus->setText("Пользователь был зарегистрирован");
    }
    else
    {
        Logger::warning("Registration failed");
        ui->labelStatus->setText(UserManager::errorStatus);
    }
}


void registerwindow::on_BackToMain_clicked()
{
    MainWindow* mnw = new MainWindow();
    mnw->show();
    this->close();
    Logger::info("Произошел переход на главное окно");
}

