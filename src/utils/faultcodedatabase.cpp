#include "faultcodedatabase.h"

FaultCodeDatabase* FaultCodeDatabase::m_instance = nullptr;

FaultCodeDatabase* FaultCodeDatabase::instance()
{
    if (!m_instance) {
        m_instance = new FaultCodeDatabase();
    }
    return m_instance;
}

FaultCodeDatabase::FaultCodeDatabase(QObject *parent)
    : QObject(parent)
{
    initDatabase();
}

void FaultCodeDatabase::initDatabase()
{
    FaultCodeInfo e0001;
    e0001.code = "E0001";
    e0001.name = "温湿度传感器通信故障";
    e0001.description = "主控MCU无法与温湿度传感器建立通信连接";
    e0001.cause = "1. 传感器排线松动或接触不良\n2. 传感器供电异常\n3. 传感器硬件损坏\n4. I2C通信总线冲突";
    e0001.solution = "1. 检查传感器排线连接是否牢固\n2. 测量传感器供电电压(3.3V±5%)\n3. 更换同型号传感器测试\n4. 检查I2C总线是否有其他设备冲突";
    e0001.severity = "ERROR";
    e0001.affectedDevices = {"A1", "A2", "B1"};
    m_faultCodeMap["E0001"] = e0001;

    FaultCodeInfo e0002;
    e0002.code = "E0002";
    e0002.name = "PM传感器通信故障";
    e0002.description = "激光PM2.5传感器无数据响应";
    e0002.cause = "1. 传感器串口接线错误\n2. 传感器风扇未启动\n3. 传感器激光模块损坏\n4. 串口波特率不匹配";
    e0002.solution = "1. 检查TX/RX接线是否正确\n2. 监听传感器是否有风扇转动声音\n3. 清洁传感器进气口\n4. 确认串口波特率设置为9600";
    e0002.severity = "ERROR";
    e0002.affectedDevices = {"A1", "A2", "B1"};
    m_faultCodeMap["E0002"] = e0002;

    FaultCodeInfo e0003;
    e0003.code = "E0003";
    e0003.name = "CO2传感器校准失败";
    e0003.description = "红外CO2传感器自动校准过程异常";
    e0003.cause = "1. 校准环境CO2浓度过高\n2. 传感器预热时间不足\n3. 传感器光路遮挡\n4. 环境温度超出校准范围";
    e0003.solution = "1. 将设备移至室外新鲜空气环境\n2. 确保传感器预热30分钟以上\n3. 检查传感器进气孔是否有遮挡\n4. 在10-35℃环境下重新校准";
    e0003.severity = "WARNING";
    e0003.affectedDevices = {"A2", "B1"};
    m_faultCodeMap["E0003"] = e0003;

    FaultCodeInfo e0004;
    e0004.code = "E0004";
    e0004.name = "TVOC传感器异常";
    e0004.description = "金属氧化物TVOC传感器输出异常";
    e0004.cause = "1. 传感器老化\n2. 长期暴露在高浓度气体中\n3. 传感器加热丝损坏\n4. 环境湿度过高";
    e0004.solution = "1. 执行传感器基线校准\n2. 在洁净空气中运行24小时恢复\n3. 如仍异常，建议更换传感器\n4. 确保设备工作在合适湿度范围";
    e0004.severity = "WARNING";
    e0004.affectedDevices = {"A2", "B1"};
    m_faultCodeMap["E0004"] = e0004;

    FaultCodeInfo e0005;
    e0005.code = "E0005";
    e0005.name = "内存溢出警告";
    e0005.description = "设备可用内存低于安全阈值";
    e0005.cause = "1. 采样频率设置过高\n2. 数据缓冲区溢出\n3. 内存泄漏\n4. 同时运行任务过多";
    e0005.solution = "1. 降低采样频率\n2. 重启设备释放内存\n3. 检查是否有内存泄漏\n4. 关闭不必要的功能模块";
    e0005.severity = "WARNING";
    e0005.affectedDevices = {"A1", "A2", "B1"};
    m_faultCodeMap["E0005"] = e0005;

    FaultCodeInfo e0006;
    e0006.code = "E0006";
    e0006.name = "RTC时钟电池低";
    e0006.description = "实时时钟备份电池电压偏低";
    e0006.cause = "1. 纽扣电池使用时间过长\n2. 电池接触不良\n3. 环境温度过低";
    e0006.solution = "1. 更换CR2032纽扣电池\n2. 清洁电池触点\n3. 避免在低温环境下使用";
    e0006.severity = "WARNING";
    e0006.affectedDevices = {"A1", "A2", "B1"};
    m_faultCodeMap["E0006"] = e0006;

    FaultCodeInfo e0007;
    e0007.code = "E0007";
    e0007.name = "WiFi连接失败";
    e0007.description = "无法连接到指定WiFi网络";
    e0007.cause = "1. WiFi密码错误\n2. 信号强度不足\n3. 路由器MAC地址过滤\n4. WiFi频道拥堵";
    e0007.solution = "1. 重新输入WiFi密码\n2. 靠近路由器改善信号\n3. 检查路由器MAC白名单\n4. 切换WiFi频道";
    e0007.severity = "ERROR";
    e0007.affectedDevices = {"A2", "B1"};
    m_faultCodeMap["E0007"] = e0007;

    FaultCodeInfo e0008;
    e0008.code = "E0008";
    e0008.name = "服务器连接超时";
    e0008.description = "无法连接到数据上报服务器";
    e0008.cause = "1. 服务器地址或端口错误\n2. 网络防火墙拦截\n3. 服务器维护中\n4. DNS解析失败";
    e0008.solution = "1. 核对服务器地址和端口\n2. 检查网络防火墙设置\n3. 联系服务器管理员\n4. 更换DNS服务器";
    e0008.severity = "ERROR";
    e0008.affectedDevices = {"A2", "B1"};
    m_faultCodeMap["E0008"] = e0008;

    FaultCodeInfo e0009;
    e0009.code = "E0009";
    e0009.name = "固件校验错误";
    e0009.description = "固件升级后CRC校验不通过";
    e0009.cause = "1. 升级过程中断电\n2. 固件文件损坏\n3. Flash存储芯片损坏\n4. 固件版本不兼容";
    e0009.solution = "1. 重新执行固件升级\n2. 重新下载固件文件\n3. 如反复失败，返厂维修\n4. 确认固件与设备型号匹配";
    e0009.severity = "FATAL";
    e0009.affectedDevices = {"A1", "A2", "B1"};
    m_faultCodeMap["E0009"] = e0009;

    FaultCodeInfo e0010;
    e0010.code = "E0010";
    e0010.name = "温度超出量程";
    e0010.description = "测量温度超出传感器额定范围";
    e0010.cause = "1. 环境温度超出-20℃~60℃范围\n2. 传感器被直接暴晒\n3. 靠近发热设备\n4. 传感器漂移";
    e0010.solution = "1. 将设备移至正常温度环境\n2. 避免阳光直射\n3. 远离发热源\n4. 执行温度校准";
    e0010.severity = "WARNING";
    e0010.affectedDevices = {"A1", "A2", "B1"};
    m_faultCodeMap["E0010"] = e0010;

    FaultCodeInfo e0011;
    e0011.code = "E0011";
    e0011.name = "SD卡存储故障";
    e0011.description = "无法写入数据到SD卡";
    e0011.cause = "1. SD卡未插入\n2. SD卡已满\n3. SD卡文件系统损坏\n4. SD卡不兼容";
    e0011.solution = "1. 检查SD卡是否插好\n2. 清理SD卡空间\n3. 格式化SD卡(FAT32)\n4. 使用Class10以上的SD卡";
    e0011.severity = "ERROR";
    e0011.affectedDevices = {"B1"};
    m_faultCodeMap["E0011"] = e0011;

    FaultCodeInfo e0012;
    e0012.code = "E0012";
    e0012.name = "甲醛传感器预热中";
    e0012.description = "电化学甲醛传感器正在预热";
    e0012.cause = "1. 设备刚开机\n2. 传感器需要稳定时间";
    e0012.solution = "1. 请等待5-10分钟预热完成\n2. 预热期间数据仅供参考";
    e0012.severity = "INFO";
    e0012.affectedDevices = {"B1"};
    m_faultCodeMap["E0012"] = e0012;

    FaultCodeInfo w0001;
    w0001.code = "W0001";
    w0001.name = "高温度报警";
    w0001.description = "当前温度超过设定报警阈值";
    w0001.cause = "1. 环境温度确实过高\n2. 报警阈值设置过低";
    w0001.solution = "1. 检查环境降温措施\n2. 调整温度报警阈值";
    w0001.severity = "ALARM";
    w0001.affectedDevices = {"A1", "A2", "B1"};
    m_faultCodeMap["W0001"] = w0001;

    FaultCodeInfo w0002;
    w0002.code = "W0002";
    w0002.name = "高湿度报警";
    w0002.description = "当前湿度超过设定报警阈值";
    w0002.cause = "1. 环境湿度过高\n2. 报警阈值设置过低\n3. 传感器结露";
    w0002.solution = "1. 开启除湿设备\n2. 调整湿度报警阈值\n3. 移至干燥环境";
    w0002.severity = "ALARM";
    w0002.affectedDevices = {"A1", "A2", "B1"};
    m_faultCodeMap["W0002"] = w0002;

    FaultCodeInfo w0003;
    w0003.code = "W0003";
    w0003.name = "PM2.5超标报警";
    w0003.description = "PM2.5浓度超过设定报警阈值";
    w0003.cause = "1. 空气污染严重\n2. 报警阈值设置过低\n3. 传感器需要清洁";
    w0003.solution = "1. 开启空气净化设备\n2. 调整PM2.5报警阈值\n3. 定期清洁传感器进气孔";
    w0003.severity = "ALARM";
    w0003.affectedDevices = {"A1", "A2", "B1"};
    m_faultCodeMap["W0003"] = w0003;
}

