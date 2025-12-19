#ifndef NETWORK_H
#define NETWORK_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonValue>
#include <memory>
#include <QTimer>
#include <map>

// 注册枚举值
enum class RegisterResult
{
    OK,                 // 注册成功
    USERNAME_EXISTED,   // 用户名已经存在
    REGISTER_ERROR      // 因其他原因注册失败
};

// 登录枚举值
enum class CheckResult
{
    OK,                     // 验证通过
    USERNAME_ERROR,         // 查无此人
    PASSWD_ERROR,           // 密码错误
    USER_LANDED,            // 该用户已在别处登录
    AUTHCODE_ERROR,         // 授权码错误
    AUTHCODE_TIMEOUT,       // 授权码过期
    AUTHCODE_PASSWD_ERROR,  // 授权码和密码错误
    NOTHING,                // 返回空
    LOGIN_ERROR             // 因其他原因登录失败
};

// 数据上传结果枚举值
enum class AddDataResult
{
    OK,             // 上传成功
    ERROR           // 上传失败
};


struct st_point
{
    QString username = "NALL";
    int id;
    QString coordinateSystem = "NALL";
    double lng;
    double lat;
    double altitude = 0;
    QString type = "NALL";
    QString remark = "NALL";
    QString date = "NALL";

    void clear() {
        username = "NALL";
        id = 0;
        coordinateSystem = "NALL";
        lng = 0;
        lat = 0;
        altitude = -0;
        type = "NALL";
        remark = "NALL";
        date = "NALL";
    }
};

struct st_rect
{
    QString username = "NALL";
    int id;
    QString coordinateSystem = "NALL";
    double swlng;
    double swlat;
    double nelng;
    double nelat;
    double altitude = 0;
    QString type;
    QString remark = "NALL";
    QString date;

    void clear() {
        username = "NALL";
        id = 0;
        coordinateSystem = "NALL";
        swlng = 0;
        swlat = 0;
        nelng = 0;
        nelat = 0;
        altitude = 0;
        type = "NALL";
        remark = "NALL";
        date = "NALL";
    }
};

struct st_user
{
    QString username = "-1";
    QString pw = "NAN";
    QString phonenum = "NAN";
    QString company = "NAN";
    QString email = "NAN";
    QString authcode = "NAN";
    QString authcode_deadline = "NAN";
};

// 策略函数
typedef std::function<void(const QJsonObject&)> Strategy;



class Network:public QObject
{
    Q_OBJECT
public:
    Network();
    ~Network();
    void start();

    // 初始化
    static std::shared_ptr<Network> createInstance();

    // 创建信号槽
    void createConnect();

    // 连接服务器
    void connectToNet(QString,uint);

    // 服务器重连
    void doReconnect();

    // 解析报文
    void parseMessage(QString msg);

    // 发送Json数据
    void sendJsonMessage(const QJsonObject &json);
/******************向服务器发送数据***************************/

    // 校验注册
    void checkRegister(QString,QString,QString,QString,QString);

    // 校验登录
    void checkLogin(QString,QString,QString,QString compulsory = "no");

    // 获取历史数据
    void getHistoryData();

    // 上传单点数据
    void uploadPointData(st_point);

    // 上传矩形数据
    void uploadRectData(st_rect);

    // 删除单点数据
    void removePointData(st_point);

    // 删除矩形数据
    void removeRectData(st_rect);

/*********************处理服务器返回的确认报文**************************/
    // 处理登录结果
    void handle_LoginResult(const QJsonObject &);

    // 处理注册结果
    void handle_RegisterResult(const QJsonObject &);

    // 处理Point上传结果
    void handle_addPointResult(const QJsonObject &);

    // 处理Rect上传结果
    void handle_addRectResult(const QJsonObject &);

    // 处理Point删除结果
    void handle_removePointResult(const QJsonObject &);

    // 处理Rect删除结果
    void handle_removeRectResult(const QJsonObject &);

    // 接收历史数据
    void handle_getHistoryData(const QJsonObject &);

    // 修改用户信息结果
    void handle_updataUserResult(const QJsonObject &);

    // 强制退出
    void handle_pleaseExit(const QJsonObject &);

    // 接收回复的心跳包
    void handle_keepalive(const QJsonObject &);

    /*****************用户信息***************/
    // 获取用户信息
    QString Username();

    QString Pw();

    QString Phonenum();

    QString Company();

    QString Email();

    QString Authcode();

    QString Authcode_deadline();

    st_user UserAllInfo();

    // 用户信息初始化
    void getUserInfo(QString, QString, QString, QString, QString,QString,QString);

    // 更改用户信息
    void updataUserData(QString,QString,QString,QString,QString);

private:
    void keepaLive();



signals:
    // 校验登录成功
    void LoginResult(CheckResult);

    // 检验注册成功
    void e_RegisterResult(RegisterResult);

    // 当前登录的用户信息（登记在本地数据库中）
    void e_saveUserInfo(st_user);

    // 上传Point成功
    void e_uploadPointSucc(st_point);

    // 上传Rect成功
    void e_uploadRectSucc(st_rect);

    // 删除Point成功
    void e_removePointSucc(st_point);

    // 删除Rect成功
    void e_removeRectSucc(st_rect);

    // 网络断开
    void net_disconnect();

    // 网络连接
    void net_connect();

    // 强制关闭软件
    void e_forceClose();

    // 绘制历史Point
    void e_HistoryPoint(st_point);

    // 绘制历史Rect
    void e_HistoryRect(st_rect);




private:
    QTcpSocket* m_socket = nullptr;
    QByteArray m_recvBuf;   // 拼包缓存

    // 设置定时器，重连的时候用
    QTimer* m_reconnectTimer = nullptr;
    bool        m_userClosed = false;         // 想停的时候置true
    const int RECONNECT_MS = 3000;            // 固定3 s

    // 长连接定时器
    QTimer* keepLiverTimer = nullptr;
    const int KEEPLIVE_MS = 30000;

    // 当前用户信息
    struct st_user user;

    QString m_username = "-1";
    QString m_pw;
    QString m_phonenum;
    QString m_company;
    QString m_email;
    QString m_authcode;
    QString m_authcode_deadline;

    // 策略表
    const std::map<QString, Strategy> m_strategies = {
        {"LoginResult", [this](const QJsonObject &o){ handle_LoginResult(o); }},
        {"RegisterResult",[this](const QJsonObject &o){ handle_RegisterResult(o); }},
        {"addPointResult",[this](const QJsonObject &o){ handle_addPointResult(o); }},
        {"addRectResult",[this](const QJsonObject &o){ handle_addRectResult(o); }},
        {"removePointResult",[this](const QJsonObject &o){ handle_removePointResult(o); }},
        {"removeRectResult",[this](const QJsonObject &o){ handle_removeRectResult(o); }},
        {"updataUserResult",[this](const QJsonObject &o){ handle_updataUserResult(o); }},
        {"historyData",[this](const QJsonObject &o){handle_getHistoryData(o);}},
        {"pleaseExit",[this](const QJsonObject &o){handle_pleaseExit(o);}},
        {"keepaliveResult",[this](const QJsonObject &o){handle_keepalive(o);}}
        // 新增更多
    };


};




#endif // NETWORK_H
