#include "register.h"
#include "ui_register.h"

Register::Register(std::shared_ptr<Network> network,QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Register),
    m_net(network)
{
    ui->setupUi(this);

    this->setWindowFlags(Qt::FramelessWindowHint);  // 隐藏顶部
    this->setAttribute(Qt::WA_TranslucentBackground); // 设置透明背景

    ui->widget->setStyleSheet(
        "background-color: white;"
        "border-radius: 16px;"
        );

    createConnect();
    setPicRes();
    setBtStyle();
}

Register::~Register()
{
    delete ui;
}

// 注册信号槽
void Register::createConnect()
{
    connect(m_net.get(),&Network::e_RegisterResult,this,
        [this](RegisterResult result){
                if(result == RegisterResult::OK) {
                    emit registerSuccess();
                } else if(result == RegisterResult::REGISTER_ERROR) {
                    noticeWindow("注册失败!");
                } else if(result == RegisterResult::USERNAME_EXISTED) {
                    noticeWindow("该用户名已存在!");
                }
        });

    connect(this,&Register::e_checkRegister,m_net.get(),&Network::checkRegister);
}

// 提交注册
void Register::on_pushButton_submit_clicked()
{
    m_username = ui->lineEdit_username->text();
    m_passwd = ui->lineEdit_passwd->text();
    m_phonenumber = ui->lineEdit_phonenumber->text();
    m_companyname = ui->lineEdit_company->text();
    m_email = ui->lineEdit_email->text();
    if(m_username.isEmpty()) {
        noticeWindow("用户名不可为空！");
        return;
    } else if(m_passwd.isEmpty()) {
        noticeWindow("密码不可为空！");
        return;
    }
    emit e_checkRegister(m_username,m_passwd,m_phonenumber,m_companyname,m_email);
}


void Register::on_pushButton_exit_clicked()
{
    emit closeCWin();
}

void Register::setPicRes()
{
    QPixmap pixmap1(":/image/images/appicon.jpg"); // 资源路径
    QPixmap scaledPixmap1 = pixmap1.scaled(
        ui->label_icon->size(),       // 目标大小
        Qt::KeepAspectRatio,      // 保持纵横比
        Qt::SmoothTransformation  // 平滑缩放（高质量）
        );
    ui->label_icon->setPixmap(scaledPixmap1);
}


void Register::setBtStyle()
{
    ui->pushButton_submit->setStyleSheet(
        "QPushButton {"
        "    border-radius: 8px;"
        "    background-color: #8ab8ff;"
        "    color: white;"
        "    font-size: 16px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #6ca0ff;"
        "}"
        );
    ui->pushButton_exit->setStyleSheet(
        "QPushButton {"
        "    border-radius: 8px;"
        "    background-color: #8ab8ff;"
        "    color: white;"
        "    font-size: 16px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "    background-color: #6ca0ff;"
        "}"
        );

    // 输入框
    ui->lineEdit_username->setStyleSheet(
        "QLineEdit {"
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
        "}"
        );
    ui->lineEdit_passwd->setStyleSheet(
        "QLineEdit {"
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
        "}"
        );
    ui->lineEdit_phonenumber->setStyleSheet(
        "QLineEdit {"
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
        "}"
        );
    ui->lineEdit_company->setStyleSheet(
        "QLineEdit {"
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
        "}"
        );
    ui->lineEdit_email->setStyleSheet(
        "QLineEdit {"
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
        "}"
        );

    // lableStyle
    ui->label_2->setStyleSheet(
        "font-size: 16px;"
        "font-weight: 500;"
        "color: #666666;"
        );
    ui->label_3->setStyleSheet(
        "font-size: 16px;"
        "font-weight: 500;"
        "color: #666666;"
        );
    ui->label_4->setStyleSheet(
        "font-size: 16px;"
        "font-weight: 500;"
        "color: #666666;"
        );
    ui->label_5->setStyleSheet(
        "font-size: 16px;"
        "font-weight: 500;"
        "color: #666666;"
        );
    ui->label_6->setStyleSheet(
        "font-size: 16px;"
        "font-weight: 500;"
        "color: #666666;"
        );
}


// 主页面拖动
void Register::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragPosition = event->globalPosition();  // 使用globalPosition()
        event->accept();
    }
    QWidget::mousePressEvent(event);
}

void Register::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging && (event->buttons() & Qt::LeftButton)) {
        QPointF delta = event->globalPosition() - m_dragPosition;
        move(pos() + delta.toPoint());  // 转换为QPoint
        m_dragPosition = event->globalPosition();
        event->accept();
    }
    QWidget::mouseMoveEvent(event);
}

void Register::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = false;
        event->accept();
    }
    QWidget::mouseReleaseEvent(event);
}


// 信息提示窗口
void Register::noticeWindow(QString message)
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

