// coordinateconversionrouter.h
#ifndef COORDINATECONVERSIONROUTER_H
#define COORDINATECONVERSIONROUTER_H

#include <vector>
#include <string>
#include <map>
#include <functional>
#include <QMap>
// #include <./GeographicLib/TransverseMercator.hpp>


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifndef M_PI_2
#define M_PI_2 1.57079632679489661923
#endif

#ifndef M_PI_4
#define M_PI_4 0.78539816339744830962
#endif

/**
 * @brief 坐标转换路由类
 *
 * 提供各种坐标系之间的转换功能，支持自动路径查找和转换
 * 使用单例模式，所有方法均为静态方法
 */
class CoordinateConversionRouter
{
public:
    using ConversionHandler = std::function<void(double, double, double&, double&)>;

    QMap<QString, ConversionHandler> conversionMap;

    /**
     * @brief 构造函数
     */
    CoordinateConversionRouter(){
        setupConversionMap();
    }


    /**
     * @brief 坐标系类型枚举
     */
    enum CoordSystem {
        WGS84,          ///< WGS-84坐标系，GPS设备使用的国际标准坐标系
        CGCS2000,       ///< 国家2000坐标系，中国现行国家标准坐标系
        GCJ02,          ///< 火星坐标系，高德、腾讯等中国地图服务使用的加密坐标系
        BD09,           ///< 百度坐标系，百度地图使用的加密坐标系
        BJ54,           ///< 北京54坐标系，中国早期使用的坐标系
        XIAN80,         ///< 西安80坐标系，中国过渡期使用的坐标系
        WEB_MERCATOR    ///< Web墨卡托投影，网络地图常用的投影坐标系
    };

    /**
     * @brief 检查两个坐标系是否可以直接转换
     *
     * @param from 源坐标系
     * @param to 目标坐标系
     * @return true 可以直接转换
     * @return false 需要间接转换或无法转换
     */
    static bool canConvertDirectly(CoordSystem from, CoordSystem to);

    /**
     * @brief 查找坐标系转换的最短路径
     *
     * 当两个坐标系不能直接转换时，自动查找需要经过的中间坐标系路径
     * 例如：WGS84 -> GCJ02 -> BD09
     *
     * @param from 源坐标系
     * @param to 目标坐标系
     * @return std::vector<CoordSystem> 转换路径序列，空向量表示无法转换
     */
    static std::vector<CoordSystem> findConversionPath(CoordSystem from, CoordSystem to);

    /**
     * @brief 执行坐标转换
     *
     * 自动查找转换路径并执行多步坐标转换，返回最终结果
     *
     * @param srcLon 源经度
     * @param srcLat 源纬度
     * @param from 源坐标系
     * @param dstLon 输出参数，转换后的经度
     * @param dstLat 输出参数，转换后的纬度
     * @param to 目标坐标系
     * @throw std::runtime_error 当无法找到转换路径时抛出异常
     */
    static void convert(double srcLon, double srcLat, CoordSystem from,
                        double &dstLon, double &dstLat, CoordSystem to);



    bool convert(const QString& from, const QString& to,
                 double srcLon, double srcLat, double& dstLon, double& dstLat) {
        QString key = from + "|" + to;
        if (conversionMap.contains(key)) {
            conversionMap[key](srcLon, srcLat, dstLon, dstLat);
            return true;
        }
        return false;
    }
private:
    /**
     * @brief 执行单个坐标系对之间的转换
     *
     * 实现具体的坐标转换算法，只处理直接可转换的坐标系对
     *
     * @param srcLon 源经度
     * @param srcLat 源纬度
     * @param from 源坐标系
     * @param dstLon 输出参数，转换后的经度
     * @param dstLat 输出参数，转换后的纬度
     * @param to 目标坐标系
     * @throw std::runtime_error 当转换不被支持时抛出异常
     */
    static void performSingleConversion(double srcLon, double srcLat, CoordSystem from,
                                        double &dstLon, double &dstLat, CoordSystem to);

