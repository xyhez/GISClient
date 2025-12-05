#include "mainwindow.h"
#include "./ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_network(Network::createInstance())
    , m_locationBD(LocationSQL::createInstance(m_network))
    , m_netThread(new QThread)
    , m_dbthread(new QThread)
    , bridge(new Bridge(m_network))
    , m_login(new login(m_network,m_locationBD))
    , m_doc(new doc)
    , m_RecycleBin(new RecycleBin)

{
    ui->setupUi(this);
    this->setWindowTitle("井场勘查信息化平台-V1.0");
    // ui->tabWidget->tabBar()->hide();   // 或者 ->setVisible(false);
    ui->widget->hide();

    // {
    //     this->setWindowFlags(Qt::FramelessWindowHint);  // 隐藏顶部
    //     this->setAttribute(Qt::WA_TranslucentBackground); // 设置透明背景

    //     ui->centralwidget->setStyleSheet(
    //         "background-color: white;"
    //         "border-radius: 8px;"
    //         );
        ui->centralwidget->setGeometry(0, 0, this->width(), this->height());
    // }
    // ui->func_widget->hide();

    // 创建信号槽
    createconnect();
    // 网络线程
    m_network->moveToThread(m_netThread);
    m_netThread->start();
    // 数据库线程
    m_locationBD->moveToThread(m_dbthread);
    m_dbthread->start();

    setWidgetStyle();
    m_login->showNormal();
    // 初始化地图
    webView = new QWebEngineView(ui->gis_widget);
    chan = new QWebChannel(this);
    initMap();

    // 从本地数据库读取数据
    // m_locationBD->readAll();
}

MainWindow::~MainWindow()
{
    delete ui;

    if(m_login!=nullptr)
    {
        delete m_login;
    }
    // if(bridge!=nullptr) // 这里调用delete会出现报错：
    // {                   // QSocketNotifier: Socket notifiers cannot be enabled or disabled from another thread
    //     delete bridge;
    // }
    if(m_doc!=nullptr)
    {
        delete m_doc;
    }
}

void MainWindow::setWidgetStyle()
{

    // app_icon 软件图标
    QPixmap pixmap1(":/image/images/appicon.jpg"); // 资源路径
    QPixmap scaledPixmap1 = pixmap1.scaled(
        ui->label_icon->size(),       // 目标大小
        Qt::KeepAspectRatio,      // 保持纵横比
        Qt::SmoothTransformation  // 平滑缩放（高质量）
        );
    ui->label_icon->setPixmap(scaledPixmap1);

    // net_status网络状态
    QPixmap pixmap2(":/image/images/net_disconnect.png"); // 资源路径
    QPixmap scaledPixmap2 = pixmap2.scaled(
        ui->net_status->size(),       // 目标大小
        Qt::KeepAspectRatio,      // 保持纵横比
        Qt::SmoothTransformation  // 平滑缩放（高质量）
        );
    ui->net_status->setPixmap(scaledPixmap2);

    // tableWidget样式
    QString tableWidgetStyle = R"(
        QTableWidget {
        gridline-color: #e0e0e0;
        selection-background-color: #bde0fe;
        selection-color: #000000;
        alternate-background-color: #f8f9fa;
        background-color: #ffffff;
        border: 1px solid #e0e0e0;
        border-radius: 8px;
        outline: none; /* 去掉焦点边框 */
    }

    QHeaderView::section {
        background-color: #4f6c8b;
        color: white;
        padding: 12px 8px;
        border: none;
        border-right: 1px solid #6b8cb0;
        border-bottom: 2px solid #3a546f;
        font-weight: bold;
        font-size: 14px;
    }

    QHeaderView::section:first {
        border-top-left-radius: 7px;
    }

    QHeaderView::section:last {
        border-top-right-radius: 7px;
        border-right: none;
    }

    QTableWidget::item {
        padding: 12px 8px;
        border-bottom: 1px solid #f0f0f0;
        border-right: 1px solid #f0f0f0;
    }

    QTableWidget::item:last {
        border-right: none;
    }

    /* 鼠标悬停效果 */
    QTableWidget::item:hover {
        background-color: #f5f9ff;
    }

    /* 交替行颜色 */
    QTableWidget::item:nth-child(even) {
        background-color: #fafbfc;
    }

    QTableWidget::item:nth-child(odd) {
        background-color: #ffffff;
    }

    /* 角部处理 */
    QTableCornerButton::section {
        background-color: #4f6c8b;
        border-top-left-radius: 7px;
        border: none;
    }

    /* 滚动条样式 */
    QScrollBar:vertical {
        border: none;
        background-color: #f5f5f5;
        width: 12px;
        margin: 0px;
        border-radius: 6px;
    }

    QScrollBar::handle:vertical {
        background-color: #c0c0c0;
        border-radius: 6px;
        min-height: 20px;
    }

    QScrollBar::handle:vertical:hover {
        background-color: #a0a0a0;
    }

    QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
        border: none;
        background: none;
    })";
    ui->tableWidget_point->setStyleSheet(tableWidgetStyle);

    // 启用交替行颜色
    ui->tableWidget_point->setFont(QFont("Microsoft YaHei", 10, QFont::Normal)); // 增大字体
    ui->tableWidget_point->setAlternatingRowColors(true);
    ui->tableWidget_point->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget_point->horizontalHeader()->setDefaultSectionSize(140);

    // 设置表头高度和样式
    ui->tableWidget_point->horizontalHeader()->setFixedHeight(40); // 增加表头高度
    ui->tableWidget_point->verticalHeader()->setDefaultSectionSize(36); // 设置行高

    // 隐藏生成的第一列
    ui->tableWidget_point->verticalHeader()->setVisible(false);

    // 统一设置整张表
    ui->tableWidget_point->setSelectionMode(QAbstractItemView::NoSelection);
    ui->tableWidget_point->setFocusPolicy(Qt::NoFocus);

    // 滚动条设置（由于设置了样式，可以保持隐藏或显示）
    ui->tableWidget_point->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->tableWidget_point->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // 改为按需显示

    // 设置只读模式
    ui->tableWidget_point->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 设置表格内容对齐方式
    ui->tableWidget_point->setShowGrid(false); // 隐藏默认网格线，使用自定义边框

