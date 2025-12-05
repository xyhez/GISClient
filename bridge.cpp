#include "bridge.h"

Bridge::Bridge(std::shared_ptr<Network> network,QObject *parent)
    : QObject(parent),
    m_net(network)
{
    createConnect();
}

// 注册信号槽
void Bridge::createConnect() {
    // 服务器处理Point成功之后交给网页进行绘制
    connect(m_net.get(),&Network::e_uploadPointSucc,this,[this](st_point point){
        movetocentor(point.lng,point.lat);
        markPoint(point.id, point.lng, point.lat,point.remark);  // 绘制单点
    });

    // 服务器处理Rect成功后交给网页绘制
    connect(m_net.get(),&Network::e_uploadRectSucc,this,[this](st_rect rect){
        movetocentor((rect.swlng + rect.nelng)/2, (rect.swlat + rect.nelat)/2);
        drawRect(rect.id,rect.swlng,rect.swlat,rect.nelng,rect.nelat,rect.remark);
    });

    // 删除Point
    connect(m_net.get(),&Network::e_removePointSucc,this,[this](st_point point){
        qDebug()<<"json[id]="<<point.id;
        removePoint(point.id);
    });

    // 删除Rect
    connect(m_net.get(),&Network::e_removeRectSucc,this,[this](st_rect rect){
        removeRect(rect.id);
    });

    // 绘制历史Point
    connect(m_net.get(),&Network::e_HistoryPoint,this,[this](st_point point){
        markPoint(point.id, point.lng, point.lat,point.remark);  // 绘制单点
    });

    // 绘制历史Rect
    connect(m_net.get(),&Network::e_HistoryRect,this,[this](st_rect rect){
        drawRect(rect.id,rect.swlng,rect.swlat,rect.nelng,rect.nelat,rect.remark);
    });


}

// 处理回传数据
void Bridge::fromWeb(const QJsonObject &msg) {
    if(msg["type"]=="open_ok")
    {
        qDebug()<<"地图加载成功";
    }else if(msg["type"] == "Right_click_coordinates"){ // 右键坐标

    }else if(msg["type"] == "clickcoordinates"){
        QJsonValue clicklng = msg["lng"];
        QJsonValue clicklat = msg["lat"];
        emit getclickcoordinates(clicklng,clicklat);
    }
    qDebug()<<msg;
    if(msg["type"] == "point"){ // 处理绘制单点之后的汇报数据
        handlepoint(msg);
    }else if(msg["type"] == "rect"){ // 处理绘制矩形之后的汇报数据
        handlerect(msg);
    }else if(msg["type"] == "removepoint_ack"){
        handleRemovePoint(msg);
    }else if(msg["type"] == "removerect_ack"){
        handleRemoveRect(msg);
    }

}

// 处理单点回传数据
void Bridge::handlepoint(const QJsonObject &msg)
{
    // struct st_point point;
    // point.type = msg["type"].toString();
    // point.username = m_net->Username();
    // point.id = msg["id"].toInt();
    // point.lng = msg["lng"].toDouble();
    // point.lat = msg["lat"].toDouble();
    // point.remark = msg["remark"].toString();

    // 客户端数据展示
    // emit e_displayPoint(point);
}

// 删除单点数据
void Bridge::removePoint(int id)
{
    QJsonObject json;
    json["type"]="removepoint";    // 定位
    json["id"] = id;

    emit toWeb(json);
}

// 处理删除单点回传数据
void Bridge::handleRemovePoint(const QJsonObject &msg)
{
    // 同步删除数据
    // if(msg["removed"].toBool())
    // {
    //     struct st_point removepoint;
    //     removepoint.type = "point";
    //     removepoint.id = msg["id"].toInt();
    //     removepoint.lng = msg["lng"].toDouble();
    //     removepoint.lat = msg["lat"].toDouble();
    //     emit e_removePoint(removepoint);
    // }

    // 向服务器发送删除信息
    // st_point point;
    // point.id = msg["id"].toInt();
    // point.lng = msg["lng"].toDouble();
    // point.lat = msg["lat"].toDouble();
    // point.remark = "blank";
    // point.username = m_net->Username();

    // m_net->removePointData(point);
}

