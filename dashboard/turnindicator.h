#ifndef TURNINDICATOR_H
#define TURNINDICATOR_H

#include <QWidget>
#include <QTimer>
#include <QPixmap>

class TurnIndicator : public QWidget
{
    Q_OBJECT

public:
    enum IndicatorState {
        Indicator_Off,
        Indicator_Left,
        Indicator_Right,
        Indicator_Both
    };

    explicit TurnIndicator(QWidget *parent = 0);
    void setState(IndicatorState state);
    IndicatorState state() const { return m_state; }

protected:
    void paintEvent(QPaintEvent *event);

private slots:
    void onAnimationTick();

private:
    IndicatorState m_state;
    bool m_blinkState;
    QTimer *m_animationTimer;
    QPixmap m_leftImage;
    QPixmap m_rightImage;

    void loadImages();
};

#endif // TURNINDICATOR_H