/**********************************************************************************/

    ui->tableWidget_rect->setStyleSheet(tableWidgetStyle);

    // 启用交替行颜色
    ui->tableWidget_rect->setFont(QFont("Microsoft YaHei", 10, QFont::Normal)); // 增大字体
    ui->tableWidget_rect->setAlternatingRowColors(true);
    ui->tableWidget_rect->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget_rect->horizontalHeader()->setDefaultSectionSize(140);

    // 设置表头高度和样式
    ui->tableWidget_rect->horizontalHeader()->setFixedHeight(40); // 增加表头高度
    ui->tableWidget_rect->verticalHeader()->setDefaultSectionSize(36); // 设置行高

    // 隐藏生成的第一列
    ui->tableWidget_rect->verticalHeader()->setVisible(false);

    // 统一设置整张表
    // ui->tableWidget_rect->setFocusPolicy(Qt::NoFocus);

    // 滚动条设置（由于设置了样式，可以保持隐藏或显示）
    ui->tableWidget_rect->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->tableWidget_rect->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // 改为按需显示

    // 设置只读模式
    ui->tableWidget_rect->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 设置表格内容对齐方式
    ui->tableWidget_rect->setShowGrid(false); // 隐藏默认网格线，使用自定义边框

    // 输入框
    QString lineStyle = "QLineEdit {"
                        "    border: 2px solid #dcdcdc;"
                        "    border-radius: 8px;"
                        "    padding: 4px 6px;"  // 主要调整这个
                        "    font-size: 14px;"
                        "    background-color: white;"
                        "    lineedit-password-character: 9679;"
                        "}"
                        "QLineEdit:focus {"
                        "    border: 2px solid #8ab8ff;"
                        "    background-color: #f8fdff;"
                        "}";
    ui->lng_lineEdit->setStyleSheet(lineStyle);
    ui->lat_lineEdit->setStyleSheet(lineStyle);
    ui->city_name_lineEdit->setStyleSheet(lineStyle);
    ui->position_lineEdit->setStyleSheet(lineStyle);
    ui->lineEdit_swlng->setStyleSheet(lineStyle);
    ui->lineEdit_swlat->setStyleSheet(lineStyle);
    ui->lineEdit_nelng->setStyleSheet(lineStyle);
    ui->lineEdit_nelat->setStyleSheet(lineStyle);
    ui->lineEdit_remark->setStyleSheet(lineStyle);
    ui->lineEdit_rectremark->setStyleSheet(lineStyle);
    ui->lineEdit_clickgetlng->setStyleSheet(lineStyle);
    ui->lineEdit_clickgetlat->setStyleSheet(lineStyle);
    ui->lineEdit_coord_transform_lng_1->setStyleSheet(lineStyle);
    ui->lineEdit_coord_transform_lng_2->setStyleSheet(lineStyle);
    ui->lineEdit_coord_transform_lng_3->setStyleSheet(lineStyle);
    ui->lineEdit_coord_transform_lat_1->setStyleSheet(lineStyle);
    ui->lineEdit_coord_transform_lat_2->setStyleSheet(lineStyle);
    ui->lineEdit_coord_transform_lat_3->setStyleSheet(lineStyle);
    ui->lineEdit_target_file->setReadOnly(true);
    ui->lineEdit_target_file->setStyleSheet(lineStyle);
    ui->lineEdit_username->setStyleSheet(lineStyle);
    ui->lineEdit_pw->setStyleSheet(lineStyle);
    ui->lineEdit_phonenum->setStyleSheet(lineStyle);
    ui->lineEdit_company->setStyleSheet(lineStyle);
    ui->lineEdit_email->setStyleSheet(lineStyle);

    // QGroupBox
    QString groupBoxStyle = "QGroupBox {"
        "    border: 2px solid #8ab8ff;"      // 蓝色边框
        "    border-radius: 6px;"
        "    margin-top: 1ex;"
        "    padding: 10px 15px;"
        "    background-color: #f8fdff;"      // 浅蓝背景
        "}"
        "QGroupBox::title {"
        "    subcontrol-origin: margin;"
        "    subcontrol-position: top left;"
        "    left: 10px;"
        "    padding: 0 8px;"
        "    background-color: #8ab8ff;"      // 标题背景
        "    color: white;"                   // 标题文字颜色
        "    border-radius: 3px;"
        "    font-weight: bold;"
        "}";
    ui->groupBox->setStyleSheet(groupBoxStyle);
    ui->groupBox_2->setStyleSheet(groupBoxStyle);
    ui->groupBox_3->setStyleSheet(groupBoxStyle);
    ui->groupBox_4->setStyleSheet(groupBoxStyle);
    ui->groupBox_5->setStyleSheet(groupBoxStyle);
    ui->groupBox_6->setStyleSheet(groupBoxStyle);
    ui->groupBox_7->setStyleSheet(groupBoxStyle);
    ui->groupBox_coord_transform_1->setStyleSheet(groupBoxStyle);
    ui->groupBox_coord_transform_2->setStyleSheet(groupBoxStyle);
    ui->groupBox_preview_file_content->setStyleSheet(groupBoxStyle);

    // label样式
    QString labelStyle = "font-size: 14px;"
                         "font-weight: 500;"
                         "color: #666666;"
                         "background-color: #f8fdff;";
    ui->label->setStyleSheet(labelStyle);
    ui->label_2->setStyleSheet(labelStyle);
    ui->label_3->setStyleSheet(labelStyle);
    ui->label_4->setStyleSheet(labelStyle);
    ui->label_5->setStyleSheet(labelStyle);
    ui->label_6->setStyleSheet(labelStyle);
    ui->label_7->setStyleSheet(labelStyle);
    ui->label_8->setStyleSheet(labelStyle);
    ui->label_coord_transform_1->setStyleSheet(labelStyle);
    ui->label_coord_transform_2->setStyleSheet(labelStyle);
    ui->label_coord_transform_3->setStyleSheet(labelStyle);
    ui->label_9->setStyleSheet(labelStyle);
    ui->label_10->setStyleSheet(labelStyle);
    ui->label_11->setStyleSheet(labelStyle);
    ui->label_12->setStyleSheet(labelStyle);
    ui->label_13->setStyleSheet(labelStyle);

    QString labelWhiteStyle = "font-size: 18px;"
                         "font-weight: 500;"
                         "color: #666666;"
                         "background-color: white;";

    ui->label_target_file->setStyleSheet(labelWhiteStyle);

    // pushbutton样式
    QString pushbuttonStyle = "QPushButton {"
                              "    border-radius: 8px;"
                              "    background-color: #8ab8ff;"
                              "    color: white;"
                              "    font-size: 16px;"
                              "font-weight: bold;"
                              "}"
                              "QPushButton:hover {"
                              "    background-color: #6ca0ff;"
                              "}";
    ui->btmyposion->setStyleSheet(pushbuttonStyle);
    ui->btdrawRect->setStyleSheet(pushbuttonStyle);
    ui->position_pushButton->setStyleSheet(pushbuttonStyle);
    ui->citi_name_pushButton->setStyleSheet(pushbuttonStyle);
    ui->pushButton_2->setStyleSheet(pushbuttonStyle);
    ui->lng_lat_pushButton->setStyleSheet(pushbuttonStyle);
    ui->pushButton_minimize->setStyleSheet(pushbuttonStyle);
    ui->pushButton_fullsize->setStyleSheet(pushbuttonStyle);
    ui->pushButton_exit->setStyleSheet(pushbuttonStyle);
    ui->pushButton_calculate->setStyleSheet(pushbuttonStyle);
    ui->pushButton_import_file->setStyleSheet(pushbuttonStyle);
    ui->pushButton_select_target_file->setStyleSheet(pushbuttonStyle);
    ui->pushButton_preview->setStyleSheet(pushbuttonStyle);
    ui->pushButton_data_export->setStyleSheet(pushbuttonStyle);
    ui->pushButton_cancel->setStyleSheet(pushbuttonStyle);
    ui->pushButton_save->setStyleSheet(pushbuttonStyle);

    //QCheckBox样式
    QString checkBoxStyle = "QCheckBox {"
                            "    spacing: 6px;"
                            "    color: #333333;"
                            "    font-size: 14px;"
                            "    background-color: #f8fdff;"  // 设置整体背景色
                            "}"
                            "QCheckBox::indicator {"
                            "    width: 22px;"
                            "    height: 22px;"
                            "    border: 2px solid #dcdcdc;"
                            "    border-radius: 11px;"
                            "    background-color: transparent;"  // 改为透明，不使用白色
                            "}"
                            "QCheckBox::indicator:checked {"
                            "    background-color: #8ab8ff;"
                            "    border: 2px solid #8ab8ff;"
                            "}";
    ui->grag_checkBox->setStyleSheet(checkBoxStyle);
    ui->Inertia_checkBox->setStyleSheet(checkBoxStyle);
    ui->Keyboard_checkBox->setStyleSheet(checkBoxStyle);
    ui->glayer_checkBox->setStyleSheet(checkBoxStyle);
    ui->maptype_checkBox->setStyleSheet(checkBoxStyle);
    ui->scale_checkBox->setStyleSheet(checkBoxStyle);
    ui->ContinuousZoom_checkBox->setStyleSheet(checkBoxStyle);
    ui->DoubleClick_checkBox->setStyleSheet(checkBoxStyle);
    ui->scale_checkBox->setStyleSheet(checkBoxStyle);
    ui->MenuItem_checkBox->setStyleSheet(checkBoxStyle);
    ui->OverviewMap_checkBox->setStyleSheet(checkBoxStyle);
    ui->ScrollWheelZoom_checkBox->setStyleSheet(checkBoxStyle);
    ui->checkBox_DistanceTool->setStyleSheet(checkBoxStyle);
    ui->checkBox_clickgetcoord->setStyleSheet(
        "QCheckBox {"
        "    spacing: 6px;"
        "    color: #333333;"
        "    font-size: 14px;"
        "    background-color: #f8fdff;"  // 设置整体背景色
        "}"
        "QCheckBox::indicator {"
        "    width: 22px;"
        "    height: 22px;"
        "    border: 2px solid #dcdcdc;"
        "    border-radius: 11px;"
        "    background-color: transparent;"  // 改为透明，不使用白色
        "}"
        "QCheckBox::indicator:checked {"
        "    background-color: #ff0000;"
        "    border: 2px solid #ff0000;"
        "}"
        );

    // TabWidget样式
    ui->tabWidget->setStyleSheet(
        "QTabWidget::pane {"
        "    border: 1px solid #e0e0e0;"
        "    border-radius: 8px;"
        "    background-color: white;"
        "    margin-top: -1px;"
        "}"
        "QTabWidget::tab-bar {"
        "    alignment: left;"
        "}"
        "QTabBar {"
        "    qproperty-expanding: true;"
        "    qproperty-usesScrollButtons: false;"
        "}"
        "QTabBar::tab {"
        "    background-color: #f8f9fa;"
        "    border: 1px solid #e0e0e0;"
        "    border-radius: 6px 6px 0 0;"
        "    padding: 12px 18px;"  // 稍微增加padding以适应更大的字体
        "    margin-right: 2px;"
        "    margin-bottom: -1px;"
        "    min-width: 60px;"     // 稍微增加最小宽度
        "    max-width: 220px;"    // 稍微增加最大宽度
        "    font-size: 16px;"     // 字体大小调整为16px
        "    font-weight: normal;" // 字体粗细
        "}"
        "QTabBar::tab:selected {"
        "    background-color: white;"
        "    border-bottom: 1px solid white;"
        "    font-weight: bold;"   // 选中时字体加粗
        "}"
        "QTabBar::tab:hover {"
        "    background-color: #e9ecef;"
        "}"
        );
    // QComboBox美化
    QString comboBoxStyle = "QComboBox {"
                            "    border: 2px solid #dcdcdc;"
                            "    border-radius: 4px;"
                            "    padding: 6px 10px;"
                            "    background-color: white;"
                            "    color: #333333;"
                            "    font-size: 14px;"
                            "}"
                            "QComboBox:hover { border: 2px solid #8ab8ff; }"
                            "QComboBox:focus { border: 2px solid #8ab8ff; background-color: #f8fdff; }"

                            "QComboBox QAbstractItemView {"
                            "    border: 1px solid #dcdcdc;"
                            "    border-radius: 6px;"
                            "    background-color: white;"
                            "    selection-background-color: #8ab8ff;"
                            "    selection-color: white;"
                            "    outline: 0;"
                            "    margin: 2px 0px;"
                            "}"
                            "QComboBox QAbstractItemView::item {"
                            "    height: 32px;"
                            "    padding: 6px 12px;"
                            "    border-bottom: 1px solid #f8f8f8;"
                            "    color: #333333;"
                            "    font-size: 14px;"
                            "}"
                            "QComboBox QAbstractItemView::item:hover {"
                            "    background-color: #f0f8ff;"
                            "    border-radius: 3px;"
                            "}"
                            "QComboBox QAbstractItemView::item:selected {"
                            "    background-color: #8ab8ff;"
                            "    color: white;"
                            "    border-radius: 3px;"
                            "    margin: 1px 2px;"
                            "}"
                            "QComboBox QAbstractItemView::item:last {"
                            "    border-bottom: none;"
                            "}";
    ui->comboBox_coord_transform_1->setStyleSheet(comboBoxStyle);
    ui->comboBox_coord_transform_2->setStyleSheet(comboBoxStyle);
    ui->comboBox_coord_transform_3->setStyleSheet(comboBoxStyle);
}