    /**
     * @brief WGS84坐标系转火星坐标系(GCJ-02)
     *
     * 实现国家测绘局的坐标加密算法，通常称为"火星坐标系"
     *
     * @param wgsLon WGS84经度
     * @param wgsLat WGS84纬度
     * @param gcjLon 输出参数，GCJ-02经度
     * @param gcjLat 输出参数，GCJ-02纬度
     */
    static void wgs84ToGcj02(double wgsLon, double wgsLat, double &gcjLon, double &gcjLat);

    /**
     * @brief 火星坐标系(GCJ-02)转WGS84坐标系
     *
     * 火星坐标系的解密算法，将加密坐标还原为原始GPS坐标
     *
     * @param gcjLon GCJ-02经度
     * @param gcjLat GCJ-02纬度
     * @param wgsLon 输出参数，WGS84经度
     * @param wgsLat 输出参数，WGS84纬度
     */
    static void gcj02ToWgs84(double gcjLon, double gcjLat, double &wgsLon, double &wgsLat);

    /**
     * @brief 火星坐标系(GCJ-02)转百度坐标系(BD-09)
     *
     * 百度地图在火星坐标系基础上的二次加密算法
     *
     * @param gcjLon GCJ-02经度
     * @param gcjLat GCJ-02纬度
     * @param bdLon 输出参数，BD-09经度
     * @param bdLat 输出参数，BD-09纬度
     */
    static void gcj02ToBd09(double gcjLon, double gcjLat, double &bdLon, double &bdLat);

    /**
     * @brief 百度坐标系(BD-09)转火星坐标系(GCJ-02)
     *
     * 百度坐标系的解密算法，还原为火星坐标系
     *
     * @param bdLon BD-09经度
     * @param bdLat BD-09纬度
     * @param gcjLon 输出参数，GCJ-02经度
     * @param gcjLat 输出参数，GCJ-02纬度
     */
    static void bd09ToGcj02(double bdLon, double bdLat, double &gcjLon, double &gcjLat);

    /**
     * @brief WGS84坐标系转Web墨卡托投影
     *
     * 将经纬度坐标转换为Web地图常用的墨卡托投影坐标
     *
     * @param lon WGS84经度
     * @param lat WGS84纬度
     * @param x 输出参数，墨卡托投影X坐标
     * @param y 输出参数，墨卡托投影Y坐标
     */
    static void wgs84ToWebMercator(double lon, double lat, double &x, double &y);

    /**
     * @brief Web墨卡托投影转WGS84坐标系
     *
     * 将墨卡托投影坐标还原为经纬度坐标
     *
     * @param x 墨卡托投影X坐标
     * @param y 墨卡托投影Y坐标
     * @param lon 输出参数，WGS84经度
     * @param lat 输出参数，WGS84纬度
     */
    static void webMercatorToWgs84(double x, double y, double &lon, double &lat);

    /**
     * @brief WGS84坐标系转北京54坐标系
     *
     * 注意：此转换需要精确的七参数，此处为近似实现
     * 实际应用中应根据具体地区使用精确参数
     *
     * @param wgsLon WGS84经度
     * @param wgsLat WGS84纬度
     * @param bj54Lon 输出参数，北京54经度
     * @param bj54Lat 输出参数，北京54纬度
     */
    static void wgs84ToBj54(double wgsLon, double wgsLat, double &bj54Lon, double &bj54Lat);

    /**
     * @brief 北京54坐标系转WGS84坐标系
     *
     * 北京54坐标系的逆向转换
     *
     * @param bj54Lon 北京54经度
     * @param bj54Lat 北京54纬度
     * @param wgsLon 输出参数，WGS84经度
     * @param wgsLat 输出参数，WGS84纬度
     */
    static void bj54ToWgs84(double bj54Lon, double bj54Lat, double &wgsLon, double &wgsLat);

    /**
     * @brief 判断坐标是否在中国境外
     *
     * 用于确定是否需要应用中国的坐标加密算法
     * 境外坐标不进行加密转换
     *
     * @param lon 经度
     * @param lat 纬度
     * @return true 坐标在中国境外
     * @return false 坐标在中国境内
     */
    static bool outOfChina(double lon, double lat);

