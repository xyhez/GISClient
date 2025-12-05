#ifndef COORDINATECONVERTER_H
#define COORDINATECONVERTER_H

#include <QString>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <memory>

/**
 * @brief 坐标系类型枚举
 */
enum class CoordinateSystem {
    WGS84,           // WGS-84 地理坐标系
    BD09,            // 百度坐标系
    CGCS2000,        // 国家2000大地坐标系
    CGCS2000_3D,     // CGCS2000 3度带投影
    CGCS2000_6D,     // CGCS2000 6度带投影
    BJ54,            // 北京54坐标系
    BJ54_3D,         // BJ54 3度带投影
    BJ54_6D,         // BJ54 6度带投影
    XIAN80           // 西安80坐标系
};

/**
 * @brief 椭球参数结构体
 */
struct EllipsoidParams {
    double a;        // 长半轴 (米)
    double b;        // 短半轴 (米)
    double f;        // 扁率
    double e;        // 第一偏心率
    double e2;       // 第一偏心率平方
    
    // 默认构造函数
    EllipsoidParams() : a(0), b(0), f(0), e(0), e2(0) {}
    
    EllipsoidParams(double a_val, double b_val) 
        : a(a_val), b(b_val), f((a_val - b_val) / a_val),
          e(sqrt(1.0 - (b_val * b_val) / (a_val * a_val))),
          e2(1.0 - (b_val * b_val) / (a_val * a_val)) {}
};

/**
 * @brief 七参数转换模型
 */
struct SevenParams {
    double dx;       // X平移 (米)
    double dy;       // Y平移 (米)
    double dz;       // Z平移 (米)
    double rx;       // X旋转 (秒)
    double ry;       // Y旋转 (秒)
    double rz;       // Z旋转 (秒)
    double scale;    // 尺度因子 (ppm)
    
    SevenParams() : dx(0), dy(0), dz(0), rx(0), ry(0), rz(0), scale(0) {}
    SevenParams(double _dx, double _dy, double _dz, double _rx, double _ry, double _rz, double _scale)
        : dx(_dx), dy(_dy), dz(_dz), rx(_rx), ry(_ry), rz(_rz), scale(_scale) {}
};

/**
 * @brief 四参数转换模型
 */
struct FourParams {
    double dx;       // X平移 (米)
    double dy;       // Y平移 (米)
    double rotation; // 旋转角 (弧度)
    double scale;    // 尺度因子
    
    FourParams() : dx(0), dy(0), rotation(0), scale(1) {}
    FourParams(double _dx, double _dy, double _rotation, double _scale)
        : dx(_dx), dy(_dy), rotation(_rotation), scale(_scale) {}
};

/**
 * @brief 坐标点结构体
 */
struct CoordinatePoint {
    double lon;      // 经度或X坐标
    double lat;      // 纬度或Y坐标
    double height;   // 高程 (米)
    
    CoordinatePoint() : lon(0), lat(0), height(0) {}
    CoordinatePoint(double _lon, double _lat, double _height = 0)
        : lon(_lon), lat(_lat), height(_height) {}
};

/**
 * @brief 坐标转换器类
 */
class CoordinateConverter {
public:
    CoordinateConverter();
    ~CoordinateConverter();
    
    /**
     * @brief 坐标转换主接口
     * @param from 源坐标系字符串
     * @param to 目标坐标系字符串
     * @param srcLon 源经度/X坐标
     * @param srcLat 源纬度/Y坐标
     * @param dstLon 目标经度/X坐标
     * @param dstLat 目标纬度/Y坐标
     * @return 转换是否成功
     */
    bool convert(const QString& from, const QString& to,
                 double srcLon, double srcLat, double& dstLon, double& dstLat);
    
    /**
     * @brief 使用枚举类型的坐标转换接口
     * @param from 源坐标系
     * @param to 目标坐标系
     * @param srcLon 源经度/X坐标
     * @param srcLat 源纬度/Y坐标
     * @param dstLon 目标经度/X坐标
     * @param dstLat 目标纬度/Y坐标
     * @return 转换是否成功
     */
    bool convert(CoordinateSystem from, CoordinateSystem to,
                 double srcLon, double srcLat, double& dstLon, double& dstLat);
    
    /**
     * @brief 带高程的坐标转换
     */
    bool convert(const QString& from, const QString& to,
                 double srcLon, double srcLat, double srcHeight,
                 double& dstLon, double& dstLat, double& dstHeight);
    
    /**
     * @brief 使用枚举类型的带高程坐标转换
     */
    bool convert(CoordinateSystem from, CoordinateSystem to,
                 double srcLon, double srcLat, double srcHeight,
                 double& dstLon, double& dstLat, double& dstHeight);
    
    /**
     * @brief 批量坐标转换
     */
    bool convertBatch(const QString& from, const QString& to,
                      const std::vector<CoordinatePoint>& srcPoints,
                      std::vector<CoordinatePoint>& dstPoints);
    
    /**
     * @brief 设置七参数
     */
    void setSevenParams(const QString& from, const QString& to, const SevenParams& params);
    
    /**
     * @brief 设置四参数
     */
    void setFourParams(const QString& from, const QString& to, const FourParams& params);
    
    /**
     * @brief 设置中央经线
     */
    void setCentralMeridian(double centralMeridian);
    
    /**
     * @brief 获取中央经线
     */
    double getCentralMeridian() const;
    
    /**
     * @brief 获取带号
     */
    int getZoneNumber(double longitude, bool is3Degree = false) const;
    
    /**
     * @brief 获取椭球参数
     */
    EllipsoidParams getEllipsoidParams(CoordinateSystem system) const;
    
    /**
     * @brief 获取转换精度信息
     */
    QString getTransformInfo() const;

private:
    // 内部实现类
    class CoordinateConverterImpl;
    std::unique_ptr<CoordinateConverterImpl> impl;
};

#endif // COORDINATECONVERTER_H