void MainWindow::createconnect()
{
    /* action */
    // 矿产信息
    connect(ui->actiontab_widget, &QAction::triggered,
            this, [this](){
                if(num==true) {
                    ui->func_widget->show();
                    ui->tabWidget->setCurrentIndex(1);
                    num = false;
                }else if(num==false) {
                    ui->func_widget->hide();
                    num=true;
                }
            });
    //回收站
    connect(ui->action,&QAction::triggered,this,[this](){
        m_RecycleBin->show();

    });

    // 启动网络通讯线程
    connect(m_netThread,&QThread::started, m_network.get(), &Network::start);

    // 启动数据库线程
    connect(m_dbthread,&QThread::started, m_locationBD.get(), &LocationSQL::initLocationDB);

    // 回收站初始化
    connect(m_locationBD.get(),&LocationSQL::e_ToRecycleBin,m_RecycleBin,&RecycleBin::initRecycleBin);

    // 将数据交给本地数据库处理
    connect(m_locationBD.get(),&LocationSQL::e_addPointToTable,m_RecycleBin,&RecycleBin::addPointToTable);

    connect(m_locationBD.get(),&LocationSQL::e_addRectToTable,m_RecycleBin,&RecycleBin::addRectToTable);

    // 删除数据之后将数据添加到回收站（本地数据库）
    connect(this,&MainWindow::e_removePointFinish,m_locationBD.get(),&LocationSQL::createPoint);
    connect(this,&MainWindow::e_removeRectFinish,m_locationBD.get(),&LocationSQL::createRect);

    // 将数据交给网络线程发送
    connect(this,&MainWindow::e_sendJsonMessage,m_network.get(),&Network::sendJsonMessage);

    connect(this,&MainWindow::e_uploadPointData,m_network.get(),&Network::uploadPointData);

    connect(this,&MainWindow::e_uploadRectData,m_network.get(),&Network::uploadRectData);

    connect(this,&MainWindow::e_removePointData,m_network.get(),&Network::removePointData);

    connect(this,&MainWindow::e_removeRectData,m_network.get(),&Network::removeRectData);

    connect(this,&MainWindow::e_updataUserData,m_network.get(),&Network::updataUserData);

    // 回收站---恢复数据
    connect(m_RecycleBin,&RecycleBin::e_uploadPointData,m_network.get(),&Network::uploadPointData);
    connect(m_RecycleBin,&RecycleBin::e_uploadRectData,m_network.get(),&Network::uploadRectData);

    // 回收站彻底删除数据
    connect(m_RecycleBin,&RecycleBin::e_deletePointData,m_locationBD.get(),&LocationSQL::deletePoint);

    // 删除数据成功之后在表中删除数据
    connect(m_locationBD.get(),&LocationSQL::e_deletePointFinish,m_RecycleBin,&RecycleBin::deletePointData);
    connect(m_RecycleBin,&RecycleBin::e_deleteRectData,m_locationBD.get(),&LocationSQL::deleteRect);

    //删除数据成功之后在表中删除数据
    connect(m_locationBD.get(),&LocationSQL::e_deleteRectFinish,m_RecycleBin,&RecycleBin::deleteRectData);

    // 清空回收站---Point
    connect(m_RecycleBin,&RecycleBin::e_clearPoint,m_locationBD.get(),&LocationSQL::clearAllPointData);
    connect(m_locationBD.get(),&LocationSQL::e_clearPointFinish,m_RecycleBin,&RecycleBin::clearPointData);
    // 清空回收站---Rect
    connect(m_RecycleBin,&RecycleBin::e_clearRect,m_locationBD.get(),&LocationSQL::clearAllRectData);
    connect(m_locationBD.get(),&LocationSQL::e_clearRectFinish,m_RecycleBin,&RecycleBin::clearRectData);

    // 登录
    connect(m_login,&login::e_sendLoginSuccess,this,[this](){
        this->show();
        m_login->hide();
    });

    // 强制退出
    connect(m_network.get(),&Network::e_forceClose,this,[this](){
        QMessageBox::warning(this, "warning",  "该用户已在别处登录，此程序即将退出!");
        this->close();
    });

    // 登录页退出
    connect(m_login,&login::e_close,this,[this](){this->close();});

    // 网络断开
    connect(m_network.get(),&Network::net_disconnect,this,[this](){
        QPixmap pixmap2(":/image/images/net_disconnect.png"); // 资源路径
        QPixmap scaledPixmap2 = pixmap2.scaled(
            ui->net_status->size(),       // 目标大小
            Qt::KeepAspectRatio,      // 保持纵横比
            Qt::SmoothTransformation  // 平滑缩放（高质量）
            );
        ui->net_status->setPixmap(scaledPixmap2);
    });

    // 网络连接
    connect(m_network.get(),&Network::net_connect,this,[this](){
        QPixmap pixmap2(":/image/images/net_connect.png"); // 资源路径
        QPixmap scaledPixmap2 = pixmap2.scaled(
            ui->net_status->size(),       // 目标大小
            Qt::KeepAspectRatio,      // 保持纵横比
            Qt::SmoothTransformation
            );
        ui->net_status->setPixmap(scaledPixmap2);
    });

    // 处理单点回传数据---客户端显示
    connect(m_network.get(),&Network::e_uploadPointSucc,this,&MainWindow::displayPoint);
    connect(m_network.get(),&Network::e_HistoryPoint,this,&MainWindow::displayPoint);

    // 处理删除单点回传数据
    connect(m_network.get(),&Network::e_removePointSucc,this,&MainWindow::removePoint);

    // 处理矩形回传数据
    connect(m_network.get(),&Network::e_uploadRectSucc,this,&MainWindow::displayRect);
    connect(m_network.get(),&Network::e_HistoryRect,this,&MainWindow::displayRect);

    // 处理删除矩形回传数据
    connect(bridge,&Bridge::e_removeRect,this,&MainWindow::removeRect);
    connect(m_network.get(),&Network::e_removeRectSucc,this,&MainWindow::removeRect);

    // 定位
    connect(this,&MainWindow::gotCoordinate,bridge,[this](double lng,double lat){
        //发送给服务器
        st_point point;
        point.lng = lng;
        point.lat = lat;
        point.remark = "定位标点";
        point.username = m_network->Username();
        emit e_uploadPointData(point);
    });


    // 移动中心
    connect(this,&MainWindow::moveCentor,bridge,[this](double lng,double lat){
        bridge->movetocentor(lng,lat);
    });

    // 矩形
    connect(this,&MainWindow::gotRectCoordinate,m_network.get(),&Network::uploadRectData);

    // 城市名
    connect(this,&MainWindow::citynameCoordinate,bridge,&Bridge::cityname);

    // 获取点击的坐标值
    connect(bridge,&Bridge::getclickcoordinates,this,[this](QJsonValue clicklng, QJsonValue clicklat){
        ui->lineEdit_clickgetlng->setText(clicklng.toString());
        ui->lineEdit_clickgetlat->setText(clicklat.toString());
    });

    // 点击获取坐标值
    connect(ui->checkBox_clickgetcoord,&QCheckBox::clicked,this,[this](){
        if(ui->checkBox_clickgetcoord->isChecked())
        {
            bridge->onclickgetcoord();
        }
        if(!ui->checkBox_clickgetcoord->isChecked())
        {
            bridge->offclickgetcoord();
        }
    });

    // 拖拽
    connect(ui->grag_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->grag_checkBox->isChecked())
            {
            bridge->enableDrag();
        }
        if(!ui->grag_checkBox->isChecked())
            {
            bridge->disableDrag();
        }
    });

    // 双击放大
    connect(ui->DoubleClick_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->DoubleClick_checkBox->isChecked())
        {
            bridge->enableDoubleClickZoom();
        }
        if(!ui->DoubleClick_checkBox->isChecked())
        {
            bridge->disableDoubleClickZoom();
        }
    });

    // 缩放
    connect(ui->ScrollWheelZoom_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->ScrollWheelZoom_checkBox->isChecked())
        {
            bridge->enableScrollWheelZoom();
        }
        if(!ui->ScrollWheelZoom_checkBox->isChecked())
        {
            bridge->disableScrollWheelZoom();
        }
    });

    // 惯性拖拽
    connect(ui->Inertia_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->Inertia_checkBox->isChecked())
        {
            bridge->enableInertia();
        }
        if(!ui->Inertia_checkBox->isChecked())
        {
            bridge->disableInertia();
        }
    });

    // 键盘操作
    connect(ui->Keyboard_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->Keyboard_checkBox->isChecked())
        {
            bridge->enableKeyboard();
        }
        if(!ui->Keyboard_checkBox->isChecked())
        {
            bridge->disableKeyboard();
        }
    });

    // 比例尺
    connect(ui->scale_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->scale_checkBox->isChecked())
        {
            bridge->enablescale();
        }
        if(!ui->scale_checkBox->isChecked())
        {
            bridge->disablescale();
        }
    });

    // 地图类型
    connect(ui->maptype_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->maptype_checkBox->isChecked())
        {
            bridge->enableMapType();
        }
        if(!ui->maptype_checkBox->isChecked())
        {
            bridge->disableMapType();
        }
    });

    // 网格
    connect(ui->OverviewMap_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->OverviewMap_checkBox->isChecked())
        {
            bridge->enableOverviewMap();
        }
        if(!ui->OverviewMap_checkBox->isChecked())
        {
            bridge->disableOverviewMap();
        }
    });

    // 鹰眼
    connect(ui->grag_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->grag_checkBox->isChecked())
        {
            bridge->enableglayer();
        }
        if(!ui->grag_checkBox->isChecked())
        {
            bridge->disableglayer();
        }
    });

    // 右键菜单
    connect(ui->MenuItem_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->MenuItem_checkBox->isChecked())
        {
            bridge->enablecontextmenu();
        }
        if(!ui->MenuItem_checkBox->isChecked())
        {
            bridge->disablecontextmenu();
        }
    });

    // 连续缩放
    connect(ui->ContinuousZoom_checkBox,&QCheckBox::clicked,this,[this](){
        if(ui->ContinuousZoom_checkBox->isChecked())
        {
            bridge->enableContinuousZoom();
        }
        if(!ui->ContinuousZoom_checkBox->isChecked())
        {
            bridge->disableContinuousZoom();
        }
    });

    // 测距
    connect(ui->checkBox_DistanceTool,&QCheckBox::clicked,this,[this](){
        if(ui->checkBox_DistanceTool->isChecked())
        {
            bridge->enableDistanceTool();
        }
        if(!ui->checkBox_DistanceTool->isChecked())
        {
            bridge->disableDistanceTool();
        }
    });
}

