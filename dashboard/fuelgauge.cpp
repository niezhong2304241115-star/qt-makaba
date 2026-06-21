#include "fuelgauge.h"
#include <QPainter>
#include <QtMath>

FuelGauge::FuelGauge(QWidget *parent)
    : QWidget(parent)
    , m_currentValue(60.0)
{
    m_icon = QPixmap(":/images/fuel.jpeg");
}

void FuelGauge::setValue(double value)
{
    m_currentValue = value;
    update();
}

// 图片转灰色
QPixmap FuelGauge::convertToGray(const QPixmap &src)
{
    if (src.isNull()) return QPixmap();

    QImage image = src.toImage().convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            QRgb pixel = image.pixel(x, y);
            int gray = qGray(pixel);
            int alpha = qAlpha(pixel);

            // 新增：灰度接近纯白，直接设置完全透明，消除白色方块
            if (gray > 240)
            {
                image.setPixel(x, y, qRgba(0, 0, 0, 0));
            }
            else
            {
                // 普通像素转灰色，保留原有透明度
                image.setPixel(x, y, qRgba(gray, gray, gray, alpha));
            }
        }
    }
    return QPixmap::fromImage(image);
}

void FuelGauge::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int width = this->width();
    int height = this->height();
    int centerX = width / 2;
    int centerY = height / 2;

    int radius = qMin(width, height) / 2 - 3;

    // 背景圆
    painter.setBrush(QColor(25, 25, 30));
    painter.setPen(QPen(QColor(100, 100, 100), 2));
    painter.drawEllipse(centerX - radius, centerY - radius, radius * 2, radius * 2);

    // 内圈 微调偏移适配放大表盘
    painter.setPen(QPen(QColor(60, 60, 60), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(centerX - radius + 8, centerY - radius + 8,
                       (radius - 8) * 2, (radius - 8) * 2);

    // 刻度弧 同步偏移
    painter.setPen(QPen(QColor(120, 120, 120), 2));
    painter.drawArc(centerX - radius + 12, centerY - radius + 12,
                    (radius - 12) * 2, (radius - 12) * 2,
                    135 * 16, 90 * 16);

    // 油量弧
    double fuelRatio = qBound(0.0, m_currentValue, 60.0) / 60.0;
    int fuelAngle = (int)(fuelRatio * 90);
    QColor fuelColor = (m_currentValue < 15) ? QColor(255, 60, 60) : QColor(200, 200, 200);
    painter.setPen(QPen(fuelColor, 3));
    painter.drawArc(centerX - radius + 12, centerY - radius + 12,
                    (radius - 12) * 2, (radius - 12) * 2,
                    135 * 16, -fuelAngle * 16);

    // 刻度线
    for (int i = 0; i <= 4; ++i) {
        double angleDeg = 135 + i * 22.5;
        double angleRad = (angleDeg - 90) * M_PI / 180.0;
        int r1 = radius - 10;
        int r2 = radius - 18;

        int x1 = centerX + r1 * cos(angleRad);
        int y1 = centerY + r1 * sin(angleRad);
        int x2 = centerX + r2 * cos(angleRad);
        int y2 = centerY + r2 * sin(angleRad);

        painter.setPen(QPen(QColor(150, 150, 150), 1));
        painter.drawLine(x1, y1, x2, y2);
    }

    // E 和 F 标记 字号放大
    painter.setPen(QColor(180, 180, 180));
    QFont font = painter.font();
    font.setPixelSize(12);
    font.setBold(true);
    painter.setFont(font);

    double eAngle = 135 * M_PI / 180.0;
    int eR = radius - 5;
    int ex = centerX + eR * cos(eAngle);
    int ey = centerY + eR * sin(eAngle);
    painter.drawText(ex - 6, ey + 4, "E");

    double fAngle = 45 * M_PI / 180.0;
    int fR = radius - 5;
    int fx = centerX + fR * cos(fAngle);
    int fy = centerY + fR * sin(fAngle);
    painter.drawText(fx - 6, fy + 4, "F");

    // 指针 长度适配放大表盘
    double angleDeg = 45 + fuelRatio * 90;
    double angleRad = (angleDeg - 90) * M_PI / 180.0;
    int needleLen = radius - 16;
    int nx = centerX + needleLen * cos(angleRad);
    int ny = centerY + needleLen * sin(angleRad);

    painter.setPen(QPen(fuelColor, 2));
    painter.drawLine(centerX, centerY, nx, ny);

    // 中心圆
    painter.setBrush(QColor(35, 35, 40));
    painter.setPen(QPen(QColor(100, 100, 100), 1));
    painter.drawEllipse(centerX - 16, centerY - 16, 32, 32);

    // 图标尺寸 24 → 36 放大
    if (!m_icon.isNull()) {
        QPixmap grayIcon = convertToGray(m_icon).scaled(36, 36, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        int iconX = centerX - grayIcon.width() / 2;
        int iconY = centerY - grayIcon.height() / 2;
        painter.drawPixmap(iconX, iconY, grayIcon);
    }
}
