#include "turnindicator.h"
#include <QPainter>

TurnIndicator::TurnIndicator(QWidget *parent)
    : QWidget(parent)
    , m_state(Indicator_Off)
    , m_blinkState(false)
{
    m_animationTimer = new QTimer(this);
    m_animationTimer->setInterval(500);
    connect(m_animationTimer, SIGNAL(timeout()), this, SLOT(onAnimationTick()));
    m_animationTimer->start();
}

void TurnIndicator::setState(IndicatorState state)
{
    m_state = state;
    m_blinkState = true;
    update();
}

void TurnIndicator::onAnimationTick()
{
    if (m_state != Indicator_Off) {
        m_blinkState = !m_blinkState;
        update();
    }
}

void TurnIndicator::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int width = this->width();
    int height = this->height();
    int centerY = height / 2;

    QColor leftColor = QColor(70,70,0);
    QColor rightColor = QColor(70, 70, 0);

    if (m_blinkState) {
        if (m_state == Indicator_Left || m_state == Indicator_Both) {
            leftColor = QColor(0, 220, 60);
        }
        if (m_state == Indicator_Right || m_state == Indicator_Both) {
            rightColor = QColor(0, 220, 60);
        }
    }

    QPolygon leftArrow;
    leftArrow << QPoint(width/2 - 20, centerY - 5)
              << QPoint(width/2 - 35, centerY)
              << QPoint(width/2 - 20, centerY + 5);

    painter.setBrush(leftColor);
    painter.setPen(Qt::NoPen);
    painter.drawPolygon(leftArrow);

    QPolygon rightArrow;
    rightArrow << QPoint(width/2 + 20, centerY - 5)
               << QPoint(width/2 + 35, centerY)
               << QPoint(width/2 + 20, centerY + 5);

    painter.setBrush(rightColor);
    painter.drawPolygon(rightArrow);
}