void MainWindow::initMap()
{
    auto *layout = new QVBoxLayout(ui->gis_widget);
    layout->setContentsMargins(0, 0, 0, 0);

    webView = new QWebEngineView(ui->gis_widget);

    layout->addWidget(webView);
    webView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // 创建并配置 WebChannel
    chan   = new QWebChannel(this);

    chan->registerObject("bridge", bridge);
    webView->page()->setWebChannel(chan);

    webView->settings()->setAttribute(QWebEngineSettings::LocalContentCanAccessRemoteUrls, true);

    // 加载 html

    // 如果返回 false / 0，说明 qrc 没挂进来或大小写错
    // qDebug() << "qrc url valid ="
    //          << QUrl("qrc:/BDMAP/baidumapclient.html").isValid()
    //          << "scheme =" << QUrl("qrc:/BDMAP/baidumapclient.html").scheme();

    webView->load(QUrl("qrc:/BDMAP/baidumapclient.html"));
    // qDebug() << "loading URL =" << QUrl("qrc:/BDMAP/baidumapclient.html").toString();

    connect(webView, &QWebEngineView::loadFinished, this, [this](bool ok){
        qDebug() << (ok ? "地图加载成功" : "地图加载失败");
    });
}

// 定位按钮
void MainWindow::on_btmyposion_clicked()
{
    getCurrentPos();
    qDebug()<<"定位";
}

