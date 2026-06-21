#ifndef WARNINGSOUNDSYSTEM_H
#define WARNINGSOUNDSYSTEM_H

#include <QObject>
#include <QMap>
#include <QMediaPlayer>

class WarningSoundSystem : public QObject
{
    Q_OBJECT

public:
    explicit WarningSoundSystem(QObject *parent = 0);
    void playSound(const QString &soundId);
    void playTestSound(const QString &soundId);  // 测试用: 忽略静音设置
    void stopAllSounds();
    void setVolume(int volume);
    void setMuted(bool muted);

private slots:
    void onTestSoundStateChanged(QMediaPlayer::State state);

private:
    QMap<QString, QString> m_soundFiles;
    QMediaPlayer *m_currentPlayer;
    int m_volume;
    bool m_muted;
    bool m_testWasMuted;       // 测试播放前的静音状态
    bool m_isTestActive;       // 测试播放进行中, playSound 让步
    int m_testRepeatCount;     // 测试剩余播放次数
    QString m_currentSound;
};

#endif // WARNINGSOUNDSYSTEM_H
