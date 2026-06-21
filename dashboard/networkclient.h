#ifndef NETWORKCLIENT_H
#define NETWORKCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QTimer>
#include <QJsonObject>

class NetworkClient : public QObject
{
    Q_OBJECT

public:
    explicit NetworkClient(QObject *parent = 0);
    void connectToServer(const QString &host, int port);
    void disconnectFromServer();
    void sendCommand(const QString &command);

signals:
    void dataReceived(const QJsonObject &data);
    void connectionStatusChanged(bool connected);

private slots:
    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void onError(QAbstractSocket::SocketError error);
    void onReconnectTimer();
    void onConnectTimeout();

private:
    QTcpSocket *m_socket;
    QTimer *m_reconnectTimer;
    QTimer *m_connectTimeout;
    QString m_host;
    int m_port;
    QByteArray m_buffer;
    bool m_isConnected;
};

#endif // NETWORKCLIENT_H
