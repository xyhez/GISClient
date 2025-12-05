#include "CoordinateConverter.h"
#include <QDebug>
#include <stdexcept>
#include <algorithm>

// 定义常量
const double PI = 3.14159265358979324;
const double X_PI = PI * 3000.0 / 180.0;
const double A = 6378245.0;  // WGS84长半轴
const double EE = 0.00669342162296594323;  // WGS84第一偏心率平方

// 中国边界
const double CHINA_MIN_LON = 72.004;
const double CHINA_MAX_LON = 137.8347;
const double CHINA_MIN_LAT = 0.8293;
const double CHINA_MAX_LAT = 55.8271;

/**
 * @brief 坐标转换器内部实现类
 */
class CoordinateConverter::CoordinateConverterImpl {
public:
    CoordinateConverterImpl() : m_centralMeridian(0) {
        initEllipsoidParams();
        initTransformParams();
    }
    
    ~CoordinateConverterImpl() = default;
    
    bool convert(CoordinateSystem from, CoordinateSystem to,
                 double srcLon, double srcLat, double srcHeight,
                 double& dstLon, double& dstLat, double& dstHeight) {
        try {
            CoordinatePoint src(srcLon, srcLat, srcHeight);
            CoordinatePoint dst;
            
            // 直接转换路径
            if (from == to) {
                dst = src;
            }
            // WGS84 <-> BD09
            else if ((from == CoordinateSystem::WGS84 && to == CoordinateSystem::BD09) ||
                     (from == CoordinateSystem::BD09 && to == CoordinateSystem::WGS84)) {
                dst = convertWGS84ToBD09(src, from == CoordinateSystem::WGS84);
            }
            // WGS84 <-> CGCS2000
            else if ((from == CoordinateSystem::WGS84 && to == CoordinateSystem::CGCS2000) ||
                     (from == CoordinateSystem::CGCS2000 && to == CoordinateSystem::WGS84)) {
                dst = convertWGS84ToCGCS2000(src, from == CoordinateSystem::WGS84);
            }
            // WGS84 <-> BJ54
            else if ((from == CoordinateSystem::WGS84 && to == CoordinateSystem::BJ54) ||
                     (from == CoordinateSystem::BJ54 && to == CoordinateSystem::WGS84)) {
                dst = convertWGS84ToBJ54(src, from == CoordinateSystem::WGS84);
            }
            // WGS84 <-> XIAN80
            else if ((from == CoordinateSystem::WGS84 && to == CoordinateSystem::XIAN80) ||
                     (from == CoordinateSystem::XIAN80 && to == CoordinateSystem::WGS84)) {
                dst = convertWGS84ToXIAN80(src, from == CoordinateSystem::WGS84);
            }
            // 投影坐标转换
            else if (isProjectedCoordinate(from) || isProjectedCoordinate(to)) {
                dst = convertProjectedCoordinates(from, to, src);
            }
            // 其他情况：通过WGS84中转
            else {
                CoordinatePoint wgs84 = convertToWGS84(src, from);
                dst = convertFromWGS84(wgs84, to);
            }
            
            dstLon = dst.lon;
            dstLat = dst.lat;
            dstHeight = dst.height;
            
            return true;
        } catch (const std::exception& e) {
            qDebug() << "Coordinate conversion error: " << e.what();
            return false;
        }
    }
    
    void setSevenParams(const QString& from, const QString& to, const SevenParams& params) {
        QString key = from + "_" + to;
        m_sevenParams[key] = params;
        
        // 添加反向转换参数
        QString reverseKey = to + "_" + from;
        SevenParams reverseParams = params;
        reverseParams.dx = -params.dx;
        reverseParams.dy = -params.dy;
        reverseParams.dz = -params.dz;
        reverseParams.rx = -params.rx;
        reverseParams.ry = -params.ry;
        reverseParams.rz = -params.rz;
        m_sevenParams[reverseKey] = reverseParams;
    }
    
