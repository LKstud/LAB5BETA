#include <logger.hpp>
QString UserManager::errorStatus = "Ошибка!";
void Logger::log(const QString& level, const QString& message){
    QString timestamp = QDateTime::currentDateTime().toString("dd-MM-yyyy hh:mm:ss");
    qDebug() << "[" + timestamp + "] " + "[" + level + "] " + message;
}
void Logger::info(const QString& message){
    log("INFO", message);
}

void Logger::warning(const QString& message){
    log("WARNING", message);
}

void Logger::debug(const QString& message){
    log("DEBUG", message);
}

void Logger::error(const QString& message, const char* file, int line){
    QString newmessage=QString("%1 / Файл: %2 / Строка: %3").arg(message).arg(file).arg(line);
    log("ERROR",newmessage);
}
QString UserManager::hashPassword(const QString& password){
    QString salt = "MySalt123";
    QByteArray hash = QCryptographicHash::hash((password + salt).toUtf8(), QCryptographicHash::Sha256);
    return hash.toHex();
}
bool UserManager::userExists(const QString& login){
    QFile file("users.csv");
    if(!file.open(QIODevice::ReadOnly)){
        return false;
    }
    QTextStream in(&file);
    while(!in.atEnd()){
        QString line = in.readLine();
        QStringList parts = line.split(",");
        if(parts.size() < 2){
            continue;
        }
        if(parts[0] == login){
            return true;
        }
    }
    return false;  
}

bool UserManager::registerUser(const QString& login, const QString& password){
    if(login.isEmpty() || password.isEmpty()){
        errorStatus = "Ошибка: логин и пароль незаполнены.";
        return false;
    }

    if(userExists(login)){
        errorStatus = "Ошибка: пользователь уже существует.";
        return false;
    }

    QFile file("users.csv");
    if(!file.open(QIODevice::Append)){
        errorStatus = "Ошибка: проблема с базой данных.";
        return false;
    }

    QTextStream out(&file);
    out
        << login
        << ","
        << hashPassword(password)
        << "\n";
    return true;

}
bool UserManager::loginUser(const QString& login,const QString& password){
    QFile file("users.csv");
    if(!file.open(QIODevice::ReadOnly)){
        errorStatus = "Ошибка: проблема с базой данных (пользователи не были найдены).";
        return false;
    }
    QString hash = hashPassword(password);
    QTextStream in(&file);
    while(!in.atEnd()){
        QString line = in.readLine();
        QStringList parts = line.split(",");
        if(parts.size() < 2)
            continue;
        if(parts[0] == login){
            if(parts[1] == hash){
                return true;
            }
            else{
                errorStatus = "Ошибка: неправильный пароль.";
                return false;
            }
        }
    }
    errorStatus = "Ошибка: пользователь с этим логином не найден.";
    return false;
}
bool copyDirectory(const QString& srcPath, const QString& destPath) {
    QDir srcDir(srcPath);
    if (!srcDir.exists()) return false;
    QDir().mkpath(destPath);
    for (const QString& file : srcDir.entryList(QDir::Files)) {
        QFile::copy(srcPath + "/" + file, destPath + "/" + file);
    }
    for (const QString& dir : srcDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
        copyDirectory(srcPath + "/" + dir, destPath + "/" + dir);
    }
    return true;
}
