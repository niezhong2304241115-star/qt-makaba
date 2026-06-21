#include "tempgauge.h"
#include <QPainter>
#include <QtMath>
#include <QDebug>

TempGauge::TempGauge(QWidget *parent)
    : QWidget(parent)
    , m_currentValue(90.0)
{
    m_icon = QPixmap(":/images/temp.jpg");
}

void TempGauge::setValue(double value)
{
    m_currentValue = value;
    update();
}

// 图片转灰色，并将白色背景变为透明
QPixmap TempGauge::convertToGray(const QPixmap &src)
{
    if (src.isNull()) return QPixmap();

    QImage image = src.toImage().convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            QRgb pixel = image.pixel(x, y);
            int gray = qGray(pixel);
            int alpha = qAlpha(pixel);


            if (gray > 240 && alpha > 240) {
                image.setPixel(x, y, qRgba(0, 0, 0, 0)); // 完全透明
            } else {
                image.setPixel(x, y, qRgba(gray, gray, gray, alpha));
            }
        }
    }
    return QPixmap::fromImage(image);
}

void TempGauge::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int width = this->width();
    int height = this->height();
    int centerX = width / 2;
    int centerY = height / 2;
    // 整体表盘放大：留白从8改为3
    int radius = qMin(width, height) / 2 - 3;

    // 背景圆
    painter.setBrush(QColor(25, 25, 30));
    painter.setPen(QPen(QColor(100, 100, 100), 2));
    painter.drawEllipse(centerX - radius, centerY - radius, radius * 2, radius * 2);

    // 内圈 微调偏移
    painter.setPen(QPen(QColor(60, 60, 60), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(centerX - radius + 8, centerY - radius + 8,
                       (radius - 8) * 2, (radius - 8) * 2);

    // 刻度弧 微调偏移
    painter.setPen(QPen(QColor(120, 120, 120), 2));
    painter.drawArc(centerX - radius + 12, centerY - radius + 12,
                    (radius - 12) * 2, (radius - 12) * 2,
                    135 * 16, 90 * 16);

    // 温度弧
    double tempRatio = qBound(0.0, (m_currentValue - 40.0) / 80.0, 1.0);
    int tempAngle = (int)(tempRatio * 90);
    QColor tempColor = (m_currentValue > 95) ? QColor(255, 60, 60) : QColor(200, 200, 200);
    painter.setPen(QPen(tempColor, 3));
    painter.drawArc(centerX - radius + 12, centerY - radius + 12,
                    (radius - 12) * 2, (radius - 12) * 2,
                    135 * 16, -tempAngle * 16);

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

    // C 和 H 标记 字号放大
    painter.setPen(QColor(180, 180, 180));
    QFont font = painter.font();
    font.setPixelSize(12);
    font.setBold(true);
    painter.setFont(font);

    double cAngle = 135 * M_PI / 180.0;
    int cR = radius - 5;
    int cx = centerX + cR * cos(cAngle);
    int cy = centerY + cR * sin(cAngle);
    painter.drawText(cx - 6, cy + 4, "C");

    double hAngle = 45 * M_PI / 180.0;
    int hR = radius - 5;
    int hx = centerX + hR * cos(hAngle);
    int hy = centerY + hR * sin(hAngle);
    painter.drawText(hx - 6, hy + 4, "H");

    // 指针 长度适配放大表盘
    double angleDeg = 225 - tempRatio * 90;
    //qDebug() << angleDeg;
    double angleRad = (angleDeg - 90) * M_PI / 180.0;
    int needleLen = radius - 16;
    int nx = centerX + needleLen * cos(angleRad);
    int ny = centerY + needleLen * sin(angleRad);

    painter.setPen(QPen(tempColor, 2));
    painter.drawLine(centerX, centerY, nx, ny);

    // 中心圆
    painter.setBrush(QColor(35, 35, 40));
    painter.setPen(QPen(QColor(100, 100, 100), 1));
    painter.drawEllipse(centerX - 16, centerY - 16, 32, 32);

    // 图标尺寸24→36 放大
    if (!m_icon.isNull()) {
        QPixmap grayIcon = convertToGray(m_icon).scaled(36, 36, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        int iconX = centerX - grayIcon.width() / 2;
        int iconY = centerY - grayIcon.height() / 2;
        painter.drawPixmap(iconX, iconY, grayIcon);
    }
}