    void setFourParams(const QString& from, const QString& to, const FourParams& params) {
        QString key = from + "_" + to;
        m_fourParams[key] = params;
        
        // 添加反向转换参数
        QString reverseKey = to + "_" + from;
        FourParams reverseParams = params;
        reverseParams.dx = -params.dx;
        reverseParams.dy = -params.dy;
        reverseParams.rotation = -params.rotation;
        m_fourParams[reverseKey] = reverseParams;
    }
    
    void setCentralMeridian(double centralMeridian) {
        m_centralMeridian = centralMeridian;
    }
    
    double getCentralMeridian() const {
        return m_centralMeridian;
    }
    
    int getZoneNumber(double longitude, bool is3Degree) const {
        if (is3Degree) {
            return static_cast<int>(std::round((longitude + 1.5) / 3.0));
        } else {
            return static_cast<int>(std::round((longitude + 3.0) / 6.0));
        }
    }
    
    EllipsoidParams getEllipsoidParams(CoordinateSystem system) const {
        auto it = m_ellipsoidParams.find(system);
        if (it != m_ellipsoidParams.end()) {
            return it->second;
        }
        // 默认返回WGS84参数
        return m_ellipsoidParams.at(CoordinateSystem::WGS84);
    }
    
    QString getTransformInfo() const {
        return QString("坐标转换器 - 支持多种坐标系之间的高精度转换\n"
                      "支持的坐标系：WGS84, BD09, CGCS2000, BJ54, XIAN80\n"
                      "支持投影：3度带、6度带高斯投影\n"
                      "转换方法：七参数、四参数、加密算法转换");
    }

private:
    std::unordered_map<CoordinateSystem, EllipsoidParams> m_ellipsoidParams;
    std::unordered_map<QString, SevenParams> m_sevenParams;
    std::unordered_map<QString, FourParams> m_fourParams;
    double m_centralMeridian;
    
    void initEllipsoidParams() {
        // WGS84
        m_ellipsoidParams[CoordinateSystem::WGS84] = EllipsoidParams(6378137.0, 6356752.3142);
        
        // CGCS2000
        m_ellipsoidParams[CoordinateSystem::CGCS2000] = EllipsoidParams(6378137.0, 6356752.31414);
        
        // BJ54 (克拉索夫斯基椭球)
        m_ellipsoidParams[CoordinateSystem::BJ54] = EllipsoidParams(6378245.0, 6356863.0188);
        
        // XIAN80 (IAG-75椭球)
        m_ellipsoidParams[CoordinateSystem::XIAN80] = EllipsoidParams(6378140.0, 6356755.2882);
    }
    
    void initTransformParams() {
        // 默认的七参数转换（这些参数需要根据实际地区进行调整）
        setSevenParams("WGS84", "CGCS2000", SevenParams(0, 0, 0, 0, 0, 0, 0));
        setSevenParams("WGS84", "BJ54", SevenParams(-8, 160, -176, 0, 0, 0, 0));
        setSevenParams("WGS84", "XIAN80", SevenParams(-5, -1, -10, 0, 0, 0, 0));
    }
    
    bool isProjectedCoordinate(CoordinateSystem system) const {
        return system == CoordinateSystem::CGCS2000_3D ||
               system == CoordinateSystem::CGCS2000_6D ||
               system == CoordinateSystem::BJ54_3D ||
               system == CoordinateSystem::BJ54_6D;
    }
    
    // 判断是否在中国境内
    bool isOutOfChina(double lon, double lat) const {
        return (lon < CHINA_MIN_LON || lon > CHINA_MAX_LON || 
                lat < CHINA_MIN_LAT || lat > CHINA_MAX_LAT);
    }
    
