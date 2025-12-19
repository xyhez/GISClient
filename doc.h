#ifndef DOC_H
#define DOC_H

#include <QWidget>

namespace Ui {
class doc;
}

class doc : public QWidget
{
    Q_OBJECT

public:
    explicit doc(QWidget *parent = nullptr);
    ~doc();
    // 联系我们
    void showContact();

    // 软件说明
    void showSfDoc();

    // 显示Point详细数据
    void showPointData(int, double, double, QString);

    void showPointData(QString);

    // 显示Rect详细数据
    void showRectData(int, double, double, double, double, QString);

    void showRectData(QString);

    // 显示Rect详细数据
    void showRectData();

private:
    Ui::doc *ui;
};

#endif // DOC_H