QList<FaultCodeInfo> FaultCodeDatabase::getAllFaultCodes() const
{
    return m_faultCodeMap.values();
}

FaultCodeInfo FaultCodeDatabase::getFaultCode(const QString &code) const
{
    return m_faultCodeMap.value(code.toUpper());
}

QList<FaultCodeInfo> FaultCodeDatabase::searchFaultCodes(const QString &keyword) const
{
    QList<FaultCodeInfo> results;
    QString upperKeyword = keyword.toUpper();

    for (auto it = m_faultCodeMap.begin(); it != m_faultCodeMap.end(); ++it) {
        const FaultCodeInfo &info = it.value();
        if (info.code.contains(upperKeyword) ||
            info.name.contains(keyword, Qt::CaseInsensitive) ||
            info.description.contains(keyword, Qt::CaseInsensitive) ||
            info.cause.contains(keyword, Qt::CaseInsensitive) ||
            info.solution.contains(keyword, Qt::CaseInsensitive)) {
            results.append(info);
        }
    }

    return results;
}

QList<FaultCodeInfo> FaultCodeDatabase::getFaultCodesBySeverity(const QString &severity) const
{
    QList<FaultCodeInfo> results;
    QString upperSeverity = severity.toUpper();

    for (auto it = m_faultCodeMap.begin(); it != m_faultCodeMap.end(); ++it) {
        if (it.value().severity.toUpper() == upperSeverity) {
            results.append(it.value());
        }
    }

    return results;
}

QList<FaultCodeInfo> FaultCodeDatabase::getFaultCodesByDevice(const QString &deviceModel) const
{
    QList<FaultCodeInfo> results;

    for (auto it = m_faultCodeMap.begin(); it != m_faultCodeMap.end(); ++it) {
        if (it.value().affectedDevices.contains(deviceModel, Qt::CaseInsensitive)) {
            results.append(it.value());
        }
    }

    return results;
}
