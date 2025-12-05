#include "locationsql.h"

LocationSQL::LocationSQL(std::shared_ptr<Network> network) : m_net(network) {
}

// 数据库线程初始化函数---当线程开始的时候调用
void LocationSQL::initLocationDB() {
    connectDB();
    readSetting();
    readAll();
    createConnect();
}

// 返回实例对象
std::shared_ptr<LocationSQL> LocationSQL::createInstance(std::shared_ptr<Network> network)
{
    return std::make_shared<LocationSQL>(network);
}

// 获取本地User集合
const QVector<st_user> LocationSQL::getUserS() {
    return userVec;
}

// 获取本地Point集合
const QVector<st_point> LocationSQL::getPointS() {
    return pointVec;
}

// 获取本地Rect集合
const QVector<st_rect> LocationSQL::getRects() {
    return rectVec;
}

// 创建信号槽
void LocationSQL::createConnect() {
    // 将用户信息存储到本地数据库---做自动登录
    // connect(m_net.get(),&Network::e_saveUserInfo,this,&LocationSQL::createUser);

    // 将Point保存到本地数据库---做回收站
    // connect(m_net.get(),&Network::e_uploadPointSucc,this,&LocationSQL::createPoint);

    // 将Rect保存到本地数据库----做回收站
    // connect(m_net.get(),&Network::e_uploadRectSucc,this,&LocationSQL::createRect);

    // 读数据

    // 设置系统设置

}

// 连接到本地数据库
void LocationSQL::connectDB() {
    if (QSqlDatabase::contains("qt_sql_default_connection"))
    {
        database = QSqlDatabase::database("qt_sql_default_connection");
    }
    else
    {
        // 建立和SQlite数据库的连接
        database = QSqlDatabase::addDatabase("QSQLITE");
        // 设置数据库文件的名字
        database.setDatabaseName("GISClient.db");
    }

    if (!database.open())
    {
        qDebug() << "Error: Failed to connect database." << database.lastError();
    }
    else
    {
        qDebug()<<"open success";
    }
}

// 读取本地数据库中的软件设置
void LocationSQL::readSetting() {
    QSqlQuery q("select "
                "autoLogin, rememberPw "
                "from SystemSetting where id = 1;");
    while (q.next()) {
        qDebug()<<"autoLogin"<<q.value(0).toString();
        qDebug()<<"rememberPw"<<q.value(1).toString();
        emit e_SystemSetting(q.value(0).toString(),q.value(1).toString());
    }
}

// 写入User信息
void LocationSQL::createUser(const struct st_user user) {
    qDebug()<<"createUser";
    if (!database.isOpen()) {
        qDebug() << "数据库未打开";
        return;
    }

    if (!database.transaction()) {
        qDebug() << "开启事务失败:" << database.lastError().text();
        return;
    }

    QSqlQuery q;
    q.prepare("INSERT INTO User(username, pw, phnum, company, email, authcode, authcode_deadline) "
              "VALUES (?, ?, ?, ?, ?, ?, ?)");

    q.addBindValue(user.username);
    q.addBindValue(user.pw);
    q.addBindValue(user.phonenum);
    q.addBindValue(user.company);
    q.addBindValue(user.email);
    q.addBindValue(user.authcode);
    q.addBindValue(user.authcode_deadline);

    bool ok = q.exec();          // 关键：真正执行
    if (ok) {
        if (database.commit()) {
            qDebug() << "写入 User: username=" << user.username;
        } else {
            qDebug() << "提交失败:" << database.lastError().text();
        }
    } else {
        qDebug() << "SQL 执行失败:" << q.lastError().text();
        database.rollback();
    }
}

