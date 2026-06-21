#include "simulator.h"
#include <QJsonDocument>
#include <QDateTime>
#include <QtMath>
#include <QDebug>

Simulator::Simulator(QObject *parent)
    : QObject(parent)
    , m_server(new QTcpServer(this))
    , m_dataTimer(new QTimer(this))
    , m_speed(0)
    , m_fuel(60.0)
    , m_temp(90.0)
    , m_turnSignal(Turn_Off)
    , m_hazard(false)
    , m_absFault(false)
    , m_airbagFault(false)
    , m_batteryFault(false)
    , m_brakeFault(false)
    , m_speedFault(false)
    , m_elapsedTime(0)
{
    // 初始化随机数种子
    qsrand(QDateTime::currentMSecsSinceEpoch() % 100000);

    m_dataTimer->setInterval(100);
    connect(m_dataTimer, SIGNAL(timeout()), this, SLOT(onGenerateData()));
}

void Simulator::start()
{
    if (m_server->listen(QHostAddress::Any, 5000)) {
        qDebug() << "模拟器启动，监听端口 5000";
        qDebug() << "速度: 正弦波 60±80 km/h, 周期10秒, 范围0~140";
        qDebug() << "转速: speed × 40";
        qDebug() << "油量: 初始60L, 每100ms减少0.001L";
        qDebug() << "水温: 随机游走 80~100°C, 每步±5°C";
        qDebug() << "故障: 3%概率/秒随机触发, 持续5~15秒";

        connect(m_server, SIGNAL(newConnection()), this, SLOT(onNewConnection()));
        m_dataTimer->start();
    } else {
        qDebug() << "无法启动模拟器: 端口5000可能被占用";
    }
}

void Simulator::onNewConnection()
{
    QTcpSocket *client = m_server->nextPendingConnection();
    m_clients.append(client);
    qDebug() << "新客户端连接:" << client->peerAddress().toString();

    connect(client, SIGNAL(disconnected()), this, SLOT(onClientDisconnected()));
    connect(client, SIGNAL(readyRead()), this, SLOT(onClientData()));
}

void Simulator::onClientDisconnected()
{
    QTcpSocket *client = qobject_cast<QTcpSocket*>(sender());
    if (client) {
        m_clients.removeAll(client);
        qDebug() << "客户端断开:" << client->peerAddress().toString();
        client->deleteLater();
    }
}

void Simulator::onClientData()
{
    QTcpSocket *client = qobject_cast<QTcpSocket*>(sender());
    if (!client) return;

    QByteArray data = client->readAll();
    QStringList commands = QString::fromUtf8(data).split('\n', QString::SkipEmptyParts);
    for (int i = 0; i < commands.size(); ++i) {
        qDebug() << "收到指令:" << commands.at(i);
        handleCommand(commands.at(i));
    }
}

void Simulator::onGenerateData()
{
    // 累计时间 (每100ms增加0.1秒)
    m_elapsedTime += 0.1;

    updateSpeed();
    updateFuel();
    updateTemperature();
    updateFaults();

    QJsonObject data = generateData();
    QByteArray json = QJsonDocument(data).toJson(QJsonDocument::Compact) + "\n";

    for (int i = 0; i < m_clients.size(); ++i) {
        if (m_clients.at(i)->state() == QAbstractSocket::ConnectedState) {
            m_clients.at(i)->write(json);
        }
    }
}

void Simulator::updateSpeed()
{
    // 正弦波: 60 ± 80 km/h, 周期10秒, 范围0~140
    double speed = 60.0 + 80.0 * sin(2.0 * M_PI * m_elapsedTime / 10.0);
    m_speed = qBound(0.0, speed, 140.0);
    // 保留1位小数
    m_speed = round(m_speed * 10.0) / 10.0;
}

void Simulator::updateFuel()
{
    // 每100ms减少0.001L, 最小0
    m_fuel = qMax(0.0, m_fuel - 0.001);
}

void Simulator::updateTemperature()
{
    // 随机游走: 80~100°C, 每步±5°C
    int step = (qrand() % 3) - 1;  // -1, 0, 或 1
    m_temp += step * 5.0;
    m_temp = qBound(80.0, m_temp, 100.0);
}

void Simulator::updateFaults()
{
    // 超速报警: speed > 120 时自动触发
    m_speedFault = (m_speed > 120.0);

    // 随机故障: 3%概率/秒 → 0.3%概率/100ms
    if (qrand() % 1000 < 3) {
        QStringList faultTypes;
        faultTypes << "abs" << "airbag" << "battery" << "brake";
        int idx = qrand() % faultTypes.size();
        QString fault = faultTypes.at(idx);

        if (!m_faultTimers.contains(fault)) {
            // 持续 5~15 秒
            double duration = 5.0 + (qrand() % 11);
            m_faultTimers.insert(fault, duration);
            qDebug() << "故障触发:" << fault << "持续" << duration << "秒";
        }
    }

    // 故障计时器递减
    QStringList faultTypes;
    faultTypes << "abs" << "airbag" << "battery" << "brake";
    for (int i = 0; i < faultTypes.size(); ++i) {
        QString fault = faultTypes.at(i);
        if (m_faultTimers.contains(fault)) {
            m_faultTimers[fault] -= 0.1;  // 每100ms减少0.1秒
            if (m_faultTimers[fault] <= 0) {
                m_faultTimers.remove(fault);
                qDebug() << "故障恢复:" << fault;
            }
        }
    }

    m_absFault = m_faultTimers.contains("abs");
    m_airbagFault = m_faultTimers.contains("airbag");
    m_batteryFault = m_faultTimers.contains("battery");
    m_brakeFault = m_faultTimers.contains("brake");
}

QJsonObject Simulator::generateData()
{
    QJsonObject data;
    data.insert("speed", m_speed);
    data.insert("rpm", (int)(m_speed * 40));
    data.insert("fuel", round(m_fuel * 100.0) / 100.0);    // 保留2位小数
    data.insert("temp", round(m_temp * 10.0) / 10.0);       // 保留1位小数
    data.insert("turnSignal", m_turnSignal);
    data.insert("hazard", m_hazard ? 1 : 0);
    data.insert("absFault", m_absFault ? 1 : 0);
    data.insert("airbagFault", m_airbagFault ? 1 : 0);
    data.insert("batteryFault", m_batteryFault ? 1 : 0);
    data.insert("brakeFault", m_brakeFault ? 1 : 0);
    data.insert("speedFault", m_speedFault ? 1 : 0);
    return data;
}

void Simulator::handleCommand(const QString &cmd)
{
    if (cmd.startsWith("turnSignal:")) {
        int value = cmd.mid(11).toInt();
        m_turnSignal = qBound(0, value, 2);
        QString names[] = {"关", "左转", "右转"};
        qDebug() << "转向灯:" << names[m_turnSignal];
    } else if (cmd.startsWith("hazard:")) {
        m_hazard = (cmd.mid(7).toInt() != 0);
        qDebug() << "双闪:" << (m_hazard ? "开" : "关");
    } else if (cmd == "reset") {
        resetAll();
        qDebug() << "已重置所有状态";
    }
}

void Simulator::resetAll()
{
    m_speed = 0;
    m_fuel = 60.0;
    m_temp = 90.0;
    m_turnSignal = Turn_Off;
    m_hazard = false;
    m_absFault = false;
    m_airbagFault = false;
    m_batteryFault = false;
    m_brakeFault = false;
    m_speedFault = false;
    m_faultTimers.clear();
    m_elapsedTime = 0;
}
