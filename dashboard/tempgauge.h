#ifndef TEMPGAUGE_H
#define TEMPGAUGE_H

#include <QWidget>
#include <QPixmap>

class TempGauge : public QWidget
{
    Q_OBJECT

public:
    explicit TempGauge(QWidget *parent = 0);
    void setValue(double value);

protected:
    void paintEvent(QPaintEvent *event);

private:
    double m_currentValue;
    QPixmap m_icon;

    QPixmap convertToGray(const QPixmap &src);
};

#endif // TEMPGAUGE_H
