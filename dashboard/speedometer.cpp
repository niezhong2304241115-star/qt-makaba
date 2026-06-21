#include "speedometer.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

Speedometer::Speedometer(QWidget *parent)
    : QWidget(parent)
    , m_currentValue(0)
    , m_targetValue(0)
{
    m_animationTimer = new QTimer(this);
    m_animationTimer->setInterval(50);
    connect(m_animationTimer, SIGNAL(timeout()), this, SLOT(update()));
    m_animationTimer->start();
}

void Speedometer::setValue(double value)
{
    m_targetValue = value;
}

void Speedometer::paintEvent(QPaintEvent *event)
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

void Speedometer::drawBackground(QPainter &painter, int centerX, int centerY, int radius)
{
    // 表盘深色背景 (#1a1a2e → #0d0d1a)
    QRadialGradient bgGrad(centerX, centerY, radius);
    bgGrad.setColorAt(0, QColor(0x1a, 0x1a, 0x2e));
    bgGrad.setColorAt(1, QColor(0x0d, 0x0d, 0x1a));
    painter.setBrush(bgGrad);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(centerX - radius, centerY - radius, radius * 2, radius * 2);

    // 银色外圈
    QLinearGradient silverGrad(centerX - radius, centerY - radius,
                               centerX + radius, centerY + radius);
    silverGrad.setColorAt(0, QColor(160, 160, 160));
    silverGrad.setColorAt(0.5, QColor(220, 220, 220));
    silverGrad.setColorAt(1, QColor(160, 160, 160));
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(silverGrad, 2));
    painter.drawEllipse(centerX - radius, centerY - radius, radius * 2, radius * 2);

    painter.setPen(QPen(QColor(60, 60, 60), 1));
    painter.drawEllipse(centerX - radius + 6, centerY - radius + 6,
                       (radius - 6) * 2, (radius - 6) * 2);

    // 数字区背景 (#1e1e32 → #1a1a2e)
    QRadialGradient innerGrad(centerX, centerY, radius - 12);
    innerGrad.setColorAt(0, QColor(0x1e, 0x1e, 0x32));
    innerGrad.setColorAt(1, QColor(0x1a, 0x1a, 0x2e));
    painter.setBrush(innerGrad);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(centerX - radius + 12, centerY - radius + 12,
                       (radius - 12) * 2, (radius - 12) * 2);
}

void Speedometer::drawTicks(QPainter &painter, int centerX, int centerY, int radius)
{
    const int startAngle = 225;
    const int totalAngle = 270;
    const double maxSpeed = 240.0;

    for (int i = 0; i <= 12; ++i) {
        double speed = i * 20;
        double angleDeg = startAngle + (speed / maxSpeed) * totalAngle;

        bool isMainTick = (i % 2 == 0);
        bool isHighSpeed = (speed >= 120);

        // 需求: 常规刻度 #00ffaa, 高速刻度 #ff4400
        QColor tickColor = isHighSpeed ? QColor(0xff, 0x44, 0x00)
                                       : QColor(0x00, 0xff, 0xaa);

        double angleRad = (angleDeg - 90) * M_PI / 180.0;
        int innerR = radius - 18;
        int outerR = isMainTick ? radius - 4 : radius - 10;

        int x1 = centerX + innerR * cos(angleRad);
        int y1 = centerY + innerR * sin(angleRad);
        int x2 = centerX + outerR * cos(angleRad);
        int y2 = centerY + outerR * sin(angleRad);

        painter.setPen(QPen(tickColor, isMainTick ? 2 : 1));
        painter.drawLine(x1, y1, x2, y2);

        if (isMainTick) {
            int textR = radius - 32;
            int tx = centerX + textR * cos(angleRad);
            int ty = centerY + textR * sin(angleRad);

            // 需求: 数字颜色 #00ff88, Arial 36pt Bold
            painter.setPen(QColor(0x00, 0xff, 0x88));
            QFont font("Arial");
            font.setPixelSize(24);  // 36pt ≈ 48px at 96dpi
            font.setBold(true);
            painter.setFont(font);

            QString text = QString::number((int)speed);
            QRect textRect(tx - 35, ty - 28, 70, 56);
            painter.drawText(textRect, Qt::AlignCenter, text);
        }
    }

    // 单位文字: #556677, Arial 12pt
    painter.setPen(QColor(0x55, 0x66, 0x77));
    QFont unitFont("Arial", 12);
    painter.setFont(unitFont);
    painter.drawText(QRect(centerX - 25, centerY + radius - 50, 50, 16),
                     Qt::AlignCenter, "km/h");
}

void Speedometer::drawNeedle(QPainter &painter, int centerX, int centerY, int radius)
{
    // 需求: 平滑插值逼近 系数0.1
    if (qAbs(m_currentValue - m_targetValue) > 0.5) {
        m_currentValue += (m_targetValue - m_currentValue) * 0.1;
    } else {
        m_currentValue = m_targetValue;
    }

    const int startAngle = 225;
    const int totalAngle = 270;
    const double maxSpeed = 240.0;

    double speed = qBound(0.0, m_currentValue, maxSpeed);
    double angleDeg = startAngle + (speed / maxSpeed) * totalAngle;
    double angleRad = (angleDeg - 90) * M_PI / 180.0;

    int needleLen = radius - 22;
    int nx = centerX + needleLen * cos(angleRad);
    int ny = centerY + needleLen * sin(angleRad);

    // 指针阴影
    double perpAngle = angleRad + M_PI / 2;
    QPainterPath shadowPath;
    int sw = 4;
    shadowPath.moveTo(centerX + 2 + sw * cos(perpAngle), centerY + 2 + sw * sin(perpAngle));
    shadowPath.lineTo(nx + 2, ny + 2);
    shadowPath.lineTo(centerX + 2 - sw * cos(perpAngle), centerY + 2 - sw * sin(perpAngle));
    shadowPath.closeSubpath();
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 0, 0, 80));
    painter.drawPath(shadowPath);

    // 需求: 指针颜色 #ff2200 (红色)
    QPainterPath path;
    int w = 3;
    path.moveTo(centerX + w * cos(perpAngle), centerY + w * sin(perpAngle));
    path.lineTo(nx, ny);
    path.lineTo(centerX - w * cos(perpAngle), centerY - w * sin(perpAngle));
    path.closeSubpath();

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0xff, 0x22, 0x00));
    painter.drawPath(path);

    // 中心圆
    painter.setBrush(QColor(35, 35, 40));
    painter.setPen(QPen(QColor(120, 120, 120), 2));
    painter.drawEllipse(centerX - 16, centerY - 16, 32, 32);

    painter.setBrush(QColor(55, 55, 60));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(centerX - 7, centerY - 7, 14, 14);
}
