#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWebEngineView>
#include <QWebEngineSettings>
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QGeoPositionInfoSource>
#include <QWebChannel>
#include <QVBoxLayout>
#include <QMessageBox>
#include <memory>
#include <QFile>
#include <QFileInfo>
#include <QFileDialog>
#include <QTextStream>
#include <QUrl>
#include <QDebug>
#include <QIODevice>
#include <QThread>
#include <QDateTime>

#include "bridge.h"
#include "login.h"
#include "network.h"
// #include "coordinateconversionrouter.h"
#include "locationsql.h"
#include "recyclebin.h"
#include "CoordinateConverter.h"
#include "parsefile.h"



QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // 初始化地图
    void initMap();

    // 连接信号槽
    void createconnect();

    // 获取定位
    void getCurrentPos();

    // 设置页面样式
    void setWidgetStyle();

    // 显示单点回传数据
    void displayPoint(const struct st_point);

    // 处理删除单点的回传数据
    void removePoint(const struct st_point);

    // 显示矩形回传数据
    void displayRect(const struct st_rect);

    // 处理删除矩形的回传数据
    void removeRect(const struct st_rect);

    // 信息提示窗口
    void noticeWindow(QString message);

    //CSV文件转换
    QString escapeCSV(const QString& field);

private slots:

    void on_btmyposion_clicked();

    void on_lng_lat_pushButton_clicked();

    void on_citi_name_pushButton_clicked();

    void on_btdrawRect_clicked();

    void on_pushButton_2_clicked();

    void on_position_pushButton_clicked();

    void onPositionUpdated(const QGeoPositionInfo &info);

    void on_pushButton_calculate_clicked();

    void on_pushButton_select_target_file_clicked();

    void on_pushButton_preview_clicked();

    void on_pushButton_import_file_clicked();

    void on_pushButton_data_export_clicked();

    void on_pushButton_save_clicked();

    void on_pushButton_close_widget_clicked();

signals:
    // 定位
    void gotCoordinate(double lng, double lat);

    // 移动中心
    void moveCentor(double lng,double lat);

    // 矩形
    void gotRectCoordinate(st_rect);

    // 城市名定位
    void citynameCoordinate(QString cityname);

    // 开启点击获取坐标
    void onclickgetCoordinates();
    // 关闭点击获取坐标
    void offclickgetCoordinates();

    /*****************本地数据库信号***************/
    void e_removePointFinish(st_point);

    void e_removeRectFinish(st_rect);

    /*****************网络信号***************/
    // 发送数据，要通过信号在network子线程中发送，不能在主线程中直接发送
    void e_sendJsonMessage(const QJsonObject &json);

    void e_uploadPointData(st_point);

    void e_uploadRectData(st_rect);

    void e_removePointData(st_point);

    void e_removeRectData(st_rect);

    void e_updataUserData(QString, QString, QString, QString, QString);


protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

    void closeEvent(QCloseEvent *event) override;


private:
    Ui::MainWindow *ui;

    // 网络模块
    std::shared_ptr<Network> m_network;

    // 网络线程
    QThread* m_netThread = nullptr;

    // 本地数据库
    std::shared_ptr<LocationSQL> m_locationBD;

    // 数据库线程
    QThread* m_dbthread = nullptr;

    // 登录页面
    login* m_login = nullptr;

    // 说明文档
    doc* m_doc = nullptr;

    // 嵌入浏览器
    QWebEngineView *webView = nullptr;
    // QWebEngineSettings *settings = nullptr;
    QWebChannel* chan = nullptr;

    // 桥接
    Bridge* bridge = nullptr;

    // 拖动
    bool m_dragging = false;
    QPointF m_dragPosition;

    // 坐标转换
    // CoordinateConversionRouter converter;

    // 坐标转换
    CoordinateConverter converter;

    // 回收站
    RecycleBin* m_RecycleBin = nullptr;

    // 解析文件
    ParseFile* m_parsefile = nullptr;

/************************QSS样式**********************/

    // tableWidget样式
    QString tableStyle = R"(
                            QTableWidget {
                                gridline-color: #e0e0e0;
                                selection-background-color: #bde0fe;
                                selection-color: #000000;
                                alternate-background-color: #f8f9fa;
                            }

                            QHeaderView::section {
                                background-color: #3a546f;
                                color: white;
                                padding: 4px;
                                border: 1px solid #6b7280;
                                font-weight: bold;
                            }

                            QTableWidget::item {
                                padding: 6px;
                                border: 1px solid #e0e0e0;
                                font-size: 12px;
                            }
    )";

    // QlineEdit样式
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

    // label样式
    QString labelStyle = "font-size: 14px;"
                         "font-weight: 500;"
                         "color: #666666;"
                         "background-color: #f8fdff;";

    QString labelWhiteStyle = "font-size: 18px;"
                              "font-weight: 500;"
                              "color: #666666;"
                              "background-color: white;";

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
    // 关闭按钮等功能按钮的样式（深色）
    QString bt_style =  "QPushButton{"
                       "border-radius: 15px;"
                       "background-color: #6b8cb0;"
                       "color: white;"
                       "font-size: 14px;"
                       "}"
                       "QPushButton:hover{"        // 鼠标悬停伪状态
                       "background-color: #3a546f;"
                       "border: 2px solid #0D47A1;"
                       "}";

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

    // QComboBox样式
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

};




#endif // MAINWINDOW_H