// 获取当前的定位
void MainWindow::getCurrentPos()
{
    auto *src = QGeoPositionInfoSource::createDefaultSource(this);
    if (!src) {
        qDebug() << "定位功能不可用";
        return;
    }

    src->setPreferredPositioningMethods(QGeoPositionInfoSource::NonSatellitePositioningMethods);


    connect(src, &QGeoPositionInfoSource::positionUpdated,
            this, &MainWindow::onPositionUpdated);

    src->requestUpdate(5000);   // 5 s 超时
}

// 位置更新槽函数
void MainWindow::onPositionUpdated(const QGeoPositionInfo &info)
{
    auto *src = qobject_cast<QGeoPositionInfoSource*>(sender());
    if (src) {
        src->stopUpdates();
        src->deleteLater();
    }

    if (info.isValid()) {
        double wgsLon = info.coordinate().longitude();
        double wgsLat = info.coordinate().latitude();

        qDebug() << "原始WGS-84坐标 - 经度:" << wgsLon << "纬度:" << wgsLat;

        double bdLon, bdLat;
        converter.convert(CoordinateSystem::WGS84,CoordinateSystem::BD09, wgsLon, wgsLat,
                                            bdLon, bdLat);

        qDebug() << "百度BD-09坐标 - 经度:" << bdLon << "纬度:" << bdLat;

        emit gotCoordinate(bdLon, bdLat);
    }
}



