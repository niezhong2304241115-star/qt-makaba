#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>
#include <QJsonObject>
#include <QMap>

class Simulator : public QObject
{
    Q_OBJECT

public:
    explicit Simulator(QObject *parent = 0);
    void start();

private slots:
    void onNewConnection();
    void onClientData();
    void onClientDisconnected();
    void onGenerateData();

private:
    enum TurnSignal {
        Turn_Off = 0,
        Turn_Left = 1,
        Turn_Right = 2
    };

    QTcpServer *m_server;
    QTimer *m_dataTimer;
    QList<QTcpSocket*> m_clients;

    // 信号数据
    double m_speed;
    double m_fuel;
    double m_temp;
    int m_turnSignal;
    bool m_hazard;

    // 故障状态
    bool m_absFault;
    bool m_airbagFault;
    bool m_batteryFault;
    bool m_brakeFault;
    bool m_speedFault;

    // 故障定时器 (剩余秒数)
    QMap<QString, double> m_faultTimers;

    // 正弦波计时 (秒)
    double m_elapsedTime;

    void updateSpeed();
    void updateFuel();
    void updateTemperature();
    void updateFaults();
    QJsonObject generateData();
    void handleCommand(const QString &cmd);
    void resetAll();
};

#endif // SIMULATOR_H
