#include "login.h"
#include "ui_login.h"

login::login(std::shared_ptr<Network> network,std::shared_ptr<LocationSQL> location,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::login),
    m_net(network),
    m_locationBD(location),
    m_register(new Register(network)),
    m_doc(new doc)
{
    ui->setupUi(this);

    // 无边框设置
    this->setWindowFlags(Qt::FramelessWindowHint);  // 隐藏顶部
    this->setAttribute(Qt::WA_TranslucentBackground); // 设置透明背景

    ui->widget_3->setStyleSheet(
        "background-color: white;"
        "border-radius: 16px;"
        );
    ui->widget_3->setGeometry(0, 0, this->width(), this->height());

    // 初始化设置
    setPicRes();
    setBtStyle();
    setHyperLink();
    createConnect();
}

login::~login()
{
    delete ui;
    delete m_register;
    delete m_doc;
}

// 监控键盘事件
void login::keyPressEvent(QKeyEvent *ev) {
    // 按下（大小）enter登录
    if(ev->key() == Qt::Key_Return) {
        on_pushButton_login_clicked();
    }
    if(ev->key() == Qt::Key_Enter) {
        on_pushButton_login_clicked();
    }
}

// 注册信号槽
void login::createConnect()
{
    connect(m_register,&Register::closeCWin,this,[this](){
        this->setGeometry(m_register->geometry());  // 保持位置一致
        this->show();
        m_register->hide();
    });
    // 注册成功
    connect(m_register,&Register::registerSuccess,this,[this](){
        this->setGeometry(m_register->geometry());  // 保持位置一致
        this->show();
        m_register->hide();
        noticeWindow("注册成功");
    });

    connect(m_net.get(), &Network::LoginResult, this,
            [this](CheckResult result)
            {
                if (result == CheckResult::OK) {
                    emit e_setAutoLogin(autoLogin);
                    emit e_setRememberPw(remeberPw);
                    emit e_sendLoginSuccess();
                } else if(result == CheckResult::PASSWD_ERROR) {
                    noticeWindow("密码错误!");
                } else if(result == CheckResult::USERNAME_ERROR) {
                    noticeWindow("查询不到该用户!");
                } else if(result == CheckResult::LOGIN_ERROR) {
                    noticeWindow("登录异常!");
                } else if(result == CheckResult::USER_LANDED) {
                    int ret = QMessageBox::question(this, "question",
                                "当前用户已在别处登录，确定要强制登录吗？",
                                QMessageBox::Yes,
                                QMessageBox::Cancel);
                    if(ret == QMessageBox::Yes)
                    {
                        emit e_checkLogin(m_username,m_passwd,m_authcode,"yes");
                    }
                    else if(ret == QMessageBox::Cancel)
                    {
                        // nothing
                    }
                } else if(result == CheckResult::AUTHCODE_ERROR) {
                    noticeWindow("授权码错误!");
                } else if(result == CheckResult::AUTHCODE_TIMEOUT) {
                    noticeWindow("授权码过期");
                }
            });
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

    // 发送登录校验信息
    connect(this,&login::e_checkLogin,m_net.get(),&Network::checkLogin);

    // 设置系统设置
    connect(this,&login::e_setAutoLogin,m_locationBD.get(),&LocationSQL::setAutoLogin);
    connect(this,&login::e_setRememberPw,m_locationBD.get(),&LocationSQL::setRememberPw);

    // 应用系统设置
    connect(m_locationBD.get(),&LocationSQL::e_SystemSetting,this,[this](QString eautoLogin, QString erememberPw){
        qDebug()<<"eautoLogin="<<eautoLogin<<"\nerememberPw"<<erememberPw;
        if(eautoLogin == "YES") {
            ui->checkBox_autoLogin->setChecked(true);
        }
        if(erememberPw == "YES") {
            ui->checkbox_remeberPw->setChecked(true);
            // 其他设置
            if(m_locationBD->getUserS().size()) {
                ui->lineEdit_username->setText(m_locationBD->getUserS().at(0).username);
                ui->lineEdit_passwd->setText(m_locationBD->getUserS().at(0).pw);
                ui->lineEdit_authcode->setText(m_locationBD->getUserS().at(0).authcode);
            }
        }
    });

}

// 登录按钮
void login::on_pushButton_login_clicked()
{
    m_username = ui->lineEdit_username->text();
    m_passwd = ui->lineEdit_passwd->text();
    m_authcode = ui->lineEdit_authcode->text();
    if(m_username.isEmpty()) {
        noticeWindow("用户名为空");
        return;
    }
    if(m_passwd.isEmpty()) {
        noticeWindow("密码为空");
        return;
    }
    if(m_authcode.isEmpty()) {
        noticeWindow("授权码为空");
        return;
    }
    if(ui->checkbox_remeberPw->isChecked()) {
        remeberPw = "YES";
    } else {
        remeberPw = "NO";
    }

    if(ui->checkBox_autoLogin->isChecked()) {
        autoLogin = "YES";
    } else {
        autoLogin = "NO";
    }
    qDebug() << "检查完成";
    emit e_checkLogin(m_username,m_passwd,m_authcode,"no");

}


// 用户注册模块
void login::on_pushButton_register_clicked()
{
    m_register->setGeometry(this->geometry());
    m_register->showNormal();  // 显示并提升到最顶层
    this->hide();
}

