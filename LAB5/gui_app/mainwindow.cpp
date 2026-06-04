#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <logger.hpp>
#include "loginwindow.h"
#include "registerwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow){
    ui->setupUi(this);
}

MainWindow::~MainWindow(){
    delete ui;
}

void MainWindow::on_Login_clicked()
{
    LoginWindow* login = new LoginWindow();
    login->show();
    this->close();
    Logger::info("Произошел переход на окно входа");
}


void MainWindow::on_Register_clicked()
{
    registerwindow* reg = new registerwindow();
    reg->show();
    this->close();
    Logger::info("Произошел переход на окно регистрации");
}