    /**
     * @brief 纬度转换计算辅助函数
     *
     * 火星坐标系加密算法中的纬度转换计算
     *
     * @param x 经度偏移量
     * @param y 纬度偏移量
     * @return double 纬度转换值
     */
    static double transformLat(double x, double y);

    /**
     * @brief 经度转换计算辅助函数
     *
     * 火星坐标系加密算法中的经度转换计算
     *
     * @param x 经度偏移量
     * @param y 纬度偏移量
     * @return double 经度转换值
     */
    static double transformLon(double x, double y);

    /**
     * @brief 使用BFS算法查找最短转换路径
     *
     * 在坐标系转换图中查找从起点到终点的最短路径
     *
     * @param graph 坐标系转换图
     * @param start 起始坐标系
     * @param end 目标坐标系
     * @return std::vector<CoordSystem> 最短路径序列
     */
    static std::vector<CoordSystem> findShortestPath(
        const std::map<CoordSystem, std::vector<CoordSystem>> &graph,
        CoordSystem start, CoordSystem end);

    /**
     * @brief 坐标系枚举值转字符串
     *
     * 用于调试和错误信息显示
     *
     * @param system 坐标系枚举值
     * @return std::string 坐标系名称字符串
     */
    static std::string systemToString(CoordSystem system);

    void setupConversionMap() {
        // 相同坐标系
        conversionMap["WGS-84|WGS-84"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WGS84,dlon,dlat,CoordSystem::WGS84);
        };

