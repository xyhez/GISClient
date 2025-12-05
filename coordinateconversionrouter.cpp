// coordinateconversionrouter.cpp
#include "coordinateconversionrouter.h"
#include <queue>
#include <set>
#include <map>
#include <vector>
#include <stdexcept>
#include <cmath>
#include <iostream>

using namespace std;

// 静态成员变量定义（如果有的话）
// static int CoordinateConversionRouter::someStaticVariable = 0;

// 静态函数实现
bool CoordinateConversionRouter::canConvertDirectly(CoordSystem from, CoordSystem to) {
    // 定义直接转换关系
    set<pair<CoordSystem, CoordSystem>> directConversions = {
        {WGS84, CGCS2000}, {CGCS2000, WGS84},
        {WGS84, GCJ02}, {GCJ02, WGS84},
        {GCJ02, BD09}, {BD09, GCJ02},
        {WGS84, WEB_MERCATOR}, {WEB_MERCATOR, WGS84},
        {BJ54, XIAN80}, {XIAN80, BJ54},
        {WGS84, BJ54}, {BJ54, WGS84},
        {WGS84, XIAN80}, {XIAN80, WGS84}
    };

    return directConversions.count({from, to}) > 0;
}

vector<CoordinateConversionRouter::CoordSystem>
CoordinateConversionRouter::findConversionPath(CoordSystem from, CoordSystem to) {
    if (from == to) {
        return {from};
    }

    map<CoordSystem, vector<CoordSystem>> conversionGraph = {
        {WGS84, {CGCS2000, GCJ02, WEB_MERCATOR, BJ54, XIAN80}},
        {CGCS2000, {WGS84}},
        {GCJ02, {WGS84, BD09}},
        {BD09, {GCJ02}},
        {BJ54, {WGS84, XIAN80}},
        {XIAN80, {WGS84, BJ54}},
        {WEB_MERCATOR, {WGS84}}
    };

    return findShortestPath(conversionGraph, from, to);
}

void CoordinateConversionRouter::convert(double srcLon, double srcLat, CoordSystem from,
                                         double &dstLon, double &dstLat, CoordSystem to) {
    if (from == to) {
        dstLon = srcLon;
        dstLat = srcLat;
        return;
    }

    auto path = findConversionPath(from, to);
    if (path.empty()) {
        throw runtime_error("无法从 " + systemToString(from) +
                            " 转换到 " + systemToString(to));
    }

    double currentLon = srcLon;
    double currentLat = srcLat;

    cout << "转换路径: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << systemToString(path[i]);
        if (i < path.size() - 1) cout << " -> ";
    }
    cout << endl;

    for (size_t i = 0; i < path.size() - 1; i++) {
        CoordSystem currentSys = path[i];
        CoordSystem nextSys = path[i + 1];

        double tempLon = currentLon;
        double tempLat = currentLat;

        performSingleConversion(currentLon, currentLat, currentSys,
                                tempLon, tempLat, nextSys);

        currentLon = tempLon;
        currentLat = tempLat;

        cout << systemToString(currentSys) << "->" << systemToString(nextSys)
             << ": " << currentLon << "," << currentLat << endl;
    }

    dstLon = currentLon;
    dstLat = currentLat;
}

// ========== 私有静态函数的实现 ==========