// 写入Point数据
void LocationSQL::createPoint(struct st_point point) {
    if (!database.isOpen()) {
        qDebug() << "数据库未打开";
        return;
    }

    if (!database.transaction()) {
        qDebug() << "开启事务失败:" << database.lastError().text();
        return;
    }

    qDebug()<<"point.date="<<point.date;
    QSqlQuery q;
    q.prepare("INSERT INTO Point(lon, lat, remark, username, date, location, coordinateSystem) "
              "VALUES (?, ?, ?, ?, ?, ?, ?)");

    q.addBindValue(point.lng);
    q.addBindValue(point.lat);
    q.addBindValue(point.remark);
    q.addBindValue(point.username);
    q.addBindValue(point.date);
    q.addBindValue("NAN");
    q.addBindValue(point.coordinateSystem);

    bool ok = q.exec();                  // 关键：真正执行
    if (ok) {
        if (database.commit()) {
            qDebug() << "写入 Point: username=" << point.username;
            emit e_addPointToTable(point);
        } else {
            qDebug() << "提交失败:" << database.lastError().text();
        }
    } else {
        qDebug() << "SQL 执行失败:" << q.lastError().text();
        database.rollback();
    }
}

// 写入Rect数据
void LocationSQL::createRect(const struct st_rect rect) {
    if (!database.isOpen()) {
        qDebug() << "数据库未打开";
        return;
    }

    if (!database.transaction()) {
        qDebug() << "开启事务失败:" << database.lastError().text();
        return;
    }

    // … 前面 transaction 判断不变 …
    QSqlQuery q;
    q.prepare("INSERT INTO Rect(lon1,lat1,lon2,lat2,remark,username,location,coordinateSystem) "
              "VALUES (?,?,?,?,?,?,?,?)");

    q.addBindValue(rect.swlng);
    q.addBindValue(rect.swlat);
    q.addBindValue(rect.nelng);
    q.addBindValue(rect.nelat);
    q.addBindValue(rect.remark);
    q.addBindValue(rect.username);
    q.addBindValue("NAN");
    q.addBindValue(rect.coordinateSystem);

    bool ok = q.exec();          // 关键：真正执行
    if (ok) {
        if (database.commit()) { // 写入成功
            qDebug() << "写入 Rect: username=" << rect.username;
            // 将新加到数据添加到回收表中
            emit e_addRectToTable(rect);
        } else {
            qDebug() << "提交失败:" << database.lastError().text();
        }
    } else {
        qDebug() << "SQL 执行失败:" << q.lastError().text();
        database.rollback();
    }
}

// 读出User信息
void LocationSQL::readUser() {
    QSqlQuery q("select "
                "username, pw, phnum, company, email, authcode, authcode_deadline, current_location "
                "from User;");
    userVec.clear();
    while (q.next()) {
        st_user u;
        u.username = q.value(0).toString();
        u.pw = q.value(1).toString();
        u.phonenum = q.value(2).toString();
        u.company = q.value(3).toString();
        u.email = q.value(4).toString();
        u.authcode = q.value(5).toString();
        u.authcode_deadline = q.value(6).toString();
        userVec.append(u);
    }
    qDebug()<<"读取到"<<userVec.size()<<"user条数据";
}

// 读出Point信息
void LocationSQL::readPoint() {
    QSqlQuery q("select "
                "lon, lat, remark, username, date, coordinateSystem "
                "from Point;");
    pointVec.clear();
    while (q.next()) {
        st_point point;
        point.lng = q.value(0).toDouble();
        point.lat = q.value(1).toDouble();
        point.remark = q.value(2).toString();
        point.username = q.value(3).toString();
        point.date = q.value(4).toString();
        point.coordinateSystem = q.value(5).toString();
        pointVec.append(point);
    }
    qDebug()<<"读取到"<<pointVec.size()<<"条point数据";
}

// 读出Rect信息
void LocationSQL::readRect() {
    QSqlQuery q("select "
                "lon1, lat1, lon2, lat2, remark, username, date, coordinateSystem "
                "from Rect;");
    rectVec.clear();
    while (q.next()) {
        st_rect rect;
        rect.swlng = q.value(0).toDouble();
        rect.swlat = q.value(1).toDouble();
        rect.nelng = q.value(2).toDouble();
        rect.nelat = q.value(3).toDouble();
        rect.remark = q.value(4).toString();
        rect.username = q.value(5).toString();
        rect.date = q.value(6).toString();
        rect.coordinateSystem = q.value(7).toString();
        rectVec.append(rect);
    }
    qDebug()<<"读取到"<<rectVec.size()<<"条rect数据";
}