// 处理矩形回传数据
void Bridge::handlerect(const QJsonObject &msg)
{
    // struct st_rect rect;
    // rect.type = msg["type"].toString();
    // rect.username = m_net->Username();
    // rect.id = msg["id"].toInt();
    // rect.swlng = msg["swlng"].toDouble();
    // rect.swlat = msg["swlat"].toDouble();
    // rect.nelng = msg["nelng"].toDouble();
    // rect.nelat = msg["nelat"].toDouble();
    // rect.remark = msg["remark"].toString();

    // // 客户端数据展示
    // emit e_displayRect(rect);
    // // 回传服务器
    // rect.coordinateSystem = "BD-09";
    // m_net->uploadRectData(rect);
}

// 删除矩形数据
void Bridge::removeRect(int id)
{
    QJsonObject json;
    json["type"]="removerect";    // 定位
    json["id"] = id;
    qDebug()<<"json[id]="<<id;
    emit toWeb(json);
}

// 处理删除单点回传数据
void Bridge::handleRemoveRect(const QJsonObject &msg)
{
    // 同步删除数据
    // if(msg["removed"].toBool())
    // {
    //     struct st_rect removerect;
    //     removerect.type = "point";
    //     removerect.id = msg["id"].toInt();
    //     removerect.swlng = msg["swlng"].toDouble();
    //     removerect.swlat = msg["swlat"].toDouble();
    //     removerect.nelng = msg["nelng"].toDouble();
    //     removerect.nelat = msg["nelat"].toDouble();
    //     emit e_removeRect(removerect);
    // }

    // // 向服务器发送要删除的Rect数据
    // st_rect rect;
    // rect.username = m_net->Username();
    // rect.id = msg["id"].toInt();;
    // rect.swlng = msg["swlng"].toDouble();;
    // rect.swlat = msg["swlat"].toDouble();;
    // rect.nelng = msg["nelng"].toDouble();;
    // rect.nelat = msg["nelat"].toDouble();;
    // rect.remark = "blank";
    // m_net->removeRectData(rect);

}


// 将中心点转移到该点
void Bridge::movetocentor(double lng,double lat)
{
    QJsonObject json;
    json["type"]="movetocentor";    // 定位
    json["lat"] = lat;
    json["lng"] = lng;
    emit toWeb(json);
}

// 标记单点
void Bridge::markPoint(int id, double lng,double lat,QString remark)
{
    json["type"]="single_point";
    json["id"] = id;
    json["lng"] = lng;
    json["lat"] = lat;
    json["remark"] = remark;
    emit toWeb(json);
}

// 绘制矩形
void Bridge::drawRect(int id, double swlng,double swlat,double nelng,double nelat,QString remark)
{
    QJsonObject json;
    json["type"]="drawRect";    // 定位
    json["id"] = id;
    json["swlat"] = swlat;  // 西南角的坐标
    json["swlng"] = swlng;
    json["nelat"] = nelat;  // 东北角的坐标
    json["nelng"] = nelng;
    json["remark"] = remark;
    emit toWeb(json);  // 发送给网页
    qDebug()<<"绘制矩形";
}

// 可以拖拽
void Bridge::enableDrag()
{
    QJsonObject json;
    json["type"]="enableDrag";
    emit toWeb(json);
}

// 城市名定位
void Bridge::cityname(QString name)
{
    QJsonObject json;
    json["type"]="cityname";
    json["cityname"] = name;
    emit toWeb(json);
}

// 开启点击获取坐标
void Bridge::onclickgetcoord()
{
    QJsonObject json;
    json["type"]="onclickgetcoord";
    emit toWeb(json);
}