// 根据经纬度跳转
void MainWindow::on_lng_lat_pushButton_clicked()
{
    double lng = ui->lng_lineEdit->text().toDouble();
    double lat = ui->lat_lineEdit->text().toDouble();
    if(lng<73||lng>135)
    {
        QMessageBox::information(this, "information", "经度必须在73-135(国内)之间!");
        return;
    }else if(lat<18||lat>53)
    {
        QMessageBox::information(this, "information", "维度必须在18-53(国内)之间!");
        return;
    }
    bridge->movetocentor(lng,lat);
}

// 根据城市名跳转
void MainWindow::on_citi_name_pushButton_clicked()
{
    QString cityname = ui->city_name_lineEdit->text();
    qDebug()<<cityname;
    emit citynameCoordinate(cityname);
}

// 绘制矩形
void MainWindow::on_btdrawRect_clicked()
{
    if(ui->lineEdit_swlng->text().isEmpty()||
        ui->lineEdit_swlat->text().isEmpty()||
        ui->lineEdit_nelng->text().isEmpty()||
        ui->lineEdit_nelat->text().isEmpty()||
        ui->lineEdit_rectremark->text().isEmpty()) {
        QMessageBox::information(this, "information", "输入框不可为空!");
        return;
    }
    double swlng = ui->lineEdit_swlng->text().toDouble();
    double swlat = ui->lineEdit_swlat->text().toDouble();
    double nelng = ui->lineEdit_nelng->text().toDouble();
    double nelat = ui->lineEdit_nelat->text().toDouble();
    if((swlng<73||swlng>135)||(nelng<73||nelng>135))
    {
        QMessageBox::information(this, "information", "经度必须在73-135(国内)之间!");
        return;
    }else if((swlat<18||swlat>53)||(nelat<18||nelat>53))
    {
        QMessageBox::information(this, "information", "维度必须在18-53(国内)之间!");
        return;
    }
    QString remark = ui->lineEdit_rectremark->text();
    st_rect rect;
    rect.swlng = swlng+0.000001;
    rect.swlat = swlat+0.000001;
    rect.nelng = nelng+0.000001;
    rect.nelat = nelat+0.000001;
    rect.remark = remark;
    qDebug()<<rect.swlng;
    rect.username = m_network->Username();
    emit gotRectCoordinate(rect);
}

// 显示单点回传数据
void MainWindow::displayPoint(const struct st_point point)
{
    qDebug()<<"point.date2="<<point.date;
    qDebug()<<"displayPoint()";
    // 禁用排序
    ui->tableWidget_point->setSortingEnabled(false);



    // 添加新行 (使用rowCount()获取当前行数)
    int row = ui->tableWidget_point->rowCount();
    ui->tableWidget_point->insertRow(row);  // 插入行而不是列

    // 4个数据项
    QTableWidgetItem *items[4] = {
        new QTableWidgetItem(QString::number(point.id)),
        new QTableWidgetItem(QString::number(point.lng)),
        new QTableWidgetItem(QString::number(point.lat)),
        new QTableWidgetItem(point.remark)
    };
    int id = point.id;
    double lng = point.lng;
    double lat = point.lat;

    // 设置表格项 - 循环4次而不是5次
    for(int i = 0; i < 4; i++)
    {
        items[i]->setFlags(items[i]->flags() & ~Qt::ItemIsEditable);
        ui->tableWidget_point->setItem(row, i, items[i]);
    }

    // 添加操作button - 使用索引4，因为我们已有0-3列的数据
    QPushButton * check_button = new QPushButton("查看", ui->tableWidget_point);
    check_button->setMinimumSize(50, 20);
    ui->tableWidget_point->setCellWidget(row, 4, check_button);  // 使用正确的列索引
    // 操作，将重心移动到这个点上
    connect(check_button,&QPushButton::clicked,this,[=](){
        emit moveCentor(lng,lat);
        m_doc->show();
        m_doc->showPointData(point.id,point.lng,point.lat,point.remark);
        m_doc->move(QCursor::pos());
    });

    QPushButton * del_button = new QPushButton("删除", ui->tableWidget_point);
    del_button->setMinimumSize(50, 20);
    ui->tableWidget_point->setCellWidget(row, 5, del_button);  // 使用正确的列索引
    //删除操作，先移动中心到这个点上，再使用messagebox确认是否删除
    connect(del_button,&QPushButton::clicked,this,[this,point](){
        qDebug()<<"point.date1="<<point.date;
        emit e_removePointData(point);
    });

    // 重新启用排序（如果需要）
    ui->tableWidget_point->setSortingEnabled(true);
}

