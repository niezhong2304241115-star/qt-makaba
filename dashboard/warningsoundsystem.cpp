#include "warningsoundsystem.h"
#include <QMediaPlayer>
#include <QUrl>
#include <QFile>
#include <QDebug>

WarningSoundSystem::WarningSoundSystem(QObject *parent)
    : QObject(parent)
    , m_currentPlayer(new QMediaPlayer(this))
    , m_volume(80)
    , m_muted(false)
    , m_testWasMuted(false)
    , m_isTestActive(false)
    , m_testRepeatCount(0)
{
    m_soundFiles.insert("engine", "D:/Qt5.3.2/workspace/dashboard/sounds/engine.wav");
    m_soundFiles.insert("oil", "D:/Qt5.3.2/workspace/dashboard/sounds/oil.wav");
    m_soundFiles.insert("battery", "D:/Qt5.3.2/workspace/dashboard/sounds/battery.wav");
    m_soundFiles.insert("temp", "D:/Qt5.3.2/workspace/dashboard/sounds/temp.wav");
    m_soundFiles.insert("fuel", "D:/Qt5.3.2/workspace/dashboard/sounds/fuel.wav");
    m_soundFiles.insert("brake", "D:/Qt5.3.2/workspace/dashboard/sounds/brake.wav");
    m_soundFiles.insert("airbag", "D:/Qt5.3.2/workspace/dashboard/sounds/airbag.wav");
    m_soundFiles.insert("abs", "D:/Qt5.3.2/workspace/dashboard/sounds/abs.wav");

    m_currentPlayer->setVolume(m_volume);
    m_currentPlayer->setMedia(QUrl());
}

void WarningSoundSystem::playSound(const QString &soundId)
{
    if (m_muted) return;

    QString filePath = m_soundFiles.value(soundId, "");
    if (filePath.isEmpty()) return;

    if (m_currentSound == soundId && m_currentPlayer->state() == QMediaPlayer::PlayingState) {
        return;
    }

    m_currentPlayer->stop();
    m_currentSound = soundId;
    m_currentPlayer->setMedia(QUrl::fromLocalFile(filePath));
    m_currentPlayer->play();
}

void WarningSoundSystem::playTestSound(const QString &soundId)
{
    // 只在静音时允许测试: 不静音时系统故障音效正在正常工作, 不干扰
    if (!m_muted) return;

    QString filePath = m_soundFiles.value(soundId, "");
    if (filePath.isEmpty()) return;

    // 只断开之前测试留下的 stateChanged 连接, 不影响 QMediaPlayer 内部信号
    disconnect(m_currentPlayer, &QMediaPlayer::stateChanged,
               this, &WarningSoundSystem::onTestSoundStateChanged);

    m_isTestActive = true;
    m_testRepeatCount = 5;  // 重复播放5次
    m_testWasMuted = m_muted;
    if (m_testWasMuted) {
        m_currentPlayer->setMuted(false);
    }

    m_currentPlayer->stop();
    m_currentSound = soundId;
    m_currentPlayer->setMedia(QUrl::fromLocalFile(filePath));
    m_currentPlayer->play();

    // 播放完成后恢复状态
    connect(m_currentPlayer, &QMediaPlayer::stateChanged,
            this, &WarningSoundSystem::onTestSoundStateChanged);
}

void WarningSoundSystem::onTestSoundStateChanged(QMediaPlayer::State state)
{
    if (state == QMediaPlayer::StoppedState) {
        m_testRepeatCount--;

        if (m_testRepeatCount > 0) {
            // 还有剩余次数, 重新播放
            m_currentPlayer->play();
        } else {
            // 5次播放完毕, 断开信号, 恢复静音
            disconnect(m_currentPlayer, &QMediaPlayer::stateChanged,
                       this, &WarningSoundSystem::onTestSoundStateChanged);

            m_isTestActive = false;
            m_currentPlayer->setMuted(true);
        }
    }
}

void WarningSoundSystem::stopAllSounds()
{
    // 测试播放进行中, 不允许自动停止
    if (m_isTestActive) return;
    m_currentPlayer->stop();
    m_currentSound.clear();
}

void WarningSoundSystem::setVolume(int volume)
{
    m_volume = qBound(0, volume, 100);
    m_currentPlayer->setVolume(m_volume);
}

void WarningSoundSystem::setMuted(bool muted)
{
    m_muted = muted;
    if (m_muted) {
        m_currentPlayer->setMuted(true);
    } else {
        m_currentPlayer->setMuted(false);
        m_currentPlayer->setVolume(m_volume);
    }
}
