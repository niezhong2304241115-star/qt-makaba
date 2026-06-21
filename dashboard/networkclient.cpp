#include "networkclient.h"
#include <QJsonDocument>
#include <QJsonParseError>
#include <QDebug>

NetworkClient::NetworkClient(QObject *parent)
    : QObject(parent)
    , m_socket(new QTcpSocket(this))
    , m_reconnectTimer(new QTimer(this))
    , m_connectTimeout(new QTimer(this))
    , m_isConnected(false)
{
    m_reconnectTimer->setInterval(3000);
    m_reconnectTimer->setSingleShot(false);

    m_connectTimeout->setSingleShot(true);
    m_connectTimeout->setInterval(5000);  // 连接超时 5秒

    connect(m_socket, SIGNAL(connected()), this, SLOT(onConnected()));
    connect(m_socket, SIGNAL(disconnected()), this, SLOT(onDisconnected()));
    connect(m_socket, SIGNAL(readyRead()), this, SLOT(onReadyRead()));
    connect(m_socket, SIGNAL(error(QAbstractSocket::SocketError)),
            this, SLOT(onError(QAbstractSocket::SocketError)));
    connect(m_reconnectTimer, SIGNAL(timeout()), this, SLOT(onReconnectTimer()));
    connect(m_connectTimeout, SIGNAL(timeout()), this, SLOT(onConnectTimeout()));
}

void NetworkClient::connectToServer(const QString &host, int port)
{
    m_host = host;
    m_port = port;
    m_socket->connectToHost(host, port);
    m_connectTimeout->start();  // 启动连接超时计时器
    m_reconnectTimer->start();
}

void NetworkClient::disconnectFromServer()
{
    m_socket->disconnectFromHost();
    m_reconnectTimer->stop();
    m_connectTimeout->stop();
}

void NetworkClient::sendCommand(const QString &command)
{
    if (m_isConnected) {
        QByteArray data = command.toUtf8() + "\n";
        m_socket->write(data);
    }
}

void NetworkClient::onConnected()
{
    m_isConnected = true;
    m_connectTimeout->stop();
    m_reconnectTimer->stop();
    emit connectionStatusChanged(true);
    qDebug() << "已连接到服务器";
}

void NetworkClient::onDisconnected()
{
    m_isConnected = false;
    m_reconnectTimer->start();
    emit connectionStatusChanged(false);
    qDebug() << "与服务器断开连接";
}

void NetworkClient::onReadyRead()
{
    m_buffer.append(m_socket->readAll());

    int index;
    while ((index = m_buffer.indexOf('\n')) != -1) {
        QByteArray line = m_buffer.left(index);
        m_buffer.remove(0, index + 1);

        QJsonParseError error;
        QJsonDocument doc = QJsonDocument::fromJson(line, &error);
        if (error.error == QJsonParseError::NoError && doc.isObject()) {
            emit dataReceived(doc.object());
        }
    }
}

void NetworkClient::onError(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error)
    qDebug() << "Socket错误:" << m_socket->errorString();
}

void NetworkClient::onReconnectTimer()
{
    if (!m_isConnected) {
        m_socket->connectToHost(m_host, m_port);
        m_connectTimeout->start();
    }
}

void NetworkClient::onConnectTimeout()
{
    if (!m_isConnected) {
        qDebug() << "连接超时(5秒), 中止连接尝试";
        m_socket->abort();
        // onDisconnected 将被触发, 重新开始定时重连
    }
}
