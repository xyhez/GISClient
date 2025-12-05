#include "mainwindow.h"

#include <QApplication>
#include <QWebEngineSettings>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    {
        // 1. 预热 Chromium（隐藏窗口，瞬间完成）
        QWebEngineView dummy;
        dummy.load(QUrl("about:blank"));
        a.processEvents(QEventLoop::AllEvents, 50);   // 50 ms 足够

        // 2. 启用磁盘缓存（全局生效）
        auto *prof = QWebEngineProfile::defaultProfile();
        prof->setHttpCacheType(QWebEngineProfile::DiskHttpCache);
        prof->setCachePath(QDir::currentPath() + "/webcache");
        prof->setPersistentStoragePath(QDir::currentPath() + "/webstore");
    }

    QString menuStyle = R"(
        /* ========== QMenuBar 本身 ========== */
        QMenuBar {
            background: #2c2c2c;
            color: #e0e0e0;
            font: 10pt "Microsoft YaHei";
            border-bottom: 1px solid #1a1a1a;
        }

        /* 顶级菜单项（文件、编辑…） */
        QMenuBar::item {
            background: transparent;
            padding: 6px 12px;
            border-radius: 4px;
        }

        QMenuBar::item:selected {        /* 悬停 */
            background: #3a3a3a;
        }

        QMenuBar::item:pressed {         /* 按下 */
            background: #3a3a3a;
        }

        /* ========== 下拉面板 QMenu ========= */
        QMenu {
            background: #2c2c2c;
            color: #e0e0e0;
            border: 1px solid #1a1a1a;
            border-radius: 4px;
            padding: 6px;
            font: 9pt "Microsoft YaHei";
        }

        QMenu::item {
            padding: 6px 24px 6px 36px;   /* 左侧留图标位 */
            border-radius: 4px;
        }

        QMenu::item:selected {
            background: #0078d4;
        }

        QMenu::item:pressed {
            background: #106ebe;
        }

        /* 分隔线 */
        QMenu::separator {
            height: 1px;
            background: #555;
            margin: 4px 0px;
        }
        )";

    // 使用
    a.setStyleSheet(menuStyle);

    MainWindow w;
    // w.show();
    return a.exec();
}
