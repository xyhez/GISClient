#ifndef RECYCLEBIN_H
#define RECYCLEBIN_H

#include <QWidget>
#include <QPushButton>
#include <qlabel.h>
#include <QPropertyAnimation>

#include "network.h"

namespace Ui {
class RecycleBin;
}

class RecycleBin : public QWidget
{
    Q_OBJECT

public:
    explicit RecycleBin(QWidget *parent = nullptr);
    ~RecycleBin();

    // 回收站初始化
    void initRecycleBin(QVector<st_point>,QVector<st_rect>);

    // 刷新回收站表单
    void refreshTable();

    // 删除Point表中指定的那条数据
    void deletePointData();

    // 删除Rect表中指定的那条数据
    void deleteRectData();

    // 接收已入库的Point添加到回收表中
    void addPointToTable(st_point);

    // 接收已入库的Rect添加到回收表中
    void addRectToTable(st_rect);

    // 清空Point表
    void clearPointData();

    // 清空Rect表
    void clearRectData();

protected:
    // 将Point数据展示在表格中
    void displayPoint();

    // 将Rect数据展示在表格中
    void displayRect();

    // 信息提示窗口
    void noticeWindow(QString message);


signals:
    // 恢复数据
    void e_uploadPointData(st_point point);
    void e_uploadRectData(st_rect rect);

    // 彻底删除数据
    void e_deletePointData(st_point point);
    void e_deleteRectData(st_rect rect);

    // 清空本地数据库的Point表
    void e_clearPoint();

    // 清空本地数据库的Rect表
    void e_clearRect();

private slots:
    void on_bt_clearPoint_clicked();

    void on_bt_clearRect_clicked();

private:
    Ui::RecycleBin *ui;

    // 回收站中Point数据
    QVector<st_point> m_PointVec;
    // 回收站中Rect数据
    QVector<st_rect> m_RectVec;
};

#endif // RECYCLEBIN_H
