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

    void on_pushButton_exit_clicked();

    void on_pushButton_fullsize_clicked();

    void on_pushButton_minimize_clicked();

    void onPositionUpdated(const QGeoPositionInfo &info);

    void on_pushButton_calculate_clicked();

    void on_pushButton_select_target_file_clicked();

    void on_pushButton_preview_clicked();

    void on_pushButton_import_file_clicked();

    void on_pushButton_data_export_clicked();

    void on_pushButton_save_clicked();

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

    // 计数器
    bool num = true;

    // 回收站
    RecycleBin* m_RecycleBin = nullptr;

};




#endif // MAINWINDOW_H
