#ifndef PARSEFILE_H
#define PARSEFILE_H

// 文件名：parsefile.h
// 简介：用于解析和保存kml、ovkml、csv、txt格式的文件，无第三方依赖

#include <QObject>
#include <QFile>
#include <QFileInfo>
#include <QDebug>
#include <QXmlStreamReader>
#include <QWidget>
#include <memory>

#include "network.h"

class ParseFile : public QObject
{
    Q_OBJECT
private:

    // 打开的文件名
    QString m_filename;
    //文件缓冲区（预览文件）
    QString m_fileTXT = "";
    //文件大小（字节）
    int m_filesize = 0;
    //文件类型（csv/txt/kml/ovkml）
    QString m_filetype = "";

    // 网络
    std::shared_ptr<Network> m_network = nullptr;

public:
    explicit ParseFile(std::shared_ptr<Network> network= nullptr,QObject *parent = nullptr);

    /* @brief 处理要打开的文件，识别文件类型读取文件信息之后进行分流
     * @param QString要打开的文件
     * @return 返回值，暂时不处理
     */
    int openFile(QString filename);

    /*
     *  @brief 预览指定文件，适配了大文件的部分显示
     *  @param QFile已经打开的文件描述符，直接使用这个减少了重新打开文件的耗时
     *  @return QString拿到文件内容
     */
    QString previewFile(QFile file);

    /*
     * @brief 预览指定文件，适配了大文件的部分显示
     * @param QString要打开的文件
     * @return QString拿到文件内容
     */
    QString previewFile(QString file);

    /*
     * @brief 预览指定文件，适配了大文件的部分显示
     * @return QString拿到文件内容
     */
    QString previewFile();

    /* @brief 处理TXT文件
     * @param filename要打开的文件
     * @return 返回值，暂时不处理
     */
    int parseTXT(QString filename);

    /* @brief 处理CSV文件
     * @param filename要打开的文件
     * @return 返回值，暂时不处理
     */
    int parseCSV(QString filename);

    /* @brief 处理KML文件
     * @param filename要打开的文件
     * @return 返回值，暂时不处理
     */
    int parseKML(QString filename);

    /* @brief 处理OVKML文件
     * @param filename要打开的文件
     * @return 返回值，暂时不处理
     */
    int parseOVKML(QString filename);

    /* @brief 处理Polygon坐标，适配st_rect
     * @param QString包含坐标信息的字符串
     * @param st_rect存放Polygon的信息
     * @return 返回值，暂时不处理
     */
    bool parsePolygonCoordinates(const QString& coordStr, st_rect& rect);

signals:

    /* @brief 向服务器发送要入库的Point
     * @param st_point要入库的Point
     */
    void e_uploadPointData(st_point);

    /* @brief 向服务器发送要入库的Rect
     * @param st_point要入库的Rect
     */
    void e_uploadRectData(st_rect);

    /* @brief 向主页面发送导入文件的结果
     * @param QString导入结果
     */
    void e_uploadResult(QString);
};

#endif // PARSEFILE_H
