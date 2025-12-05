#include "recyclebin.h"
#include "ui_recyclebin.h"

RecycleBin::RecycleBin(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RecycleBin)
{
    ui->setupUi(this);
    this->setWindowTitle("回收站");
}

RecycleBin::~RecycleBin()
{
    delete ui;
}

// 回收站初始化
void RecycleBin::initRecycleBin(QVector<st_point> PointVec,QVector<st_rect> RectVec) {
    m_PointVec = PointVec;
    m_RectVec = RectVec;

    // 将数据展示在表格中
    displayPoint();
    displayRect();
}

// 刷新回收站表单
void RecycleBin::refreshTable() {

}

// 将Point数据展示在表格中
void RecycleBin::displayPoint() {
    // 禁用排序
    ui->tableWidget_point->setSortingEnabled(false);

    for(auto point:m_PointVec) {
        // 添加新行 (使用rowCount()获取当前行数)
        int row = ui->tableWidget_point->rowCount();
        ui->tableWidget_point->insertRow(row);  // 插入行而不是列

        // 4个数据项
        QTableWidgetItem *items[4] = {
            new QTableWidgetItem(QString::number(point.lng)),
            new QTableWidgetItem(QString::number(point.lat)),
            new QTableWidgetItem(point.remark),
            new QTableWidgetItem(point.date)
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
        QPushButton * check_button = new QPushButton("恢复", ui->tableWidget_point);
        check_button->setMinimumSize(50, 20);
        ui->tableWidget_point->setCellWidget(row, 4, check_button);  // 使用正确的列索引
        // 操作，将重心移动到这个点上
        connect(check_button,&QPushButton::clicked,this,[=](){
            // 恢复操作
            // 将此点的信息重新发送给服务器，重新绘制
            emit e_uploadPointData(point);
            // 恢复之后在本地数据库中删除该点
            emit e_deletePointData(point);
            // {
            //     ui->tableWidget_point->setSortingEnabled(false);

            //     int row = ui->tableWidget_point->currentRow();

            //     if(row>=0){
            //         ui->tableWidget_point->removeRow(row);
            //     }
            //     ui->tableWidget_point->setSortingEnabled(true);
            // }
        });

        QPushButton * del_button = new QPushButton("彻底删除", ui->tableWidget_point);
        del_button->setMinimumSize(50, 20);
        ui->tableWidget_point->setCellWidget(row, 5, del_button);  // 使用正确的列索引
        //删除操作，先移动中心到这个点上，再使用messagebox确认是否删除
        connect(del_button,&QPushButton::clicked,this,[=](){
            // 在本地数据库中删除该数据
            emit e_deletePointData(point);
            // 删除表中该条数据--在Mainwindow的信号处理匿名函数中进行判断删除
            // {
            //     ui->tableWidget_point->setSortingEnabled(false);

            //     int row = ui->tableWidget_point->currentRow();

            //     if(row>=0){
            //         ui->tableWidget_point->removeRow(row);
            //     }
            //     ui->tableWidget_point->setSortingEnabled(true);
            // }
        });
    }

    // 重新启用排序
    ui->tableWidget_point->setSortingEnabled(true);


}

// 将Rect数据展示在表格中
void RecycleBin::displayRect() {
    // 禁用排序
    ui->tableWidget_rect->setSortingEnabled(false);



    for(auto rect : m_RectVec) {

        // 添加新行 (使用rowCount()获取当前行数)
        int row = ui->tableWidget_rect->rowCount();
        ui->tableWidget_rect->insertRow(row);  // 插入行而不是列

        QTableWidgetItem *items[6] = {
            new QTableWidgetItem(QString::number(rect.swlng)),
            new QTableWidgetItem(QString::number(rect.swlat)),
            new QTableWidgetItem(QString::number(rect.nelng)),
            new QTableWidgetItem(QString::number(rect.nelat)),
            new QTableWidgetItem(rect.remark),
            new QTableWidgetItem(rect.date)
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
        QPushButton * check_button = new QPushButton("恢复", ui->tableWidget_rect);
        check_button->setMinimumSize(50, 20);
        ui->tableWidget_rect->setCellWidget(row, 6, check_button);  // 使用正确的列索引
        connect(check_button,&QPushButton::clicked,this,[=](){
            // 恢复数据，向服务器发送
            emit e_uploadRectData(rect);
            // 恢复之后，在本地数据库中删除该数据
            emit e_deleteRectData(rect);
            // 删除表中该条数据
        });

        QPushButton * del_button = new QPushButton("删除", ui->tableWidget_rect);
        del_button->setMinimumSize(50, 20);
        ui->tableWidget_rect->setCellWidget(row, 7, del_button);  // 使用正确的列索引
        //删除操作，先移动中心到这个点上，再使用messagebox确认是否删除
        connect(del_button,&QPushButton::clicked,this,[=](){
            // 在本地数据库中删除这条数据
            emit e_deleteRectData(rect);
            // 删除表中该条数据
        });
    }
    // 重新启用排序（如果需要）
    ui->tableWidget_rect->setSortingEnabled(true);
}

// 清空Point表
void RecycleBin::clearPointData() {
    ui->tableWidget_point->setRowCount(0);
}

// 清空Rect表
void RecycleBin::clearRectData() {
    ui->tableWidget_rect->setRowCount(0);
}

// 删除Point中指定的那条数据
void RecycleBin::deletePointData() {
    ui->tableWidget_point->setSortingEnabled(false);

    int row = ui->tableWidget_point->currentRow();

    if(row>=0){
        ui->tableWidget_point->removeRow(row);
    }
    ui->tableWidget_point->setSortingEnabled(true);

    noticeWindow("数据删除成功");
}

// 删除Rect中指定那条数据
void RecycleBin::deleteRectData() {
    ui->tableWidget_rect->setSortingEnabled(false);

    int row = ui->tableWidget_rect->currentRow();

    if(row>=0){
        ui->tableWidget_rect->removeRow(row);
    }
    ui->tableWidget_rect->setSortingEnabled(true);

    noticeWindow("数据删除成功");
}


// 信息提示窗口
void RecycleBin::noticeWindow(QString message)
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

// 接收已入库的Point添加到回收表中
void RecycleBin::addPointToTable(st_point point) {
    // 禁用排序
    ui->tableWidget_rect->setSortingEnabled(false);

    // 添加新行 (使用rowCount()获取当前行数)
    int row = ui->tableWidget_point->rowCount();
    ui->tableWidget_point->insertRow(row);  // 插入行而不是列

    // 4个数据项
    QTableWidgetItem *items[4] = {
        new QTableWidgetItem(QString::number(point.lng)),
        new QTableWidgetItem(QString::number(point.lat)),
        new QTableWidgetItem(point.remark),
        new QTableWidgetItem(point.date)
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
    QPushButton * check_button = new QPushButton("恢复", ui->tableWidget_point);
    check_button->setMinimumSize(50, 20);
    ui->tableWidget_point->setCellWidget(row, 4, check_button);  // 使用正确的列索引
    // 操作，将重心移动到这个点上
    connect(check_button,&QPushButton::clicked,this,[=](){
        // 恢复操作
        // 将此点的信息重新发送给服务器，重新绘制
        emit e_uploadPointData(point);
        // 恢复之后在本地数据库中删除该点
        emit e_deletePointData(point);
    });

    QPushButton * del_button = new QPushButton("彻底删除", ui->tableWidget_point);
    del_button->setMinimumSize(50, 20);
    ui->tableWidget_point->setCellWidget(row, 5, del_button);  // 使用正确的列索引
    //删除操作，先移动中心到这个点上，再使用messagebox确认是否删除
    connect(del_button,&QPushButton::clicked,this,[=](){
        // 在本地数据库中删除该数据
        emit e_deletePointData(point);
        // 删除表中该条数据--在Mainwindow的信号处理匿名函数中进行判断删除
    });

    // 重新启用排序
    ui->tableWidget_point->setSortingEnabled(true);
}

// 接收已入库的Point添加到回收表中
void RecycleBin::addRectToTable(st_rect rect) {
    // 禁用排序
    ui->tableWidget_rect->setSortingEnabled(false);

    // 添加新行 (使用rowCount()获取当前行数)
    int row = ui->tableWidget_rect->rowCount();
    ui->tableWidget_rect->insertRow(row);  // 插入行而不是列

    QTableWidgetItem *items[6] = {
        new QTableWidgetItem(QString::number(rect.swlng)),
        new QTableWidgetItem(QString::number(rect.swlat)),
        new QTableWidgetItem(QString::number(rect.nelng)),
        new QTableWidgetItem(QString::number(rect.nelat)),
        new QTableWidgetItem(rect.remark),
        new QTableWidgetItem(rect.date)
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
    QPushButton * check_button = new QPushButton("恢复", ui->tableWidget_rect);
    check_button->setMinimumSize(50, 20);
    ui->tableWidget_rect->setCellWidget(row, 6, check_button);  // 使用正确的列索引
    connect(check_button,&QPushButton::clicked,this,[=](){
        // 恢复数据，向服务器发送
        emit e_uploadRectData(rect);
        // 恢复之后，在本地数据库中删除该数据
        emit e_deleteRectData(rect);
        // 删除表中该条数据
    });

    QPushButton * del_button = new QPushButton("删除", ui->tableWidget_rect);
    del_button->setMinimumSize(50, 20);
    ui->tableWidget_rect->setCellWidget(row, 7, del_button);  // 使用正确的列索引
    //删除操作，先移动中心到这个点上，再使用messagebox确认是否删除
    connect(del_button,&QPushButton::clicked,this,[=](){
        // 在本地数据库中删除这条数据
        emit e_deleteRectData(rect);
    });

    // 重新启用排序
    ui->tableWidget_rect->setSortingEnabled(true);

}



// 清空Point表
void RecycleBin::on_bt_clearPoint_clicked()
{
    emit e_clearPoint();
}

// 清空Rect表
void RecycleBin::on_bt_clearRect_clicked()
{
    emit e_clearRect();
}

