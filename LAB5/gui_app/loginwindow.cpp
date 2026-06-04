#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "logger.hpp"
#include "hello.h"
#include "mainwindow.h"

LoginWindow::LoginWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

void LoginWindow::on_acceptLogin_clicked()
{
    QString login = ui->loginEdit->text();
    QString password = ui->passEdit->text();
    if(UserManager::loginUser(login,password)){
        Logger::info("Вход успешен");
        Hello* afterlogin = new Hello;
        afterlogin->show();
        this->close();
    }
    else{
        Logger::warning("Ошибка входа");
        ui->errLine->setText(UserManager::errorStatus);
    }
}


void LoginWindow::on_BackToMain_clicked()
{
    MainWindow* mnw = new MainWindow();
    mnw->show();
    this->close();
    Logger::info("Произошел переход на главное окно");
}

