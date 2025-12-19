#include "doc.h"
#include "ui_doc.h"

doc::doc(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::doc)
{
    ui->setupUi(this);
    ui->label->setStyleSheet(
        "font-size: 16px;"
        "font-weight: 500;"
        "color: #666666;"
        );
}



doc::~doc()
{
    delete ui;
}

void doc::showContact()
{
    this->setWindowTitle("联系我们");
    ui->label->setText("落魄谷中寒风吹，春秋蝉鸣少年归。\n"
                        "荡魂山处石人泪，定仙游走魔向北。\n"
                        "逆流河上万仙退，爱情不敌坚持泪。\n"
                        "宿命天成命中败。仙尊悔而我不悔。\n"
                        "早岁已知世事艰，仍许飞鸿荡云间。\n"
                        "一路寒风身如絮，命海沉浮客独行。\n"
                        "千磨万击心铸铁，殚精竭虑铸一剑。\n"
                        "今朝剑指叠云处，炼蛊炼人还炼天。\n");
}

void doc::showSfDoc()
{
    this->setWindowTitle("软件说明");
    ui->label->setText("软件说明");
}

// 显示Point详细数据
void doc::showPointData(int id, double lng, double lat, QString remark) {
    this->setWindowTitle("Point数据");
    QString pointData = "编号：" + QString::number(id) + "\n经度：" + QString::number(lng)
                                                      + "\n纬度：" + QString::number(lat)
                                                        +"\n备注：" + remark;
    ui->label->setText(pointData);
}

void doc::showPointData(QString message) {
    this->setWindowTitle("Point数据");
    ui->label->setText(message);
}

// 显示Rect详细信息
void doc::showRectData(int id, double swlng, double swlat, double nelng, double nelat, QString remark) {
    this->setWindowTitle("Rect数据");
    QString pointData = "编号：" + QString::number(id)
                        + "\n西北经度：" + QString::number(swlng)
                        + "\n西北纬度：" + QString::number(swlat)
                        + "\n东南经度：" + QString::number(nelng)
                        + "\n东南纬度：" + QString::number(nelat)
                        +"\n备注：" + remark;
    ui->label->setText(pointData);
}

void doc::showRectData(QString message) {
    this->setWindowTitle("Rect数据");
    ui->label->setText(message);
}
