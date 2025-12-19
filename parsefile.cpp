#include "parsefile.h"

ParseFile::ParseFile(std::shared_ptr<Network> network,QObject *parent)
    : QObject{parent}
    , m_network(network)
{

}

int ParseFile::openFile(QString filename) {
    QFileInfo fi(filename);
    m_filesize = fi.size();
    m_filetype = fi.suffix();
    QFile file(filename);
    if(!file.open(QIODevice::ReadOnly)) {
        return -1;
    }
    m_filename = filename;
    if(fi.suffix() == "txt") {
        parseTXT(filename);
    }else if(fi.suffix() == "csv") {
        parseCSV(filename);
    }else if(fi.suffix() == "kml") {
        parseKML(filename);
    }else if(fi.suffix() == "ovkml") {
        parseOVKML(filename);
    }else{
        return -1;
    }
    return 0;
}

QString ParseFile::previewFile() {
    QString content = "";
    QFile file(m_filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开文件:" << file.errorString();
        return "";
    }

    QTextStream in(&file);
    if(m_filesize>10240000) {

        content = in.read(102400);
    } else {
        content = in.readAll();
    }
    file.close();
    return content;
}

QString ParseFile::previewFile(QFile file) {
    QString content = "";
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开文件:" << file.errorString();

        return "";
    }

    QTextStream in(&file);
    if(m_filesize>10240000) {
        content = in.read(102400);
    } else {
        content = in.readAll();
    }
    file.close();
    return content;
}

QString ParseFile::previewFile(QString filename) {
    QString content = "";
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开文件:" << file.errorString();

        return "";
    }

    QTextStream in(&file);
    if(m_filesize>10240000) {

        content = in.read(102400);
    } else {
        content = in.readAll();
    }
    file.close();
    return content;
}

int ParseFile::parseTXT(QString filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开TXT文件:" << file.errorString();
        return -1;
    }

    int succ_count = 0;     // 成功的行数
    int false_count = 0;    // 失败的数量
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        // 简单分割（假设数据中没有逗号在字段内）
        QStringList fields = line.split(',');

        if (fields.size() == 5) {
            st_point point;
            point.coordinateSystem = fields[0].trimmed();
            point.lng = fields[1].toDouble();
            point.lat = fields[2].toDouble();
            point.type = fields[3].trimmed();
            point.remark = fields[4].trimmed();
            point.username = m_network->Username();
            emit e_uploadPointData(point);
            succ_count+=1;
        }else if(fields.size()==7) {
            st_rect rect;
            rect.coordinateSystem = fields[0].trimmed();
            rect.swlng = fields[1].toDouble();
            rect.swlat = fields[2].toDouble();
            rect.nelng = fields[3].toDouble();
            rect.nelat = fields[4].toDouble();
            rect.type = fields[5].trimmed();
            rect.remark = fields[6].trimmed();
            rect.username = m_network->Username();
            emit e_uploadRectData(rect);
            succ_count+=1;
        }else{
            false_count += 1;
        }
        QString message = "成功导入"+QString::number(succ_count)+"条数据"+"\n导入失败"+QString::number(false_count)+"条数据!";
        emit e_uploadResult(message);
    }

    return 0;
}

int ParseFile::parseCSV(QString filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开CSV文件:" << file.errorString();
        return -1;
    }

    int succ_count = 0;     // 成功的行数
    int false_count = 0;    // 失败的数量
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        // 简单分割（假设数据中没有逗号在字段内）
        QStringList fields = line.split(',');

        if (fields.size() == 5) {
            st_point point;
            point.coordinateSystem = fields[0].trimmed();
            point.lng = fields[1].toDouble();
            point.lat = fields[2].toDouble();
            point.type = fields[3].trimmed();
            point.remark = fields[4].trimmed();
            point.username = m_network->Username();
            emit e_uploadPointData(point);
            succ_count+=1;
        }else if(fields.size()==7) {
            st_rect rect;
            rect.coordinateSystem = fields[0].trimmed();
            rect.swlng = fields[1].toDouble();
            rect.swlat = fields[2].toDouble();
            rect.nelng = fields[3].toDouble();
            rect.nelat = fields[4].toDouble();
            rect.type = fields[5].trimmed();
            rect.remark = fields[6].trimmed();
            rect.username = m_network->Username();
            emit e_uploadRectData(rect);
            succ_count+=1;
        }else{
            false_count += 1;
        }
        QString message = "成功导入"+QString::number(succ_count)+"条数据"+"\n导入失败"+QString::number(false_count)+"条数据!";
        emit e_uploadResult(message);
    }

    return 0;
}