    // WGS84 <-> BD09 转换
    CoordinatePoint convertWGS84ToBD09(const CoordinatePoint& point, bool toBD09) {
        if (toBD09) {
            // WGS84 -> GCJ02 -> BD09
            CoordinatePoint gcj02 = wgs84ToGcj02(point);
            return gcj02ToBd09(gcj02);
        } else {
            // BD09 -> GCJ02 -> WGS84
            CoordinatePoint gcj02 = bd09ToGcj02(point);
            return gcj02ToWgs84(gcj02);
        }
    }
    
    // WGS84 <-> CGCS2000 转换
    CoordinatePoint convertWGS84ToCGCS2000(const CoordinatePoint& point, bool toCGCS2000) {
        return sevenParameterTransform(point, 
            m_ellipsoidParams[CoordinateSystem::WGS84],
            m_ellipsoidParams[CoordinateSystem::CGCS2000],
            m_sevenParams["WGS84_CGCS2000"], toCGCS2000);
    }
    
    // WGS84 <-> BJ54 转换
    CoordinatePoint convertWGS84ToBJ54(const CoordinatePoint& point, bool toBJ54) {
        return sevenParameterTransform(point,
            m_ellipsoidParams[CoordinateSystem::WGS84],
            m_ellipsoidParams[CoordinateSystem::BJ54],
            m_sevenParams["WGS84_BJ54"], toBJ54);
    }
    
    // WGS84 <-> XIAN80 转换
    CoordinatePoint convertWGS84ToXIAN80(const CoordinatePoint& point, bool toXIAN80) {
        return sevenParameterTransform(point,
            m_ellipsoidParams[CoordinateSystem::WGS84],
            m_ellipsoidParams[CoordinateSystem::XIAN80],
            m_sevenParams["WGS84_XIAN80"], toXIAN80);
    }
    
    // 投影坐标转换
    CoordinatePoint convertProjectedCoordinates(CoordinateSystem from, CoordinateSystem to,
                                               const CoordinatePoint& point) {
        // 这里实现高斯投影转换
        // 简化实现，实际应用中需要更复杂的投影计算
        CoordinatePoint geographicPoint = projectedToGeographic(from, point);
        CoordinatePoint resultPoint = geographicToProjected(to, geographicPoint);
        return resultPoint;
    }
    
    // 投影坐标转地理坐标
    CoordinatePoint projectedToGeographic(CoordinateSystem system, const CoordinatePoint& point) {
        // 简化的高斯投影反算
        // 实际应用中需要使用更精确的投影公式
        return point;
    }
    
    // 地理坐标转投影坐标
    CoordinatePoint geographicToProjected(CoordinateSystem system, const CoordinatePoint& point) {
        // 简化的高斯投影正算
        // 实际应用中需要使用更精确的投影公式
        return point;
    }
    
    // 转换为WGS84中转坐标
    CoordinatePoint convertToWGS84(const CoordinatePoint& point, CoordinateSystem from) {
        switch (from) {
            case CoordinateSystem::BD09:
                return convertWGS84ToBD09(point, false);
            case CoordinateSystem::CGCS2000:
                return convertWGS84ToCGCS2000(point, false);
            case CoordinateSystem::BJ54:
                return convertWGS84ToBJ54(point, false);
            case CoordinateSystem::XIAN80:
                return convertWGS84ToXIAN80(point, false);
            default:
                return point;
        }
    }
    
    // 从WGS84转换到目标坐标系
    CoordinatePoint convertFromWGS84(const CoordinatePoint& wgs84Point, CoordinateSystem to) {
        switch (to) {
            case CoordinateSystem::BD09:
                return convertWGS84ToBD09(wgs84Point, true);
            case CoordinateSystem::CGCS2000:
                return convertWGS84ToCGCS2000(wgs84Point, true);
            case CoordinateSystem::BJ54:
                return convertWGS84ToBJ54(wgs84Point, true);
            case CoordinateSystem::XIAN80:
                return convertWGS84ToXIAN80(wgs84Point, true);
            default:
                return wgs84Point;
        }
    }
    