// 处理删除单点回传数据
void MainWindow::removePoint(const struct st_point point)
{
    ui->tableWidget_point->setSortingEnabled(false);

    int row = ui->tableWidget_point->currentRow();

    if(row>=0){
        ui->tableWidget_point->removeRow(row);
    }
    ui->tableWidget_point->setSortingEnabled(true);

    // 将该条数据添加到本地数据库中
    // m_locationBD->createPoint(point);
    qDebug()<<"point.date3="<<point.date;
    emit e_removePointFinish(point);
}

// 显示矩形回传数据
void MainWindow::displayRect(const struct st_rect rect)
{
    // 禁用排序
    ui->tableWidget_rect->setSortingEnabled(false);

    // 添加新行 (使用rowCount()获取当前行数)
    int row = ui->tableWidget_rect->rowCount();
    ui->tableWidget_rect->insertRow(row);  // 插入行而不是列

    // 6个数据项
    QTableWidgetItem *items[6] = {
        new QTableWidgetItem(QString::number(rect.id)),
        new QTableWidgetItem(QString::number(rect.swlng)),
        new QTableWidgetItem(QString::number(rect.swlat)),
        new QTableWidgetItem(QString::number(rect.nelng)),
        new QTableWidgetItem(QString::number(rect.nelat)),
        new QTableWidgetItem(rect.remark)
    };
    double lng = (rect.swlng + rect.nelng)/2;
    double lat = (rect.swlat + rect.nelat)/2;

    // 设置表格项 - 循环4次而不是5次
    for(int i = 0; i < 6; i++)
    {
        items[i]->setFlags(items[i]->flags() & ~Qt::ItemIsEditable);
        ui->tableWidget_rect->setItem(row, i, items[i]);
    }

    // 添加操作button - 使用索引4，因为我们已有0-3列的数据
    QPushButton * check_button = new QPushButton("查看", ui->tableWidget_rect);
    check_button->setMinimumSize(50, 20);
    ui->tableWidget_rect->setCellWidget(row, 6, check_button);  // 使用正确的列索引
    // 查看操作，将重心移动到这个点上
    connect(check_button,&QPushButton::clicked,this,[=](){
        emit moveCentor(lng,lat);
        m_doc->show();
        m_doc->showRectData(rect.id,rect.swlng,rect.swlat,rect.nelng,rect.nelat,rect.remark);
        m_doc->move(QCursor::pos());
    });

    QPushButton * del_button = new QPushButton("删除", ui->tableWidget_rect);
    del_button->setMinimumSize(50, 20);
    ui->tableWidget_rect->setCellWidget(row, 7, del_button);  // 使用正确的列索引
    //删除操作，先移动中心到这个点上，再使用messagebox确认是否删除
    connect(del_button,&QPushButton::clicked,this,[=](){
        emit e_removeRectData(rect);
    });

    // 重新启用排序（如果需要）
    ui->tableWidget_rect->setSortingEnabled(true);
}

// 处理删除矩形的回传数据
void MainWindow::removeRect(const struct st_rect rect)
{
    ui->tableWidget_rect->setSortingEnabled(false);

    int row = ui->tableWidget_rect->currentRow();

    if(row>=0){
        ui->tableWidget_rect->removeRow(row);
    }
    ui->tableWidget_rect->setSortingEnabled(true);
    // 将被删除的矩形添加到本地数据库（回收站）
    // m_locationBD->createRect(rect);
    emit e_removeRectFinish(rect);
}

// 标记点
void MainWindow::on_pushButton_2_clicked()
{
    if(ui->lineEdit_clickgetlng->text().isEmpty()||ui->lineEdit_clickgetlat->text().isEmpty()){
        // 警告输入框为空
    }
    else{
        double lng = ui->lineEdit_clickgetlng->text().toDouble();
        double lat = ui->lineEdit_clickgetlat->text().toDouble();
        QString remark = ui->lineEdit_remark->text();// 备注信息
        // 将标点发送给服务器
        st_point point;
        point.lng = lng;
        point.lat = lat;
        point.remark = remark;
        point.username = m_network->Username();
        emit e_uploadPointData(point);
    }
}

// 地址查询
void MainWindow::on_position_pushButton_clicked()
{
    QString cityname = ui->position_lineEdit->text();
    qDebug()<<cityname;
    emit citynameCoordinate(cityname);
}


// 退出
void MainWindow::on_pushButton_exit_clicked()
{
    qDebug()<<"客户端退出";
    QJsonObject json;
    json["type"] = "userExit";
    json["username"] = m_network->Username();
    emit e_sendJsonMessage(json);

    this->close();
}

// 放大/缩小
void MainWindow::on_pushButton_fullsize_clicked()
{
    if (this->isFullScreen()) {
        this->showNormal();
        ui->pushButton_fullsize->setText("放大");
    } else {
        this->showFullScreen();
        ui->pushButton_fullsize->setText("缩小");
    }
}


// 最小化
void MainWindow::on_pushButton_minimize_clicked()
{
    this->showMinimized();
}


// 主页面拖动
void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragPosition = event->globalPosition();
        event->accept();
    }
    QWidget::mousePressEvent(event);
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging && (event->buttons() & Qt::LeftButton)) {
        QPointF delta = event->globalPosition() - m_dragPosition;
        move(pos() + delta.toPoint());  // 转换为QPoint
        m_dragPosition = event->globalPosition();
        event->accept();
    }
    QWidget::mouseMoveEvent(event);
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = false;
        event->accept();
    }
    QWidget::mouseReleaseEvent(event);
}

// 重写关闭窗口事件
void MainWindow::closeEvent(QCloseEvent *event) {
    qDebug()<<"客户端退出";
    QJsonObject json;
    json["type"] = "userExit";
    json["username"] = m_network->Username();
    emit e_sendJsonMessage(json);
    event->accept();
}