int ParseFile::parseKML(QString filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开KML文件:" << file.errorString();
        return -1;
    }
    QVector<st_point> pointVec;
    struct st_point point;
    QVector<st_rect> rectVec;
    struct st_rect rect;

    QXmlStreamReader xmlReader(&file);
    // 标签
    bool inPointTag = false;

    while (!xmlReader.atEnd() && !xmlReader.hasError()) {
        QXmlStreamReader::TokenType token = xmlReader.readNext();

        switch (token) {
        case QXmlStreamReader::StartElement: {
            QString elementName = xmlReader.name().toString();

            if (elementName == "Placemark") {
                point.clear();
                rect.clear();
            }
            else if (elementName == "name") {
                // point.remark = xmlReader.readElementText().trimmed();
            }
            else if (elementName == "description") {
                point.remark = xmlReader.readElementText().trimmed();
            }
            else if (elementName == "Point") {
                inPointTag = true;
            }
            else if (elementName == "coordinates" && inPointTag) {
                QString coordStr = xmlReader.readElementText().trimmed();
                // 拆分坐标字符串（格式：经度,纬度,海拔）
                QStringList coordList = coordStr.split(",");
                if (coordList.size() >= 2) {
                    point.lng = coordList[0].toDouble();
                    point.lat = coordList[1].toDouble();
                    // 海拔
                    if (coordList.size() >= 3) {
                        point.altitude = coordList[2].toDouble();
                    }
                }
            }
            break;
        }

            // 处理结束标签
        case QXmlStreamReader::EndElement: {
            QString elementName = xmlReader.name().toString();
            // 退出 <Point> 标签
            if (elementName == "Point") {
                inPointTag = false;
            }
            // 结束 <Placemark> 标签：将当前地标加入列表
            else if (elementName == "Placemark") {
                pointVec.append(point);
            }
            break;
        }

            // 忽略其他事件（空白、注释等）
        default:
            break;
        }
    }

    if (xmlReader.hasError()) {
        qDebug() << "KML 解析错误：" << xmlReader.errorString();
        pointVec.clear();
    }

    file.close();
    for(auto point : pointVec) {
        emit e_uploadPointData(point);
    }

    return 0;
}

bool ParseFile::parsePolygonCoordinates(const QString& coordStr, st_rect& rect) {
    // KML Polygon坐标格式："lng1,lat1,alt1 lng2,lat2,alt2 ... lng5,lat5,alt5"（闭合）
    QStringList coordPairs = coordStr.split(" ", Qt::SkipEmptyParts);
    if (coordPairs.size() < 4) { // 矩形至少4个顶点（闭合后5个）
        qDebug() << "多边形顶点数量不足，无法解析为矩形";
        return false;
    }
    QList<double> lngList;  // 所有顶点的经度
    QList<double> latList;  // 所有顶点的纬度
    double altitude = 0;    // 海拔（取第一个顶点的海拔）

    // 遍历所有顶点，提取经纬度和海拔
    for (int i = 0; i < coordPairs.size(); ++i) {
        QStringList lngLatAlt = coordPairs[i].split(",");
        if (lngLatAlt.size() < 2) continue;

        double lng = lngLatAlt[0].toDouble();
        double lat = lngLatAlt[1].toDouble();
        lngList.append(lng);
        latList.append(lat);

        // 提取第一个顶点的海拔（适配新增的altitude字段）
        if (i == 0 && lngLatAlt.size() >= 3) {
            altitude = lngLatAlt[2].toDouble();
        }
    }

    if (lngList.isEmpty() || latList.isEmpty()) {
        qDebug() << "未提取到有效坐标";
        return false;
    }

    // 计算西北角（NW）：最小经度 + 最大纬度
    rect.swlng = *std::min_element(lngList.begin(), lngList.end());
    rect.swlat = *std::max_element(latList.begin(), latList.end());

    // 计算东南角（SE）：最大经度 + 最小纬度
    rect.nelng = *std::max_element(lngList.begin(), lngList.end());
    rect.nelat = *std::min_element(latList.begin(), latList.end());

    // 设置海拔
    rect.altitude = altitude;

    return true;
}

