#include "warninglights.h"
#include <QPainter>
#include <QtMath>

WarningLights::WarningLights(QWidget *parent)
    : QWidget(parent)
{
    // 需求: 8个报警灯, 索引0~7
    for (int i = 0; i < 8; ++i) {
        m_lightStates.insert(i, false);
        m_isFault.insert(i, false);
    }

    // 按需求加载8张图标
    // 索引: 0=ENG(speed.png), 1=OIL(oil.png), 2=BAT(battery_fault.png),
    //       3=TEMP(temp.jpg), 4=FUEL(fuel.jpeg), 5=BRAKE(brake.png),
    //       6=AIR(air bag.png), 7=ABS(abs.png)
    m_icons[0] = removeWhiteBg(QPixmap(":/images/speed.png"));
    m_icons[1] = removeWhiteBg(QPixmap(":/images/oil.png"));
    m_icons[2] = removeWhiteBg(QPixmap(":/images/battery_fault.png"));
    m_icons[3] = removeWhiteBg(QPixmap(":/images/temp.jpg"));
    m_icons[4] = removeWhiteBg(QPixmap(":/images/fuel.jpeg"));
    m_icons[5] = removeWhiteBg(QPixmap(":/images/brake.png"));
    m_icons[6] = removeWhiteBg(QPixmap(":/images/air bag.png"));
    m_icons[7] = removeWhiteBg(QPixmap(":/images/abs.png"));

    // 标签文字
    m_labels[0] = "ENG";
    m_labels[1] = "OIL";
    m_labels[2] = "BAT";
    m_labels[3] = "TEMP";
    m_labels[4] = "FUEL";
    m_labels[5] = "BRAKE";
    m_labels[6] = "AIR";
    m_labels[7] = "ABS";
}

// 去除图片白色背景，透明化
QPixmap WarningLights::removeWhiteBg(const QPixmap &src)
{
    if (src.isNull()) return src;
    QImage img = src.toImage().convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < img.height(); y++) {
        for (int x = 0; x < img.width(); x++) {
            QRgb pixel = img.pixel(x, y);
            int gray = qGray(pixel);
            // 纯白区域完全透明
            if (gray > 250) {
                img.setPixel(x, y, qRgba(0, 0, 0, 0));
            }
        }
    }
    return QPixmap::fromImage(img);
}

void WarningLights::setLightState(int index, bool on)
{
    if (index >= 0 && index < 8) {
        m_lightStates.insert(index, on);
        update();
    }
}

void WarningLights::setFaultState(int index, bool fault)
{
    if (index >= 0 && index < 8) {
        m_isFault.insert(index, fault);
        update();
    }
}

bool WarningLights::lightState(int index) const
{
    return m_lightStates.value(index, false);
}

void WarningLights::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int w = width();
    int h = height();
    int count = 8;
    int iconSize = 32;   // 图标绘制尺寸
    int labelHeight = 14; // 标签文字高度

    // 均分横向间距
    int totalWidth = count * iconSize;
    int spacing = qMax(6, (w - totalWidth) / (count + 1));

    for (int i = 0; i < count; i++) {
        int drawX = spacing + i * (iconSize + spacing);
        int drawY = (h - iconSize - labelHeight) / 2;

        bool active = m_lightStates.value(i, false);
        bool fault = m_isFault.value(i, false);
        QPixmap srcIcon = m_icons[i];

        if (srcIcon.isNull()) {
            // 图片不存在时绘制占位圆
            int cx = drawX + iconSize / 2;
            int cy = drawY + iconSize / 2;
            int r = iconSize / 2 - 2;

            if (fault) {
                painter.setBrush(QColor(255, 40, 40));
                painter.setPen(QPen(QColor(200, 0, 0), 2));
            } else if (active) {
                painter.setBrush(QColor(60, 200, 60));
                painter.setPen(QPen(QColor(0, 150, 0), 2));
            } else {
                painter.setBrush(QColor(60, 60, 60));
                painter.setPen(QPen(QColor(80, 80, 80), 1));
            }
            painter.setOpacity(active ? 1.0 : 0.3);
            painter.drawEllipse(QPoint(cx, cy), r, r);

            // 标签文字
            painter.setOpacity(1.0);
            painter.setPen(fault ? QColor(255, 60, 60)
                                 : (active ? QColor(180, 180, 180) : QColor(80, 80, 80)));
            QFont labelFont("Microsoft YaHei", 8);
            painter.setFont(labelFont);
            QRect labelRect(drawX, drawY + iconSize + 2, iconSize, labelHeight);
            painter.drawText(labelRect, Qt::AlignCenter, m_labels[i]);
            continue;
        }

        QPixmap drawIcon = srcIcon.scaled(iconSize, iconSize,
                                          Qt::KeepAspectRatio,
                                          Qt::SmoothTransformation);

        // 透明度: 故障全亮, 正常点亮中高透明度, 熄灭大幅透明
        if (fault) {
            painter.setOpacity(1.0);
        } else if (active) {
            painter.setOpacity(0.85);
        } else {
            painter.setOpacity(0.25);
        }

        painter.drawPixmap(drawX, drawY, drawIcon);

        // 标签文字
        painter.setOpacity(1.0);
        painter.setPen(fault ? QColor(255, 60, 60)
                             : (active ? QColor(180, 180, 180) : QColor(80, 80, 80)));
        QFont labelFont("Microsoft YaHei", 8);
        painter.setFont(labelFont);
        QRect labelRect(drawX, drawY + iconSize + 2, iconSize, labelHeight);
        painter.drawText(labelRect, Qt::AlignCenter, m_labels[i]);
    }
}