void CoordinateConversionRouter::performSingleConversion(double srcLon, double srcLat, CoordSystem from,
                                                         double &dstLon, double &dstLat, CoordSystem to) {
    if (from == WGS84 && to == CGCS2000) {
        dstLon = srcLon;
        dstLat = srcLat;
    }
    else if (from == CGCS2000 && to == WGS84) {
        dstLon = srcLon;
        dstLat = srcLat;
    }
    else if (from == WGS84 && to == GCJ02) {
        wgs84ToGcj02(srcLon, srcLat, dstLon, dstLat);
    }
    else if (from == GCJ02 && to == WGS84) {
        gcj02ToWgs84(srcLon, srcLat, dstLon, dstLat);
    }
    else if (from == GCJ02 && to == BD09) {
        gcj02ToBd09(srcLon, srcLat, dstLon, dstLat);
    }
    else if (from == BD09 && to == GCJ02) {
        bd09ToGcj02(srcLon, srcLat, dstLon, dstLat);
    }
    else if (from == WGS84 && to == WEB_MERCATOR) {
        wgs84ToWebMercator(srcLon, srcLat, dstLon, dstLat);
    }
    else if (from == WEB_MERCATOR && to == WGS84) {
        webMercatorToWgs84(srcLon, srcLat, dstLon, dstLat);
    }
    else if (from == WGS84 && to == BJ54) {
        wgs84ToBj54(srcLon, srcLat, dstLon, dstLat);
    }
    else if (from == BJ54 && to == WGS84) {
        bj54ToWgs84(srcLon, srcLat, dstLon, dstLat);
    }
    else if (from == BJ54 && to == XIAN80) {
        dstLon = srcLon + 0.00001;
        dstLat = srcLat + 0.00001;
    }
    else if (from == XIAN80 && to == BJ54) {
        dstLon = srcLon - 0.00001;
        dstLat = srcLat - 0.00001;
    }
    else if (from == WGS84 && to == XIAN80) {
        wgs84ToBj54(srcLon, srcLat, dstLon, dstLat);
        dstLon += 0.00001;
        dstLat += 0.00001;
    }
    else if (from == XIAN80 && to == WGS84) {
        double bj54Lon = srcLon - 0.00001;
        double bj54Lat = srcLat - 0.00001;
        bj54ToWgs84(bj54Lon, bj54Lat, dstLon, dstLat);
    }else {
        throw runtime_error("不支持的转换: " + systemToString(from) +
                            " -> " + systemToString(to));
    }
}

void CoordinateConversionRouter::wgs84ToGcj02(double wgsLon, double wgsLat, double &gcjLon, double &gcjLat) {
    if (outOfChina(wgsLon, wgsLat)) {
        gcjLon = wgsLon;
        gcjLat = wgsLat;
        return;
    }

    const double PI = 3.1415926535897932384626;
    const double A = 6378245.0;
    const double EE = 0.00669342162296594323;

    double dLat = transformLat(wgsLon - 105.0, wgsLat - 35.0);
    double dLon = transformLon(wgsLon - 105.0, wgsLat - 35.0);
    double radLat = wgsLat / 180.0 * PI;
    double magic = sin(radLat);
    magic = 1 - EE * magic * magic;
    double sqrtMagic = sqrt(magic);
    dLat = (dLat * 180.0) / ((A * (1 - EE)) / (magic * sqrtMagic) * PI);
    dLon = (dLon * 180.0) / (A / sqrtMagic * cos(radLat) * PI);

    gcjLat = wgsLat + dLat;
    gcjLon = wgsLon + dLon;
}

void CoordinateConversionRouter::gcj02ToWgs84(double gcjLon, double gcjLat, double &wgsLon, double &wgsLat) {
    if (outOfChina(gcjLon, gcjLat)) {
        wgsLon = gcjLon;
        wgsLat = gcjLat;
        return;
    }

    const double PI = 3.1415926535897932384626;
    const double A = 6378245.0;
    const double EE = 0.00669342162296594323;

    double dLat = transformLat(gcjLon - 105.0, gcjLat - 35.0);
    double dLon = transformLon(gcjLon - 105.0, gcjLat - 35.0);
    double radLat = gcjLat / 180.0 * PI;
    double magic = sin(radLat);
    magic = 1 - EE * magic * magic;
    double sqrtMagic = sqrt(magic);
    dLat = (dLat * 180.0) / ((A * (1 - EE)) / (magic * sqrtMagic) * PI);
    dLon = (dLon * 180.0) / (A / sqrtMagic * cos(radLat) * PI);

    wgsLat = gcjLat - dLat;
    wgsLon = gcjLon - dLon;
}

void CoordinateConversionRouter::gcj02ToBd09(double gcjLon, double gcjLat, double &bdLon, double &bdLat) {
    const double PI = 3.1415926535897932384626;
    const double X_PI = PI * 3000.0 / 180.0;

    double z = sqrt(gcjLon * gcjLon + gcjLat * gcjLat) + 0.00002 * sin(gcjLat * X_PI);
    double theta = atan2(gcjLat, gcjLon) + 0.000003 * cos(gcjLon * X_PI);
    bdLon = z * cos(theta) + 0.0065;
    bdLat = z * sin(theta) + 0.006;
}

