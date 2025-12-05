#ifndef LOCATIONSQL_H
#define LOCATIONSQL_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <memory>
#include <QMessageBox>
#include <QDateTime>

#include "network.h"

class LocationSQL :public QObject
{
    Q_OBJECT
public:
    LocationSQL(std::shared_ptr<Network> network = nullptr);

    // 数据库线程初始化函数
    void initLocationDB();

    // 初始化
    static std::shared_ptr<LocationSQL> createInstance(std::shared_ptr<Network> network = nullptr);

    /*****************公共数据接口***************/
    // 获取本地User集合
    const QVector<st_user> getUserS();

    // 获取本地Point集合
    const QVector<st_point> getPointS();

    // 获取本地Rect集合
    const QVector<st_rect> getRects();

    /*****************系统设置***************/
    // 设置自动登录
    void setAutoLogin(QString);

    // 设置记住密码
    void setRememberPw(QString);

    // 创建信号槽
    void createConnect();

    // 连接到本地数据库
    void connectDB();

    // 读取软件参数设置
    void readSetting();

    /*****************写入数据***************/
    // 写入用户信息
    void createUser(const struct st_user);

    // 写入Point数据
    void createPoint(const struct st_point);

    // 写入Rect数据
    void createRect(const struct st_rect);

    /*****************读出数据***************/
    // 读出User信息
    void readUser();

    // 读出Point数据
    void readPoint();

    // 读出Rect数据
    void readRect();

    // 读出所有数据
    void readAll();

    /*****************删除数据***************/
    // 删除User数据
    bool deleteUser(st_user);

    // 删除Point数据
    bool deletePoint(st_point);

    // 删除Rect数据
    bool deleteRect(st_rect);

    // 清空Point表
    bool clearAllPointData();

    // 清空Rect表
    bool clearAllRectData();

    // 清空回收站（Point/Rect）
    bool clearPointandRect();


signals:
    // 系统设置---传递给login
    void e_SystemSetting(QString, QString);

    // 将数据库中的信息交给回收站
    void e_ToRecycleBin(QVector<st_point>,QVector<st_rect>);

    // 在数据库中删除Point成功
    void e_deletePointFinish();

    // 在数据库中删除Rect成功
    void e_deleteRectFinish();

    // 将已入库的Point添加到表中
    void e_addPointToTable(st_point);

    // 将已入库的Rect添加到表中
    void e_addRectToTable(st_rect);

    // 清空数据库中Point表成功
    void e_clearPointFinish();

    // 清空数据库中Rect表成功
    void e_clearRectFinish();

private:
    // 数据库
    QSqlDatabase database;

    // 网络
    std::shared_ptr<Network> m_net;

    // 用户信息
    QVector<st_user> userVec;

    // Point列表
    QVector<st_point> pointVec;

    // Rect列表
    QVector<st_rect> rectVec;

    // 软件设置
    QString autoLogin = "NO";
    QString remeberPw = "NO";

};

#endif // LOCATIONSQL_H