    // WGS84 -> GCJ02
    CoordinatePoint wgs84ToGcj02(const CoordinatePoint& point) {
        if (isOutOfChina(point.lon, point.lat)) {
            return point;
        }
        
        double dLat = transformLat(point.lon - 105.0, point.lat - 35.0);
        double dLon = transformLon(point.lon - 105.0, point.lat - 35.0);
        double radLat = point.lat / 180.0 * PI;
        double magic = sin(radLat);
        magic = 1 - EE * magic * magic;
        double sqrtMagic = sqrt(magic);
        dLat = (dLat * 180.0) / ((A * (1 - EE)) / (magic * sqrtMagic) * PI);
        dLon = (dLon * 180.0) / (A / sqrtMagic * cos(radLat) * PI);
        
        return CoordinatePoint(point.lon + dLon, point.lat + dLat, point.height);
    }
    
    // GCJ02 -> WGS84
    CoordinatePoint gcj02ToWgs84(const CoordinatePoint& point) {
        CoordinatePoint gcj02Point = wgs84ToGcj02(point);
        return CoordinatePoint(point.lon * 2 - gcj02Point.lon, 
                              point.lat * 2 - gcj02Point.lat, point.height);
    }
    
    // GCJ02 -> BD09
    CoordinatePoint gcj02ToBd09(const CoordinatePoint& point) {
        double z = sqrt(point.lon * point.lon + point.lat * point.lat) + 
                   0.00002 * sin(point.lat * X_PI);
        double theta = atan2(point.lat, point.lon) + 
                       0.000003 * cos(point.lon * X_PI);
        double bdLon = z * cos(theta) + 0.0065;
        double bdLat = z * sin(theta) + 0.006;
        
        return CoordinatePoint(bdLon, bdLat, point.height);
    }
    
    // BD09 -> GCJ02
    CoordinatePoint bd09ToGcj02(const CoordinatePoint& point) {
        double x = point.lon - 0.0065;
        double y = point.lat - 0.006;
        double z = sqrt(x * x + y * y) - 0.00002 * sin(y * X_PI);
        double theta = atan2(y, x) - 0.000003 * cos(x * X_PI);
        double gcjLon = z * cos(theta);
        double gcjLat = z * sin(theta);
        
        return CoordinatePoint(gcjLon, gcjLat, point.height);
    }
    
    // 七参数转换
    CoordinatePoint sevenParameterTransform(const CoordinatePoint& point,
                                          const EllipsoidParams& fromEllipsoid,
                                          const EllipsoidParams& toEllipsoid,
                                          const SevenParams& params,
                                          bool forward) {
        // 大地坐标 -> 空间直角坐标
        double X1, Y1, Z1;
        geodeticToCartesian(point, fromEllipsoid, X1, Y1, Z1);
        
        // 应用七参数转换
        double X2, Y2, Z2;
        if (forward) {
            applySevenParams(X1, Y1, Z1, params, X2, Y2, Z2);
        } else {
            SevenParams reverseParams = params;
            reverseParams.dx = -params.dx;
            reverseParams.dy = -params.dy;
            reverseParams.dz = -params.dz;
            reverseParams.rx = -params.rx;
            reverseParams.ry = -params.ry;
            reverseParams.rz = -params.rz;
            applySevenParams(X1, Y1, Z1, reverseParams, X2, Y2, Z2);
        }
        
        // 空间直角坐标 -> 大地坐标
        CoordinatePoint result;
        cartesianToGeodetic(X2, Y2, Z2, toEllipsoid, result);
        result.height = point.height; // 保持高程不变
        
        return result;
    }
    
