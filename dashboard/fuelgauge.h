#ifndef FUELGAUGE_H
#define FUELGAUGE_H

#include <QWidget>
#include <QPixmap>

class FuelGauge : public QWidget
{
    Q_OBJECT

public:
    explicit FuelGauge(QWidget *parent = 0);
    void setValue(double value);

protected:
    void paintEvent(QPaintEvent *event);

private:
    double m_currentValue;
    QPixmap m_icon;

    QPixmap convertToGray(const QPixmap &src);
};

#endif // FUELGAUGE_H
