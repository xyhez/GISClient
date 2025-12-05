#ifndef BRIDGE_H
#define BRIDGE_H
#include <QObject>
#include <QDebug>
#include <QJsonObject>
#include <memory>

#include "network.h"





class Bridge:public QObject
{
    Q_OBJECT
public:
    explicit Bridge(std::shared_ptr<Network> network,QObject *parent = nullptr);
    void createConnect();


signals:
    // 发给网页的 JSON
    void toWeb(const QJsonObject &msg);

    // 显示获取的坐标
    void getclickcoordinates(QJsonValue lng,QJsonValue lat);

    // 将单点回传数据发送给主页面进行展示
    void e_displayPoint(struct st_point);

    // 将需要删除的单点信息发送给主页面
    void e_removePoint(struct st_point);

    // 将矩形回传数据发送给主页面进行展示
    void e_displayRect(struct st_rect);

    // 将需要删除的矩形信息发送给主页面
    void e_removeRect(struct st_rect);

public slots:
    // 网页回调
    void fromWeb(const QJsonObject &msg);

    //***************************************
    // 处理单点
    void handlepoint(const QJsonObject &msg);

    // 处理矩形
    void handlerect(const QJsonObject &msg);

    // 删除单点
    void removePoint(int id);

    // 处理删除单点回传数据
    void handleRemovePoint(const QJsonObject &msg);

    // 删除矩形数据
    void removeRect(int id);

    // 处理删除矩形回传数据
    void handleRemoveRect(const QJsonObject &msg);

    //***************************************

    // 将中心点移动到该点
    void movetocentor(double,double);

    // 绘制单点
    void markPoint(int, double,double,QString);



    // 绘制矩形
    void drawRect(int, double,double,double,double,QString);

    // 城市名定位
    void cityname(QString name);

    // 开启点击获取坐标
    void onclickgetcoord();

    // 关闭点击获取坐标
    void offclickgetcoord();

    // 可以推拽
    void enableDrag();
    // 不可以拖拽
    void disableDrag();

    // 可以双击放大
    void enableDoubleClickZoom();
    //不可以双击放大
    void disableDoubleClickZoom();

    // 可以滚轮缩放
    void enableScrollWheelZoom();
    // 不可以滚轮缩放
    void disableScrollWheelZoom();

    // 可以惯性拖拽
    void enableInertia();
    // 不可以惯性拖拽
    void disableInertia();

    // 可以键盘操作
    void enableKeyboard();
    // 不可以键盘操作
    void disableKeyboard();

    // 显示比例尺
    void enablescale();
    // 隐藏比例尺
    void disablescale();

    // 显示地图类型
    void enableMapType();
    // 隐藏地图类型
    void disableMapType();

    // 显示网格
    void enableglayer();
    // 隐藏网格
    void disableglayer();

    // 显示鹰眼
    void enableOverviewMap();
    // 隐藏鹰眼
    void disableOverviewMap();

    // 启用右键菜单
    void enablecontextmenu();
    // 禁用右键菜单
    void disablecontextmenu();

    // 启用连续缩放
    void enableContinuousZoom();
    // 禁用连续缩放
    void disableContinuousZoom();

    // 启用测距
    void enableDistanceTool();
    // 禁用测距
    void disableDistanceTool();

private:
    QJsonObject json;

    // 网络
    std::shared_ptr<Network> m_net;
};

#endif // BRIDGE_H