// 关闭点击获取坐标
void Bridge::offclickgetcoord()
{
    QJsonObject json;
    json["type"]="offclickgetcoord";
    emit toWeb(json);
}

// 不可以拖拽
void Bridge::disableDrag()
{
    QJsonObject json;
    json["type"]="disableDrag";
    emit toWeb(json);
}

//可以拖拽
void Bridge::disableDoubleClickZoom()
{
    QJsonObject json;
    json["type"]="disableDoubleClickZoom";
    emit toWeb(json);
}

// 不可以拖拽
void Bridge::enableDoubleClickZoom()
{
    QJsonObject json;
    json["type"]="enableDoubleClickZoom";
    emit toWeb(json);
}

// 可以缩放
void Bridge::enableScrollWheelZoom()
{
    QJsonObject json;
    json["type"]="enableScrollWheelZoom";
    emit toWeb(json);
}

// 不可以缩放
void Bridge::disableScrollWheelZoom()
{
    QJsonObject json;
    json["type"]="disableScrollWheelZoom";
    emit toWeb(json);
}

// 可以惯性拖拽
void Bridge::enableInertia()
{
    QJsonObject json;
    json["type"]="enableInertia";
    emit toWeb(json);
}

// 不可以惯性拖拽
void Bridge::disableInertia()
{
    QJsonObject json;
    json["type"]="disableInertia";
    emit toWeb(json);
}

// 可以键盘操作
void Bridge::enableKeyboard()
{
    QJsonObject json;
    json["type"]="enableKeyboard";
    emit toWeb(json);
}

// 不可以键盘操作
void Bridge::disableKeyboard()
{
    QJsonObject json;
    json["type"]="disableKeyboard";
    emit toWeb(json);
}

// 显示比例尺
void Bridge::enablescale()
{
    QJsonObject json;
    json["type"]="enablescale";
    emit toWeb(json);
}

// 隐藏比例尺
void Bridge::disablescale()
{
    QJsonObject json;
    json["type"]="disablescale";
    emit toWeb(json);
}

// 显示地图类型
void Bridge::enableMapType()
{
    QJsonObject json;
    json["type"]="enableMapType";
    emit toWeb(json);
}

// 隐藏地图类型
void Bridge::disableMapType()
{
    QJsonObject json;
    json["type"]="disableMapType";
    emit toWeb(json);
}

// 显示网格
void Bridge::enableglayer()
{
    QJsonObject json;
    json["type"]="enableglayer";
    emit toWeb(json);
}

// 隐藏网格
void Bridge::disableglayer()
{
    QJsonObject json;
    json["type"]="disableglayer";
    emit toWeb(json);
}

// 显示鹰眼
void Bridge::enableOverviewMap()
{
    QJsonObject json;
    json["type"]="enableOverviewMap";
    emit toWeb(json);
}

// 隐藏鹰眼
void Bridge::disableOverviewMap()
{
    QJsonObject json;
    json["type"]="disableOverviewMap";
    emit toWeb(json);
}

// 启用右键菜单
void Bridge::enablecontextmenu()
{
    QJsonObject json;
    json["type"]="enablecontextmenu";
    emit toWeb(json);
}

// 禁用右键菜单
void Bridge::disablecontextmenu()
{
    QJsonObject json;
    json["type"]="disablecontextmenu";
    emit toWeb(json);
}

// 启用连续缩放
void Bridge::enableContinuousZoom()
{
    QJsonObject json;
    json["type"]="enableContinuousZoom";
    emit toWeb(json);
}

// 禁用连续缩放
void Bridge::disableContinuousZoom()
{
    QJsonObject json;
    json["type"]="disableContinuousZoom";
    emit toWeb(json);
}

// 启用测距
void Bridge::enableDistanceTool()
{
    QJsonObject json;
    json["type"]="enableDistanceTool";
    emit toWeb(json);
}

// 禁用测距
void Bridge::disableDistanceTool()
{
    QJsonObject json;
    json["type"]="disableDistanceTool";
    emit toWeb(json);
}


