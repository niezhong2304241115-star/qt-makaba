#ifndef SPEEDOMETER_H
#define SPEEDOMETER_H

#include <QWidget>
#include <QTimer>

class Speedometer : public QWidget
{
    Q_OBJECT

public:
    explicit Speedometer(QWidget *parent = 0);
    void setValue(double value);

protected:
    void paintEvent(QPaintEvent *event);

private:
    double m_currentValue;
    double m_targetValue;
    QTimer *m_animationTimer;

    void drawBackground(QPainter &painter, int centerX, int centerY, int radius);
    void drawTicks(QPainter &painter, int centerX, int centerY, int radius);
    void drawNeedle(QPainter &painter, int centerX, int centerY, int radius);
};

#endif // SPEEDOMETER_H