// 退出程序
void login::on_pushButton_exit_clicked()
{
    emit e_close();
    this->close();
}

// 设置图片资源
void login::setPicRes()
{
    QPixmap pixmap1(":/image/images/appicon.jpg"); // 资源路径
    QPixmap scaledPixmap1 = pixmap1.scaled(
        ui->label_icon->size(),       // 目标大小
        Qt::KeepAspectRatio,      // 保持纵横比
        Qt::SmoothTransformation  // 平滑缩放（高质量）
        );
    ui->label_icon->setPixmap(scaledPixmap1);
}

// 信息提示窗口
void login::noticeWindow(QString message)
{
    QLabel *toast = new QLabel(this);
    toast->setText(message);
    toast->setStyleSheet(
        "QLabel {"
        "    background-color: rgba(0, 0, 0, 180);"
        "    color: white;"
        "    padding: 8px 16px;"
        "    border-radius: 4px;"
        "    font-size: 14px;"
        "}"
        );
    toast->setAlignment(Qt::AlignCenter);
    toast->adjustSize();

    // 居中显示
    int x = (this->width() - toast->width()) / 2;
    int y = this->height() / 3;
    toast->move(x, y);

    toast->show();

    // 淡入淡出动画
    QPropertyAnimation *animation = new QPropertyAnimation(toast, "windowOpacity");
    animation->setDuration(500);
    animation->setStartValue(0);
    animation->setEndValue(1);
    animation->start();

    // 定时关闭
    QTimer::singleShot(2000, [toast, animation]() {
        QPropertyAnimation *fadeOut = new QPropertyAnimation(toast, "windowOpacity");
        fadeOut->setDuration(500);
        fadeOut->setStartValue(1);
        fadeOut->setEndValue(0);
        fadeOut->start();

        QObject::connect(fadeOut, &QPropertyAnimation::finished, [toast, animation]() {
            toast->deleteLater();
            animation->deleteLater();
        });
    });
}


// 设置按钮、输入框样式
void login::setBtStyle()
{

    QString buttonStyle = "QPushButton {"
                          "    border-radius: 8px;"
                          "    background-color: #8ab8ff;"
                          "    color: white;"
                          "    font-size: 16px;"
                          "font-weight: bold;"
                          "}"
                          "QPushButton:hover {"
                          "    background-color: #6ca0ff;"
                          "}";
    ui->pushButton_login->setStyleSheet(buttonStyle);
    ui->pushButton_exit->setStyleSheet(buttonStyle);
    ui->pushButton_register->setStyleSheet(buttonStyle);

    // 输入框

    QString lineEditStyle = "QLineEdit {"
                            "    border: 2px solid #dcdcdc;"
                            "    border-radius: 15px;"
                            "    padding: 12px 15px;"
                            "    font-size: 18px;"
                            "    background-color: white;"
                            "    lineedit-password-character: 9679;"  // 圆点字符
                            "}"
                            "QLineEdit:focus {"
                            "    border: 2px solid #8ab8ff;"
                            "    background-color: #f8fdff;"
                            "}";
    ui->lineEdit_username->setStyleSheet(lineEditStyle);
    ui->lineEdit_passwd->setStyleSheet(lineEditStyle);
    ui->lineEdit_authcode->setStyleSheet(lineEditStyle);

    // lableStyle
    QString lableStyle = "font-size: 16px;"
                         "font-weight: 500;"
                         "color: #666666;";
    ui->label_name->setStyleSheet(lableStyle);
    ui->label_2_pw->setStyleSheet(lableStyle);
    ui->label_3_auth->setStyleSheet(lableStyle);

    ui->checkBox_autoLogin->setStyleSheet(lableStyle);
    ui->checkbox_remeberPw->setStyleSheet(lableStyle);
}

// 主页面拖动
void login::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragPosition = event->globalPosition();  // 使用globalPosition()
        event->accept();
    }
    QWidget::mousePressEvent(event);
}

void login::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging && (event->buttons() & Qt::LeftButton)) {
        QPointF delta = event->globalPosition() - m_dragPosition;
        move(pos() + delta.toPoint());  // 转换为QPoint
        m_dragPosition = event->globalPosition();
        event->accept();
    }
    QWidget::mouseMoveEvent(event);
}

void login::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = false;
        event->accept();
    }
    QWidget::mouseReleaseEvent(event);
}

// 超链接
void login::setHyperLink()
{
    ui->lable_sf_doc->setText("<a href='#'>@软件说明</a>");
    ui->lable_sf_doc->setOpenExternalLinks(false);

    connect(ui->lable_sf_doc, &QLabel::linkActivated, this, [this]() {
        onSoftwareDocClicked(); // @软件说明
    });

    ui->label_contactus->setText("<a href='#'>@联系我们</a>");
    ui->label_contactus->setOpenExternalLinks(false);

    connect(ui->label_contactus, &QLabel::linkActivated, this, [this]() {
        contactUsClicked(); // @联系我们
    });
}

// 软件说明超链接
void login::onSoftwareDocClicked()
{
    m_doc->show();
    m_doc->showSfDoc();

}

// 联系我们超链接
void login::contactUsClicked()
{
    m_doc->show();
    m_doc->showContact();
}