        conversionMap["CGCS2000|CGCS2000"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::CGCS2000,dlon,dlat,CoordSystem::CGCS2000);
        };

        conversionMap["GCJ-02|GCJ-02"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::GCJ02,dlon,dlat,CoordSystem::GCJ02);
        };

        conversionMap["BD-09|BD-09"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BD09,dlon,dlat,CoordSystem::BD09);
        };

        conversionMap["北京54|北京54"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BJ54,dlon,dlat,CoordSystem::BJ54);
        };

        conversionMap["西安80|西安80"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::XIAN80,dlon,dlat,CoordSystem::XIAN80);
        };

        conversionMap["Mercator|Mercator"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WEB_MERCATOR,dlon,dlat,CoordSystem::WEB_MERCATOR);
        };

        // WGS-84 转换
        conversionMap["WGS-84|CGCS2000"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WGS84,dlon,dlat,CoordSystem::CGCS2000);
        };

        conversionMap["WGS-84|GCJ-02"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WGS84,dlon,dlat,CoordSystem::GCJ02);
        };

        conversionMap["WGS-84|BD-09"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WGS84,dlon,dlat,CoordSystem::BD09);
        };

        conversionMap["WGS-84|北京54"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WGS84,dlon,dlat,CoordSystem::BJ54);
        };

        conversionMap["WGS-84|西安80"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WGS84,dlon,dlat,CoordSystem::XIAN80);
        };

        conversionMap["WGS-84|Mercator"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WGS84,dlon,dlat,CoordSystem::WEB_MERCATOR);
        };

        // CGCS2000转换
        conversionMap["CGCS2000|WGS-84"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::CGCS2000,dlon,dlat,CoordSystem::WGS84);
        };

        conversionMap["CGCS2000|GCJ-02"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::CGCS2000,dlon,dlat,CoordSystem::GCJ02);
        };

        conversionMap["CGCS2000|BD-09"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::CGCS2000,dlon,dlat,CoordSystem::BD09);
        };

        conversionMap["CGCS2000|北京54"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::CGCS2000,dlon,dlat,CoordSystem::BJ54);
        };

        conversionMap["CGCS2000|西安80"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::CGCS2000,dlon,dlat,CoordSystem::XIAN80);
        };

        conversionMap["CGCS2000|Mercator"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::CGCS2000,dlon,dlat,CoordSystem::WEB_MERCATOR);
        };

        // GCJ-02转换
        conversionMap["GCJ-02|WGS-84"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::GCJ02,dlon,dlat,CoordSystem::WGS84);
        };

        conversionMap["GCJ-02|CGCS2000"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::GCJ02,dlon,dlat,CoordSystem::CGCS2000);
        };

        conversionMap["GCJ-02|BD-09"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::GCJ02,dlon,dlat,CoordSystem::BD09);
        };

        conversionMap["GCJ-02|北京54"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::GCJ02,dlon,dlat,CoordSystem::BJ54);
        };

        conversionMap["GCJ-02|西安80"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::GCJ02,dlon,dlat,CoordSystem::XIAN80);
        };

        conversionMap["GCJ-02|Mercator"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::GCJ02,dlon,dlat,CoordSystem::WEB_MERCATOR);
        };

        // BD09转换
        conversionMap["BD-09|WGS-84"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BD09,dlon,dlat,CoordSystem::WGS84);
        };

        conversionMap["BD-09|CGCS2000"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BD09,dlon,dlat,CoordSystem::CGCS2000);
        };

        conversionMap["BD-09|GCJ-02"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BD09,dlon,dlat,CoordSystem::GCJ02);
        };

        conversionMap["BD-09|北京54"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BD09,dlon,dlat,CoordSystem::BJ54);
        };

        conversionMap["BD-09|西安80"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BD09,dlon,dlat,CoordSystem::XIAN80);
        };

        conversionMap["BD-09|Mercator"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BD09,dlon,dlat,CoordSystem::WEB_MERCATOR);
        };

        // 北京54转换
        conversionMap["北京54|WGS-84"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BJ54,dlon,dlat,CoordSystem::WGS84);
        };

        conversionMap["北京54|CGCS2000"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BJ54,dlon,dlat,CoordSystem::CGCS2000);
        };

        conversionMap["北京54|GCJ-02"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BJ54,dlon,dlat,CoordSystem::GCJ02);
        };

        conversionMap["北京54|BD-09"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BJ54,dlon,dlat,CoordSystem::BD09);
        };

        conversionMap["北京54|西安80"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BJ54,dlon,dlat,CoordSystem::XIAN80);
        };

        conversionMap["北京54|Mercator"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::BJ54,dlon,dlat,CoordSystem::WEB_MERCATOR);
        };

        // 西安80转换
        conversionMap["西安80|WGS-84"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::XIAN80,dlon,dlat,CoordSystem::WGS84);
        };

        conversionMap["西安80|CGCS2000"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::XIAN80,dlon,dlat,CoordSystem::CGCS2000);
        };

        conversionMap["西安80|GCJ-02"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::XIAN80,dlon,dlat,CoordSystem::GCJ02);
        };

        conversionMap["西安80|BD-09"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::XIAN80,dlon,dlat,CoordSystem::BD09);
        };

        conversionMap["西安80|北京54"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::XIAN80,dlon,dlat,CoordSystem::BJ54);
        };

        conversionMap["西安80|Mercator"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::XIAN80,dlon,dlat,CoordSystem::WEB_MERCATOR);
        };

        // Mercator转换
        conversionMap["Mercator|WGS-84"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WEB_MERCATOR,dlon,dlat,CoordSystem::WGS84);
        };

        conversionMap["Mercator|CGCS2000"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WEB_MERCATOR,dlon,dlat,CoordSystem::CGCS2000);
        };

        conversionMap["Mercator|GCJ-02"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WEB_MERCATOR,dlon,dlat,CoordSystem::GCJ02);
        };

        conversionMap["Mercator|BD-09"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WEB_MERCATOR,dlon,dlat,CoordSystem::BD09);
        };

        conversionMap["Mercator|北京54"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WEB_MERCATOR,dlon,dlat,CoordSystem::BJ54);
        };

        conversionMap["Mercator|西安80"] = [](double slon, double slat, double& dlon, double& dlat) {
            convert(slon,slat,CoordSystem::WEB_MERCATOR,dlon,dlat,CoordSystem::XIAN80);
        };
    }
};

#endif // COORDINATECONVERSIONROUTER_H