// 读取本地数据库所有数据
void LocationSQL::readAll() {
    readUser();
    readPoint();
    readRect();

    // 讲数据库中的信息交给回收站
    emit e_ToRecycleBin(pointVec,rectVec);
}

// 删除User数据
bool LocationSQL::deleteUser(st_user) {
    return 0;
}

// 删除Point数据
bool LocationSQL::deletePoint(st_point point) {
    QSqlQuery q;
    q.prepare("DELETE FROM Point where lon = ? AND lat = ? AND remark = ? AND date = ?");
    q.addBindValue(point.lng);
    q.addBindValue(point.lat);
    q.addBindValue(point.remark);
    q.addBindValue(point.date);

    bool ok = q.exec(); // 执行SQL
    if(ok) {
        emit e_deletePointFinish();
    }
    return ok;

}

// 删除Rect数据
bool LocationSQL::deleteRect(st_rect rect) {
    if (!database.isOpen()) {
        qDebug() << "数据库未打开";
        return false;
    }

    // 检查是否已有活动事务
    bool alreadyInTransaction = database.rollback(); // 先尝试回滚未完成的事务

    if (!alreadyInTransaction) {
        // 如果没有活动事务，开启新事务
        if (!database.transaction()) {
            qDebug() << "开启事务失败:" << database.lastError().text();
            return false;
        }
    }

    QSqlQuery q(database); // 显式指定数据库连接
    q.prepare("DELETE FROM Rect WHERE lon1 = ? AND lat1 = ? AND lon2 = ? AND lat2 = ? AND remark = ? AND date = ?");

    q.addBindValue(rect.swlng);
    q.addBindValue(rect.swlat);
    q.addBindValue(rect.nelng);
    q.addBindValue(rect.nelat);
    q.addBindValue(rect.remark);
    q.addBindValue(rect.date);

    bool ok = q.exec();

    if (ok) {
        if (!alreadyInTransaction) {
            database.commit(); // 只在当前函数管理事务时提交
        }
        emit e_deleteRectFinish();
    } else {
        qDebug() << "SQL执行失败:" << q.lastError().text();
        if (!alreadyInTransaction) {
            database.rollback();
        }
    }

    return ok;
}

// 清空Point表
bool LocationSQL::clearAllPointData()
{
    if (!database.isOpen()) {
        qDebug() << "数据库未打开";
        return false;
    }

    QSqlQuery q(database);
    // TRUNCATE在SQLite中等同于DELETE FROM，但更快
    bool ok = q.exec("DELETE FROM Point");

    if (ok) {
        emit e_clearPointFinish(); // 修正信号名
    } else {
        qDebug() << "SQL执行失败:" << q.lastError().text();
    }

    return ok;


}

// 清空Rect表
bool LocationSQL::clearAllRectData() {
    if (!database.isOpen()) {
        qDebug() << "数据库未打开";
        return false;
    }

    QSqlQuery q(database);
    // TRUNCATE在SQLite中等同于DELETE FROM，但更快
    bool ok = q.exec("DELETE FROM Rect");

    if (ok) {
        emit e_clearRectFinish(); // 修正信号名
    } else {
        qDebug() << "SQL执行失败:" << q.lastError().text();
    }

    return ok;
}

// 清空数据库(Point Rect)
bool LocationSQL::clearPointandRect() {
    // if(clearAllPointData()){

    // }
    return 1;
}

// 设置自动登录
void LocationSQL::setAutoLogin(QString opt) {
    QSqlQuery q;
    q.prepare("UPDATE SystemSetting SET autoLogin = ? WHERE id = 1");
    q.addBindValue(opt);

    if (!q.exec()) {
        qDebug() << "setAutoLogin 失败:" << q.lastError().text();
    }
}

// 设置记住密码
void LocationSQL::setRememberPw(QString opt) {
    QSqlQuery q;
    q.prepare("UPDATE SystemSetting SET rememberPw = ? WHERE id = 1");
    q.addBindValue(opt);

    if (!q.exec()) {
        qDebug() << "setRememberPw 失败:" << q.lastError().text();
    }
}