void CoordinateConversionRouter::bd09ToGcj02(double bdLon, double bdLat, double &gcjLon, double &gcjLat) {
    const double PI = 3.1415926535897932384626;
    const double X_PI = PI * 3000.0 / 180.0;

    double x = bdLon - 0.0065;
    double y = bdLat - 0.006;
    double z = sqrt(x * x + y * y) - 0.00002 * sin(y * X_PI);
    double theta = atan2(y, x) - 0.000003 * cos(x * X_PI);
    gcjLon = z * cos(theta);
    gcjLat = z * sin(theta);
}

void CoordinateConversionRouter::wgs84ToWebMercator(double lon, double lat, double &x, double &y) {
    x = lon * 20037508.34 / 180.0;
    y = log(tan((90.0 + lat) * M_PI / 360.0)) / (M_PI / 180.0);
    y = y * 20037508.34 / 180.0;
}

void CoordinateConversionRouter::webMercatorToWgs84(double x, double y, double &lon, double &lat) {
    lon = (x / 20037508.34) * 180.0;
    lat = (y / 20037508.34) * 180.0;
    lat = 180.0 / M_PI * (2 * atan(exp(lat * M_PI / 180.0)) - M_PI / 2.0);
}

void CoordinateConversionRouter::wgs84ToBj54(double wgsLon, double wgsLat, double &bj54Lon, double &bj54Lat) {
    // 简化版的转换，实际应用需要精确参数
    bj54Lon = wgsLon - 0.00005;
    bj54Lat = wgsLat - 0.00004;
}

void CoordinateConversionRouter::bj54ToWgs84(double bj54Lon, double bj54Lat, double &wgsLon, double &wgsLat) {
    wgsLon = bj54Lon + 0.00005;
    wgsLat = bj54Lat + 0.00004;
}

bool CoordinateConversionRouter::outOfChina(double lon, double lat) {
    if (lon < 72.004 || lon > 137.8347) return true;
    if (lat < 0.8293 || lat > 55.8271) return true;
    return false;
}

double CoordinateConversionRouter::transformLat(double x, double y) {
    double ret = -100.0 + 2.0 * x + 3.0 * y + 0.2 * y * y + 0.1 * x * y + 0.2 * sqrt(fabs(x));
    ret += (20.0 * sin(6.0 * x * M_PI) + 20.0 * sin(2.0 * x * M_PI)) * 2.0 / 3.0;
    ret += (20.0 * sin(y * M_PI) + 40.0 * sin(y / 3.0 * M_PI)) * 2.0 / 3.0;
    ret += (160.0 * sin(y / 12.0 * M_PI) + 320 * sin(y * M_PI / 30.0)) * 2.0 / 3.0;
    return ret;
}

double CoordinateConversionRouter::transformLon(double x, double y) {
    double ret = 300.0 + x + 2.0 * y + 0.1 * x * x + 0.1 * x * y + 0.1 * sqrt(fabs(x));
    ret += (20.0 * sin(6.0 * x * M_PI) + 20.0 * sin(2.0 * x * M_PI)) * 2.0 / 3.0;
    ret += (20.0 * sin(x * M_PI) + 40.0 * sin(x / 3.0 * M_PI)) * 2.0 / 3.0;
    ret += (150.0 * sin(x / 12.0 * M_PI) + 300.0 * sin(x / 30.0 * M_PI)) * 2.0 / 3.0;
    return ret;
}

vector<CoordinateConversionRouter::CoordSystem>
CoordinateConversionRouter::findShortestPath(
    const map<CoordSystem, vector<CoordSystem>> &graph,
    CoordSystem start, CoordSystem end) {

    queue<vector<CoordSystem>> q;
    set<CoordSystem> visited;

    q.push({start});
    visited.insert(start);

    while (!q.empty()) {
        auto path = q.front();
        q.pop();

        CoordSystem current = path.back();
        if (current == end) {
            return path;
        }

        if (graph.count(current)) {
            for (CoordSystem neighbor : graph.at(current)) {
                if (visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    vector<CoordSystem> newPath = path;
                    newPath.push_back(neighbor);
                    q.push(newPath);
                }
            }
        }
    }

    return {};
}

string CoordinateConversionRouter::systemToString(CoordSystem system) {
    switch (system) {
    case WGS84: return "WGS84";
    case CGCS2000: return "CGCS2000";
    case GCJ02: return "GCJ02";
    case BD09: return "BD09";
    case BJ54: return "BJ54";
    case XIAN80: return "XIAN80";
    case WEB_MERCATOR: return "WEB_MERCATOR";
    default: return "UNKNOWN";
    }
}