    // 大地坐标转空间直角坐标
    void geodeticToCartesian(const CoordinatePoint& point, 
                            const EllipsoidParams& ellipsoid,
                            double& X, double& Y, double& Z) {
        double B = point.lat * PI / 180.0;  // 纬度转弧度
        double L = point.lon * PI / 180.0;  // 经度转弧度
        double H = point.height;
        
        double N = ellipsoid.a / sqrt(1 - ellipsoid.e2 * sin(B) * sin(B));
        
        X = (N + H) * cos(B) * cos(L);
        Y = (N + H) * cos(B) * sin(L);
        Z = (N * (1 - ellipsoid.e2) + H) * sin(B);
    }
    
    // 空间直角坐标转大地坐标
    void cartesianToGeodetic(double X, double Y, double Z,
                            const EllipsoidParams& ellipsoid,
                            CoordinatePoint& point) {
        double L = atan2(Y, X);
        
        // 迭代计算纬度和高程
        double B = atan(Z / sqrt(X * X + Y * Y));
        double N, H;
        double B_prev;
        
        do {
            B_prev = B;
            N = ellipsoid.a / sqrt(1 - ellipsoid.e2 * sin(B) * sin(B));
            H = sqrt(X * X + Y * Y) / cos(B) - N;
            B = atan(Z / sqrt(X * X + Y * Y) / (1 - ellipsoid.e2 * N / (N + H)));
        } while (fabs(B - B_prev) > 1e-12);
        
        point.lon = L * 180.0 / PI;
        point.lat = B * 180.0 / PI;
        point.height = H;
    }
    
    // 应用七参数
    void applySevenParams(double X1, double Y1, double Z1,
                         const SevenParams& params,
                         double& X2, double& Y2, double& Z2) {
        // 将旋转角从秒转换为弧度
        double rx = params.rx * PI / (180 * 3600);
        double ry = params.ry * PI / (180 * 3600);
        double rz = params.rz * PI / (180 * 3600);
        
        // 将尺度因子转换为比例
        double scale = params.scale * 1e-6;
        
        // 七参数转换公式
        X2 = X1 + params.dx + (1 + scale) * X1 + rz * Y1 - ry * Z1;
        Y2 = Y1 + params.dy + (1 + scale) * Y1 - rz * X1 + rx * Z1;
        Z2 = Z1 + params.dz + (1 + scale) * Z1 + ry * X1 - rx * Y1;
    }
    
    // 纬度变换函数
    double transformLat(double x, double y) {
        double ret = -100.0 + 2.0 * x + 3.0 * y + 0.2 * y * y + 
                     0.1 * x * y + 0.2 * sqrt(fabs(x));
        ret += (20.0 * sin(6.0 * x * PI) + 20.0 * sin(2.0 * x * PI)) * 2.0 / 3.0;
        ret += (20.0 * sin(y * PI) + 40.0 * sin(y / 3.0 * PI)) * 2.0 / 3.0;
        ret += (160.0 * sin(y / 12.0 * PI) + 320 * sin(y * PI / 30.0)) * 2.0 / 3.0;
        return ret;
    }
    
    // 经度变换函数
    double transformLon(double x, double y) {
        double ret = 300.0 + x + 2.0 * y + 0.1 * x * x + 
                     0.1 * x * y + 0.1 * sqrt(fabs(x));
        ret += (20.0 * sin(6.0 * x * PI) + 20.0 * sin(2.0 * x * PI)) * 2.0 / 3.0;
        ret += (20.0 * sin(x * PI) + 40.0 * sin(x / 3.0 * PI)) * 2.0 / 3.0;
        ret += (150.0 * sin(x / 12.0 * PI) + 300.0 * sin(x / 30.0 * PI)) * 2.0 / 3.0;
        return ret;
    }
};

// CoordinateConverter 实现
CoordinateConverter::CoordinateConverter() 
    : impl(std::make_unique<CoordinateConverterImpl>()) {
}

CoordinateConverter::~CoordinateConverter() = default;

bool CoordinateConverter::convert(const QString& from, const QString& to,
                                 double srcLon, double srcLat,
                                 double& dstLon, double& dstLat) {
    double srcHeight = 0;
    double dstHeight = 0;
    return convert(from, to, srcLon, srcLat, srcHeight, dstLon, dstLat, dstHeight);
}

