#ifndef RPMGAUGE_H
#define RPMGAUGE_H

#include <QWidget>

class RpmGauge : public QWidget
{
    Q_OBJECT

public:
    explicit RpmGauge(QWidget *parent = 0);
    void setValue(int value);
    void setTemp(double temp) { m_currentTemp = temp; update(); }

protected:
    void paintEvent(QPaintEvent *event);

private:
    int m_currentValue;
    double m_currentTemp;

    void drawBackground(QPainter &painter, int centerX, int centerY, int radius);
    void drawTicks(QPainter &painter, int centerX, int centerY, int radius);
    void drawNeedle(QPainter &painter, int centerX, int centerY, int radius);
};

#endif // RPMGAUGE_H
