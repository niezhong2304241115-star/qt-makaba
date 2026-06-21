#include "rpmgauge.h"
#include <QPainter>
#include <QtMath>

RpmGauge::RpmGauge(QWidget *parent)
    : QWidget(parent)
    , m_currentValue(0)
    , m_currentTemp(90.0)
{
}

void RpmGauge::setValue(int value)
{
    m_currentValue = value;
    update();
}

void RpmGauge::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int width = this->width();
    int height = this->height();
    int centerX = width / 2;
    int centerY = height / 2;
    int radius = qMin(width, height) / 2 - 20;

    drawBackground(painter, centerX, centerY, radius);
    drawTicks(painter, centerX, centerY, radius);
    drawNeedle(painter, centerX, centerY, radius);
}

void RpmGauge::drawBackground(QPainter &painter, int centerX, int centerY, int radius)
{
    painter.setBrush(QColor(20, 20, 25));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(centerX - radius, centerY - radius, radius * 2, radius * 2);

    QLinearGradient silverGrad(centerX - radius, centerY - radius, centerX + radius, centerY + radius);
    silverGrad.setColorAt(0, QColor(160, 160, 160));
    silverGrad.setColorAt(0.5, QColor(220, 220, 220));
    silverGrad.setColorAt(1, QColor(160, 160, 160));
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(silverGrad, 2));
    painter.drawEllipse(centerX - radius, centerY - radius, radius * 2, radius * 2);

    painter.setPen(QPen(QColor(60, 60, 60), 1));
    painter.drawEllipse(centerX - radius + 6, centerY - radius + 6,
                       (radius - 6) * 2, (radius - 6) * 2);

    painter.setBrush(QColor(12, 12, 15));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(centerX - radius + 12, centerY - radius + 12,
                       (radius - 12) * 2, (radius - 12) * 2);
}

void RpmGauge::drawTicks(QPainter &painter, int centerX, int centerY, int radius)
{
    const int startAngle = 225;
    const int totalAngle = 270;
    const int maxRpm = 8000;

    for (int i = 0; i <= 8; ++i) {
        int rpm = i * 1000;
        double angleDeg = startAngle + (static_cast<double>(rpm) / maxRpm) * totalAngle;

        bool isHighRpm = (rpm >= 6000);
        // 需求: 常规刻度绿色, 高速区(≥6000)红色
        QColor tickColor = isHighRpm ? QColor(255, 60, 60) : QColor(0x00, 0xff, 0xaa);

        double angleRad = (angleDeg - 90) * M_PI / 180.0;
        int innerR = radius - 18;
        int outerR = radius - 4;

        int x1 = centerX + innerR * cos(angleRad);
        int y1 = centerY + innerR * sin(angleRad);
        int x2 = centerX + outerR * cos(angleRad);
        int y2 = centerY + outerR * sin(angleRad);

        painter.setPen(QPen(tickColor, isHighRpm ? 3 : 2));
        painter.drawLine(x1, y1, x2, y2);

        int textR = radius - 32;
        int tx = centerX + textR * cos(angleRad);
        int ty = centerY + textR * sin(angleRad);

        painter.setPen(tickColor);
        QFont font = painter.font();
        font.setPixelSize(14);
        font.setBold(true);
        painter.setFont(font);

        QString text = QString::number(rpm / 1000);
        QRect textRect(tx - 15, ty - 8, 30, 16);
        painter.drawText(textRect, Qt::AlignCenter, text);
    }

    painter.setPen(QPen(QColor(255, 60, 60), 4));
    int redStart = 180 + (6000.0 / maxRpm) * totalAngle;
    int redSpan = (2000.0 / maxRpm) * totalAngle;
    painter.drawArc(centerX - radius + 2, centerY - radius + 2,
                    (radius - 2) * 2, (radius - 2) * 2,
                    redStart * 16, -redSpan * 16);

    painter.setPen(QColor(150, 150, 150));
    QFont unitFont;
    unitFont.setPixelSize(10);
    painter.setFont(unitFont);
    painter.drawText(QRect(centerX - 45, centerY + radius - 50, 90, 16), Qt::AlignCenter, "x1000r/min");
}

void RpmGauge::drawNeedle(QPainter &painter, int centerX, int centerY, int radius)
{
    double rpm = qBound(0.0, (double)m_currentValue, 8000.0);
    double angleDeg = 225 + (rpm / 8000.0) * 270;
    double angleRad = (angleDeg - 90) * M_PI / 180.0;

    int needleLen = radius - 22;
    int nx = centerX + needleLen * cos(angleRad);
    int ny = centerY + needleLen * sin(angleRad);

    QPainterPath shadowPath;
    double perpAngle = angleRad + M_PI / 2;
    int sw = 4;
    shadowPath.moveTo(centerX + 2 + sw * cos(perpAngle), centerY + 2 + sw * sin(perpAngle));
    shadowPath.lineTo(nx + 2, ny + 2);
    shadowPath.lineTo(centerX + 2 - sw * cos(perpAngle), centerY + 2 - sw * sin(perpAngle));
    shadowPath.closeSubpath();
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 0, 0, 80));
    painter.drawPath(shadowPath);

    QPainterPath path;
    int w = 3;
    path.moveTo(centerX + w * cos(perpAngle), centerY + w * sin(perpAngle));
    path.lineTo(nx, ny);
    path.lineTo(centerX - w * cos(perpAngle), centerY - w * sin(perpAngle));
    path.closeSubpath();

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(230, 230, 230));
    painter.drawPath(path);

    painter.setBrush(QColor(35, 35, 40));
    painter.setPen(QPen(QColor(120, 120, 120), 2));
    painter.drawEllipse(centerX - 16, centerY - 16, 32, 32);

    painter.setBrush(QColor(55, 55, 60));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(centerX - 7, centerY - 7, 14, 14);
}
