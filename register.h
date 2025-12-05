#ifndef REGISTER_H
#define REGISTER_H

#include <QWidget>
#include <QMouseEvent>
#include <memory>
#include <QMessageBox>
#include <QTimer>
#include <QPropertyAnimation>

#include "network.h"

namespace Ui {
class Register;
}

// 注册模块
class Register : public QWidget
{
    Q_OBJECT

public:
    explicit Register(std::shared_ptr<Network> network = nullptr,QWidget *parent = nullptr);
    ~Register();

    // 连接信号槽
    void createConnect();

    // 设置图片资源
    void setPicRes();

    // 设置按钮、输入框控件样式
    void setBtStyle();

private slots:
    void on_pushButton_exit_clicked();
    void on_pushButton_submit_clicked();

signals:
    // 关闭窗口
    void closeCWin();
    // 注册成功
    void registerSuccess();

    /*****************网络信号***************/
    void e_checkRegister(QString, QString, QString, QString, QString);
protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

    // 信息提示窗口
    void noticeWindow(QString message);

private:
    Ui::Register *ui;

    // 用户名、密码、授权码、手机号、公司名、Email
    QString m_username;     // 用户名
    QString m_passwd;       // 密码
    QString m_phonenumber;  // 手机号
    QString m_companyname;  // 公司名
    QString m_email;        // 邮箱

    // 拖动
    bool m_dragging = false;
    QPointF m_dragPosition;

    // 网络
    std::shared_ptr<Network> m_net;
};

#endif // REGISTER_H