int ParseFile::parseOVKML(QString filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开OVKML文件:" << file.errorString();
        return -1;
    }
    QVector<st_point> pointVec;
    struct st_point point;
    QVector<st_rect> rectVec;
    struct st_rect rect;
    QString currentDesc; // 描述
    QString currentName; // 地标名称
    QString currentCoordType; // 坐标系

    // 状态标记
    bool inPlacemark = false;
    bool inPoint = false;
    bool inPolygon = false;
    bool inOuterBoundary = false;
    bool inLinearRing = false;

    QXmlStreamReader xmlReader(&file);
    while (!xmlReader.atEnd() && !xmlReader.hasError()) {
        QXmlStreamReader::TokenType token = xmlReader.readNext();

        switch (token) {
        case QXmlStreamReader::StartElement: {
            QString elementName = xmlReader.name().toString();

            if (elementName == "Placemark" ) {
                inPlacemark = true;
                point.clear();
                rect.clear();
            }
            else if (elementName == "name" && inPlacemark) {
                currentName = xmlReader.readElementText().trimmed();
            }
            else if (elementName == "description" && inPlacemark) {
                currentDesc = xmlReader.readElementText().trimmed();
            }
            else if (elementName == "OvCoordType" && inPlacemark) {
                currentCoordType = xmlReader.readElementText().trimmed();
            }
            else if (elementName == "Point" && inPlacemark) {
                inPoint = true;
                point.type = "point";
            }
            else if(elementName == "Polygon" && inPlacemark) {
                inPolygon = true;
                rect.type = "rect";
            }
            else if (elementName == "LinearRing" && inOuterBoundary) {
                inLinearRing = true;
            }
            else if (elementName == "coordinates" && inPoint) {
                QString coordStr = xmlReader.readElementText().trimmed();
                QStringList coordList = coordStr.split(",");
                if (coordList.size() >= 2) {
                    point.lng = coordList[0].toDouble();
                    point.lat = coordList[1].toDouble();
                    // 海拔
                    if (coordList.size() >= 3) {
                        point.altitude = coordList[2].toDouble();
                    }
                }
            }
            // 解析Polygon坐标（适配st_rect的西北/东南）
            else if (elementName == "coordinates" && inLinearRing) {
                QString coordStr = xmlReader.readElementText().trimmed();
                parsePolygonCoordinates(coordStr, rect);
            }
            break;

        }

        case QXmlStreamReader::EndElement: {
            QString tagName = xmlReader.name().toString();

            // 退出嵌套标签
            if (tagName == "Point") inPoint = false;
            else if (tagName == "Polygon") inPolygon = false;
            else if (tagName == "outerBoundaryIs") inOuterBoundary = false;
            else if (tagName == "LinearRing") inLinearRing = false;

            // Placemark解析完成，填充数据并加入结果列表
            else if (tagName == "Placemark" && inPlacemark) {
                inPlacemark = false;
                QString currentDate = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

                // 处理Point数据（原有逻辑不变）
                if (point.type == "Point" && point.lng != -1 && point.lat != -1) {
                    point.coordinateSystem = currentCoordType.isEmpty() ? "CGCS2000" : currentCoordType;
                    point.remark = currentDesc.isEmpty() ? currentName : currentDesc;
                    point.date = currentDate;
                    pointVec.append(point);
                }

                // 处理Rect数据（适配新结构体）
                else if (rect.type == "Rect" && rect.swlng != 0 && rect.swlat != 0) {
                    // 坐标系统默认值改为NALL（适配结构体）
                    rect.coordinateSystem = currentCoordType.isEmpty() ? "NALL" : currentCoordType;
                    rect.remark = currentDesc.isEmpty() ? currentName : currentDesc;
                    rect.date = currentDate;
                    rectVec.append(rect);
                }
            }
            break;
        }

        default:
            break;
        }
    }

    if (xmlReader.hasError()) {
        qDebug() << "KML解析错误：" << xmlReader.errorString();
    }

    return 0;
}