// 坐标转换
void MainWindow::on_pushButton_calculate_clicked()
{
    double inputLng = ui->lineEdit_coord_transform_lng_1->text().toDouble();
    double inputLat = ui->lineEdit_coord_transform_lat_1->text().toDouble();

    QString comboboxText_1 = ui->comboBox_coord_transform_1->currentText();
    QString comboboxText_2 = ui->comboBox_coord_transform_2->currentText();
    QString comboboxText_3 = ui->comboBox_coord_transform_3->currentText();

    double outputLng1,outputLat1,outputLng2,outputLat2;

    if (converter.convert(comboboxText_1, comboboxText_2, inputLng, inputLat, outputLng1, outputLat1)) {
        ui->lineEdit_coord_transform_lng_2->setText(QString::number(outputLng1, 'f', 6));
        ui->lineEdit_coord_transform_lat_2->setText(QString::number(outputLat1, 'f', 6));
    } else {
        QMessageBox::warning(this, "错误", "不支持的坐标转换类型");
    }

    if (converter.convert(comboboxText_1, comboboxText_3, inputLng, inputLat, outputLng2, outputLat2)) {
        ui->lineEdit_coord_transform_lng_3->setText(QString::number(outputLng2, 'f', 6));
        ui->lineEdit_coord_transform_lat_3->setText(QString::number(outputLat2, 'f', 6));
    } else {
        QMessageBox::warning(this, "错误", "不支持的坐标转换类型");
    }

}


// 打开文件
void MainWindow::on_pushButton_select_target_file_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Please select file", "", "Image (*.csv *.txt)");
    ui->lineEdit_target_file->setText(filePath);
}

// 预览文件
void MainWindow::on_pushButton_preview_clicked()
{
    QString filePath = ui->lineEdit_target_file->text();
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开文件:" << file.errorString();
        noticeWindow("打开文件失败!");
        return;
    }
    noticeWindow("打开文件成功");
    QTextStream in(&file);
    QString content = in.readAll();
    ui->plainTextEdit_preview_content->clear();
    ui->plainTextEdit_preview_content->insertPlainText(content);
    file.close();
}

// 导入文件
void MainWindow::on_pushButton_import_file_clicked()
{
    QString filePath = ui->lineEdit_target_file->text();
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开文件:" << file.errorString();
        noticeWindow("打开文件失败!");
        return;
    }
    int succ_count = 0;     // 成功的行数
    int false_count = 0;    // 失败的数量
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        // 简单分割（假设数据中没有逗号在字段内）
        QStringList fields = line.split(',');

        if (fields.size() == 5) {
            st_point point;
            point.coordinateSystem = fields[0].trimmed();
            point.lng = fields[1].toDouble();
            point.lat = fields[2].toDouble();
            point.type = fields[3].trimmed();
            point.remark = fields[4].trimmed();
            point.username = m_network->Username();
            emit e_uploadPointData(point);
            succ_count+=1;
        }else if(fields.size()==7) {
            st_rect rect;
            rect.coordinateSystem = fields[0].trimmed();
            rect.swlng = fields[1].toDouble();
            rect.swlat = fields[2].toDouble();
            rect.nelng = fields[3].toDouble();
            rect.nelat = fields[4].toDouble();
            rect.type = fields[5].trimmed();
            rect.remark = fields[6].trimmed();
            rect.username = m_network->Username();
            emit e_uploadRectData(rect);
            succ_count+=1;
        }else{
            false_count += 1;
        }
        noticeWindow("成功导入"+QString::number(succ_count)+"条数据"+"\n导入失败"+QString::number(false_count)+"条数据!");
    }
    ui->lineEdit_target_file->clear();
    ui->plainTextEdit_preview_content->clear();
}

// 通知窗口
void MainWindow::noticeWindow(QString message)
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


QString MainWindow::escapeCSV(const QString& field)
{
    QString result = field;

    // 如果字段包含特殊字符，用双引号包围
    if (result.contains(',') || result.contains('"') || result.contains('\n') || result.contains('\r')) {
        // 将字段中的双引号替换为两个双引号
        result.replace("\"", "\"\"");
        result = "\"" + result + "\"";
    }
    return result;
}

// 将表格中的数据导出到文件---导出文件
void MainWindow::on_pushButton_data_export_clicked() {

    // 打开要保存的文件
    QString filePath = QFileDialog::getSaveFileName(this, "Please select file", "", "(*.csv)");
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "无法打开文件:" << file.errorString();
        noticeWindow("打开文件失败!");
        return;
    }
    int export_succ = 0;
    int total = ui->tableWidget_point->rowCount()+ui->tableWidget_rect->rowCount();

    QTextStream data(&file);
    // 导出第一个表 table_point 的数据（第2、3、4列）
    for (int row = 0; row < ui->tableWidget_point->rowCount(); ++row) {
        QStringList rowData;

        // 在最前面添加一列 "BD-09"
        rowData << escapeCSV("BD-09");

        // 只导出第2、3、4列（索引为1,2,3）
        for (int col = 1; col <= 3; ++col) { // 第2、3、4列
            QTableWidgetItem* item = ui->tableWidget_point->item(row, col);
            QString text = item ? item->text() : "";
            rowData << escapeCSV(text);
        }
        rowData.insert(rowData.size() - 1, escapeCSV("point"));
        data << rowData.join(',') << "\n";
        export_succ += 1;
    }

    // 导出第二个表 table_rect 的数据（第2、3、4、5、6列）
    for (int row = 0; row < ui->tableWidget_rect->rowCount(); ++row) {
        QStringList rowData;

        // 在最前面添加一列 "BD-09"
        rowData << escapeCSV("BD-09");
        // 只导出第2、3、4、5、6列（索引为1,2,3,4,5）
        for (int col = 1; col <= 5; ++col) { // 第2、3、4、5、6列
            QTableWidgetItem* item = ui->tableWidget_rect->item(row, col);
            QString text = item ? item->text() : "";
            rowData << escapeCSV(text);
        }
        // 在倒数第二列添加 "rect"
        // 目前有6列数据："BD-09" + 5列数据 = 6列，所以"rect"在第7列
        rowData.insert(rowData.size() - 1, escapeCSV("rect"));

        data << rowData.join(',') << "\n";
        export_succ += 1;
    }

    noticeWindow(QString("成功导出"+QString::number(export_succ)+"条数据\n")+"共"+QString::number(total)+"条数据");
}

// 上传用户信息
void MainWindow::on_pushButton_save_clicked()
{
    // 获取数据
    QString newusername = ui->lineEdit_username->text();
    QString newpw = ui->lineEdit_pw->text();
    QString newphonenum = ui->lineEdit_phonenum->text();
    QString newcompany = ui->lineEdit_company->text();
    QString newemail = ui->lineEdit_email->text();
    emit e_updataUserData(newusername,newpw,newphonenum,newcompany,newemail);
}








