#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QLabel>
#include <QAction>
#include <QSlider>
#include "networkclient.h"
#include "speedometer.h"
#include "rpmgauge.h"
#include "fuelgauge.h"
#include "tempgauge.h"
#include "turnindicator.h"
#include "warninglights.h"
#include "warningsoundsystem.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onDataReceived(const QJsonObject &data);
    void onConnectionStatusChanged(bool connected);
    void onWarningTimerTick();

    // 信号控制菜单
    void onTurnLeftToggled(bool checked);
    void onTurnRightToggled(bool checked);
    void onHazardToggled(bool checked);
    void onResetTriggered();

    // 报警灯测试菜单 (通过 sender()->data() 获取索引)
    void onWarningTestActionToggled(bool checked);

    // 音效控制菜单
    void onMuteToggled(bool checked);
    void onVolumeChanged(int volume);

    // 音效测试菜单 (通过 sender()->data() 获取 soundId)
    void onSoundTestActionTriggered();

private:
    void setupUI();
    void setupMenus();
    void applyWarningStates(const QJsonObject &data);

    NetworkClient *m_client;
    Speedometer *m_speedometer;
    RpmGauge *m_rpmGauge;
    FuelGauge *m_fuelGauge;
    TempGauge *m_tempGauge;
    TurnIndicator *m_turnIndicator;
    WarningLights *m_warningLights;
    WarningSoundSystem *m_soundSystem;

    QTimer *m_animationTimer;

    // 当前数据值
    double m_currentSpeed;
    int m_currentRpm;
    double m_currentFuel;
    double m_currentTemp;
    int m_currentTurnSignal;
    int m_currentHazard;

    // 手动报警灯覆盖 (菜单勾选)
    QMap<int, bool> m_manualWarnings;

    // 背景图片
    QPixmap m_background;

    // ===== 菜单组件 =====
    // 信号控制
    QAction *m_actionTurnLeft;
    QAction *m_actionTurnRight;
    QAction *m_actionHazard;
    QAction *m_actionReset;

    // 报警灯测试 (8个)
    QAction *m_actionWarningTest[8];

    // 音效控制
    QAction *m_actionMute;
    QSlider *m_volumeSlider;
    QLabel  *m_volPctLabel;      // 音量百分比标签
};

#endif // MAINWINDOW_H
