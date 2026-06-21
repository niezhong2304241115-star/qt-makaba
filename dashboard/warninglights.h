#ifndef WARNINGLIGHTS_H
#define WARNINGLIGHTS_H

#include <QWidget>
#include <QMap>
#include <QPixmap>

class WarningLights : public QWidget
{
    Q_OBJECT
public:
    // 需求: 8个报警灯索引
    enum WarningType {
        Warning_Engine  = 0,  // ENG 超速报警
        Warning_Oil     = 1,  // OIL 机油
        Warning_Battery = 2,  // BAT 电瓶
        Warning_Temp    = 3,  // TEMP 水温
        Warning_Fuel    = 4,  // FUEL 油量
        Warning_Brake   = 5,  // BRAKE 刹车
        Warning_Airbag  = 6,  // AIR 安全气囊
        Warning_ABS     = 7   // ABS
    };

    explicit WarningLights(QWidget *parent = 0);

    // 控制单个灯点亮/熄灭
    void setLightState(int index, bool on);
    // 控制故障报警状态（红色高亮）
    void setFaultState(int index, bool fault);
    bool lightState(int index) const;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    // 去除白色背景工具函数
    QPixmap removeWhiteBg(const QPixmap &src);

    QMap<int, bool> m_lightStates;
    QMap<int, bool> m_isFault;

    // 8张图标原图
    QPixmap m_icons[8];

    // 8个灯标签
    QString m_labels[8];
};

#endif // WARNINGLIGHTS_H
