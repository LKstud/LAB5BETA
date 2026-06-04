#pragma once
#include <QString>
#include <QDateTime>
#include <QDebug>
#include <QCryptographicHash>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QCoreApplication>
#include <QFile>
class Logger{
public:
    static void info(const QString& message);
    static void warning(const QString& message);
    static void debug(const QString& message);
    static void error(const QString& message, const char* file, int line);
private:
    static void log(const QString& level, const QString& message);
};

class UserManager{
public:
    static bool registerUser(const QString& login, const QString& password);
    static bool loginUser(const QString& login, const QString& password);
    static QString errorStatus;
private:
    static QString hashPassword(const QString& password);
    static bool userExists(const QString& login);
};