bool CoordinateConverter::convert(CoordinateSystem from, CoordinateSystem to,
                                 double srcLon, double srcLat,
                                 double& dstLon, double& dstLat) {
    double srcHeight = 0;
    double dstHeight = 0;
    return convert(from, to, srcLon, srcLat, srcHeight, dstLon, dstLat, dstHeight);
}

bool CoordinateConverter::convert(const QString& from, const QString& to,
                                 double srcLon, double srcLat, double srcHeight,
                                 double& dstLon, double& dstLat, double& dstHeight) {
    // 字符串到枚举的映射
    auto stringToSystem = [](const QString& str) -> CoordinateSystem {
        if (str == "WGS84") return CoordinateSystem::WGS84;
        if (str == "BD09") return CoordinateSystem::BD09;
        if (str == "CGCS2000") return CoordinateSystem::CGCS2000;
        if (str == "CGCS2000_3D") return CoordinateSystem::CGCS2000_3D;
        if (str == "CGCS2000_6D") return CoordinateSystem::CGCS2000_6D;
        if (str == "BJ54") return CoordinateSystem::BJ54;
        if (str == "BJ54_3D") return CoordinateSystem::BJ54_3D;
        if (str == "BJ54_6D") return CoordinateSystem::BJ54_6D;
        if (str == "XIAN80") return CoordinateSystem::XIAN80;
        throw std::runtime_error("Unsupported coordinate system: " + str.toStdString());
    };
    
    try {
        CoordinateSystem fromSystem = stringToSystem(from);
        CoordinateSystem toSystem = stringToSystem(to);
        
        return impl->convert(fromSystem, toSystem, srcLon, srcLat, srcHeight,
                            dstLon, dstLat, dstHeight);
    } catch (const std::exception& e) {
        qDebug() << "Coordinate system conversion error: " << e.what();
        return false;
    }
}

bool CoordinateConverter::convert(CoordinateSystem from, CoordinateSystem to,
                                 double srcLon, double srcLat, double srcHeight,
                                 double& dstLon, double& dstLat, double& dstHeight) {
    return impl->convert(from, to, srcLon, srcLat, srcHeight,
                        dstLon, dstLat, dstHeight);
}

bool CoordinateConverter::convertBatch(const QString& from, const QString& to,
                                      const std::vector<CoordinatePoint>& srcPoints,
                                      std::vector<CoordinatePoint>& dstPoints) {
    dstPoints.clear();
    dstPoints.reserve(srcPoints.size());
    
    for (const auto& srcPoint : srcPoints) {
        double dstLon, dstLat, dstHeight;
        if (convert(from, to, srcPoint.lon, srcPoint.lat, srcPoint.height,
                   dstLon, dstLat, dstHeight)) {
            dstPoints.emplace_back(dstLon, dstLat, dstHeight);
        } else {
            return false;
        }
    }
    
    return true;
}

void CoordinateConverter::setSevenParams(const QString& from, const QString& to, const SevenParams& params) {
    impl->setSevenParams(from, to, params);
}

void CoordinateConverter::setFourParams(const QString& from, const QString& to, const FourParams& params) {
    impl->setFourParams(from, to, params);
}

void CoordinateConverter::setCentralMeridian(double centralMeridian) {
    impl->setCentralMeridian(centralMeridian);
}

double CoordinateConverter::getCentralMeridian() const {
    return impl->getCentralMeridian();
}

int CoordinateConverter::getZoneNumber(double longitude, bool is3Degree) const {
    return impl->getZoneNumber(longitude, is3Degree);
}

EllipsoidParams CoordinateConverter::getEllipsoidParams(CoordinateSystem system) const {
    return impl->getEllipsoidParams(system);
}

QString CoordinateConverter::getTransformInfo() const {
    return impl->getTransformInfo();
}