#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QSlider>
#include <QWidgetAction>
#include <QPainter>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_currentSpeed(0)
    , m_currentRpm(0)
    , m_currentFuel(60.0)
    , m_currentTemp(90.0)
    , m_currentTurnSignal(0)
    , m_currentHazard(0)
    , m_volPctLabel(0)
{
    // 初始化手动报警灯状态 (全部关闭)
    for (int i = 0; i < 8; ++i) {
        m_manualWarnings.insert(i, false);
    }

    // 需求: 加载背景图片, 失败使用 #c0c0c0
    m_background = QPixmap(":/images/background.png");
    if (m_background.isNull()) {
        m_background = QPixmap("images/background.png");
    }

    setupUI();
    setupMenus();

    // 网络客户端
    m_client = new NetworkClient(this);
    connect(m_client, SIGNAL(dataReceived(QJsonObject)),
            this, SLOT(onDataReceived(QJsonObject)));
    connect(m_client, SIGNAL(connectionStatusChanged(bool)),
            this, SLOT(onConnectionStatusChanged(bool)));
    m_client->connectToServer("127.0.0.1", 5000);

    // 动画定时器 (用于转向灯闪烁、报警灯刷新)
    m_animationTimer = new QTimer(this);
    connect(m_animationTimer, SIGNAL(timeout()),
            this, SLOT(onWarningTimerTick()));
    m_animationTimer->start(500);

    // 音效系统
    m_soundSystem = new WarningSoundSystem(this);
    m_soundSystem->setVolume(80);
}

MainWindow::~MainWindow()
{
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter painter(this);

    if (!m_background.isNull()) {
        painter.drawPixmap(rect(), m_background.scaled(size(), Qt::IgnoreAspectRatio,
                                                       Qt::SmoothTransformation));
    } else {
        // 需求: 加载失败使用灰色背景 #c0c0c0
        painter.fillRect(rect(), QColor(35, 35, 40));
    }
}

void MainWindow::setupUI()
{
    setWindowTitle("汽车仪表盘 - Socket 模式");
    //窗口大小
    setFixedSize(1110, 520);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    centralWidget->setAutoFillBackground(false);

    // 最外层总垂直布局：上半区左右表盘+中间仪表 + 底部独立报警灯
    QVBoxLayout *rootVLayout = new QVBoxLayout(centralWidget);
    rootVLayout->setSpacing(0);
    rootVLayout->setContentsMargins(10, 30, 10, 10);

    // ========== 上层横向布局：左速度表 + 中间区域 + 右转速表 ==========
    QHBoxLayout *mainLayout = new QHBoxLayout();
    mainLayout->setSpacing(0);

    // 左侧: 速度表
    QVBoxLayout *leftLayout = new QVBoxLayout();
    leftLayout->setAlignment(Qt::AlignCenter);
    leftLayout->setSpacing(0);
    m_speedometer = new Speedometer(this);
    m_speedometer->setFixedSize(380, 380);
    leftLayout->addWidget(m_speedometer, 0, Qt::AlignCenter);
    mainLayout->addLayout(leftLayout);

    // 中央垂直区域（只放转向灯、油温水温，移除报警灯）
    QVBoxLayout *centerLayout = new QVBoxLayout();
    centerLayout->setAlignment(Qt::AlignCenter);
    centerLayout->setSpacing(10);
    centerLayout->addStretch(1);

    // 转向灯
    m_turnIndicator = new TurnIndicator(this);
    m_turnIndicator->setFixedSize(140, 35);
    centerLayout->addWidget(m_turnIndicator, 0, Qt::AlignCenter);
    centerLayout->addSpacing(20);

    // 油量表 + 水温表
    QHBoxLayout *gaugesLayout = new QHBoxLayout();
    gaugesLayout->setSpacing(20);
    gaugesLayout->setAlignment(Qt::AlignCenter);
    m_fuelGauge = new FuelGauge(this);
    m_fuelGauge->setFixedSize(90, 90);
    gaugesLayout->addWidget(m_fuelGauge);
    m_tempGauge = new TempGauge(this);
    m_tempGauge->setFixedSize(90, 90);
    gaugesLayout->addWidget(m_tempGauge);
    centerLayout->addLayout(gaugesLayout);

    centerLayout->addStretch(1);
    mainLayout->addLayout(centerLayout);

    // 右侧: 转速表
    QVBoxLayout *rightLayout = new QVBoxLayout();
    rightLayout->setAlignment(Qt::AlignCenter);
    rightLayout->setSpacing(0);
    m_rpmGauge = new RpmGauge(this);
    m_rpmGauge->setFixedSize(380, 380);
    rightLayout->addWidget(m_rpmGauge, 0, Qt::AlignCenter);
    mainLayout->addLayout(rightLayout);

    // 上层横向布局加入总垂直布局，权重1，占满剩余高度
    rootVLayout->addLayout(mainLayout, 1);

    // ========== 单独底层布局：报警灯，固定在窗口最下方 ==========
    QHBoxLayout *lightBottomLayout = new QHBoxLayout();
    // 左右留白，避开左右大圆表盘，不会被遮挡
    lightBottomLayout->setContentsMargins(60, 10, 60, 0);

    m_warningLights = new WarningLights(this);
    m_warningLights->setFixedSize(500, 55);
    // 水平居中
    lightBottomLayout->addWidget(m_warningLights, 0, Qt::AlignCenter);

    // 报警灯单独一层，放在页面最底部
    rootVLayout->addLayout(lightBottomLayout);
}

void MainWindow::setupMenus()
{
    // ===== 信号控制菜单 =====
    QMenu *signalMenu = menuBar()->addMenu("信号控制");

    m_actionTurnLeft = signalMenu->addAction("左转");
    m_actionTurnLeft->setCheckable(true);
    connect(m_actionTurnLeft, SIGNAL(toggled(bool)),
            this, SLOT(onTurnLeftToggled(bool)));

    m_actionTurnRight = signalMenu->addAction("右转");
    m_actionTurnRight->setCheckable(true);
    connect(m_actionTurnRight, SIGNAL(toggled(bool)),
            this, SLOT(onTurnRightToggled(bool)));

    signalMenu->addSeparator();

    m_actionHazard = signalMenu->addAction("双闪警告");
    m_actionHazard->setCheckable(true);
    connect(m_actionHazard, SIGNAL(toggled(bool)),
            this, SLOT(onHazardToggled(bool)));

    signalMenu->addSeparator();

    m_actionReset = signalMenu->addAction("重置");
    connect(m_actionReset, SIGNAL(triggered()),
            this, SLOT(onResetTriggered()));

    // ===== 报警灯测试菜单 =====
    QMenu *warningMenu = menuBar()->addMenu("报警灯测试");

    const char* warningNames[8] = {
        "ENG - 超速报警",     // 0
        "OIL - 机油",         // 1
        "BAT - 电瓶",         // 2
        "TEMP - 水温",        // 3
        "FUEL - 油量",        // 4
        "BRAKE - 刹车",       // 5
        "AIR - 安全气囊",     // 6
        "ABS"                 // 7
    };

    for (int i = 0; i < 8; ++i) {
        m_actionWarningTest[i] = warningMenu->addAction(warningNames[i]);
        m_actionWarningTest[i]->setCheckable(true);
        // 通过 QAction::data 存储索引, 槽函数中通过 sender() 获取
        m_actionWarningTest[i]->setData(i);
        connect(m_actionWarningTest[i], SIGNAL(toggled(bool)),
                this, SLOT(onWarningTestActionToggled(bool)));
    }

    // ===== 音效控制菜单 =====
    QMenu *soundMenu = menuBar()->addMenu("音效控制");

    // 音量滑块
    QWidgetAction *volumeAction = new QWidgetAction(soundMenu);
    QWidget *volumeWidget = new QWidget();
    QHBoxLayout *volLayout = new QHBoxLayout(volumeWidget);
    volLayout->setContentsMargins(8, 2, 8, 2);

    QLabel *volLabel = new QLabel("🔊 音量:");
    volLabel->setStyleSheet("color: black;");
    volLayout->addWidget(volLabel);

    m_volumeSlider = new QSlider(Qt::Horizontal);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setValue(80);
    m_volumeSlider->setFixedWidth(120);
    connect(m_volumeSlider, SIGNAL(valueChanged(int)),
            this, SLOT(onVolumeChanged(int)));
    volLayout->addWidget(m_volumeSlider);

    m_volPctLabel = new QLabel("80%");
    m_volPctLabel->setStyleSheet("color: black;");
    m_volPctLabel->setFixedWidth(30);
    volLayout->addWidget(m_volPctLabel);

    volumeAction->setDefaultWidget(volumeWidget);
    soundMenu->addAction(volumeAction);

    // 静音选项
    m_actionMute = soundMenu->addAction("静音");
    m_actionMute->setCheckable(true);
    connect(m_actionMute, SIGNAL(toggled(bool)),
            this, SLOT(onMuteToggled(bool)));

    soundMenu->addSeparator();

    // 音效测试项
    struct SoundTestItem {
        QString id;
        QString label;
    };
    SoundTestItem soundTests[] = {
        {"engine",  "引擎音效 测试"},
        {"oil",     "机油音效 测试"},
        {"battery", "电瓶音效 测试"},
        {"temp",    "水温音效 测试"},
        {"fuel",    "油量音效 测试"},
        {"brake",   "刹车音效 测试"},
        {"airbag",  "安全气囊音效 测试"},
        {"abs",     "ABS音效 测试"}
    };

    for (int si = 0; si < 8; ++si) {
        const SoundTestItem &test = soundTests[si];
        QAction *action = soundMenu->addAction(test.label);
        QString soundId = action->data().toString();
        qDebug() << "soundId:" << soundId;
        // 通过 QAction::data 存储 soundId
        action->setData(test.id);
        connect(action, SIGNAL(triggered()),
                this, SLOT(onSoundTestActionTriggered()));
    }
}

// ===== 信号控制菜单槽函数 =====

void MainWindow::onTurnLeftToggled(bool checked)
{
    if (checked) {
        // 互斥: 左转时取消右转
        m_actionTurnRight->blockSignals(true);
        m_actionTurnRight->setChecked(false);
        m_actionTurnRight->blockSignals(false);

        m_actionHazard->blockSignals(true);
        m_actionHazard->setChecked(false);
        m_actionHazard->blockSignals(false);

        m_client->sendCommand("turnSignal:1");
    } else {
        m_client->sendCommand("turnSignal:0");
    }
}

void MainWindow::onTurnRightToggled(bool checked)
{
    if (checked) {
        // 互斥: 右转时取消左转
        m_actionTurnLeft->blockSignals(true);
        m_actionTurnLeft->setChecked(false);
        m_actionTurnLeft->blockSignals(false);

        m_actionHazard->blockSignals(true);
        m_actionHazard->setChecked(false);
        m_actionHazard->blockSignals(false);

        m_client->sendCommand("turnSignal:2");
    } else {
        m_client->sendCommand("turnSignal:0");
    }
}

void MainWindow::onHazardToggled(bool checked)
{
    if (checked) {
        // 双闪时取消左右转向灯
        m_actionTurnLeft->blockSignals(true);
        m_actionTurnLeft->setChecked(false);
        m_actionTurnLeft->blockSignals(false);

        m_actionTurnRight->blockSignals(true);
        m_actionTurnRight->setChecked(false);
        m_actionTurnRight->blockSignals(false);

        m_client->sendCommand("hazard:1");
    } else {
        m_client->sendCommand("hazard:0");
    }
}

void MainWindow::onResetTriggered()
{
    // 取消所有菜单勾选
    m_actionTurnLeft->blockSignals(true);
    m_actionTurnLeft->setChecked(false);
    m_actionTurnLeft->blockSignals(false);

    m_actionTurnRight->blockSignals(true);
    m_actionTurnRight->setChecked(false);
    m_actionTurnRight->blockSignals(false);

    m_actionHazard->blockSignals(true);
    m_actionHazard->setChecked(false);
    m_actionHazard->blockSignals(false);

    // 取消所有手动报警灯
    for (int i = 0; i < 8; ++i) {
        m_manualWarnings[i] = false;
        m_actionWarningTest[i]->blockSignals(true);
        m_actionWarningTest[i]->setChecked(false);
        m_actionWarningTest[i]->blockSignals(false);
    }

    m_client->sendCommand("reset");
}

// ===== 报警灯测试菜单槽函数 =====

void MainWindow::onWarningTestActionToggled(bool checked)
{
    // 通过 sender() 获取触发动作, 从 data() 中读取报警灯索引
    QAction *action = qobject_cast<QAction*>(sender());
    if (!action) return;

    int index = action->data().toInt();
    if (index >= 0 && index < 8) {
        m_manualWarnings[index] = checked;
        m_warningLights->setLightState(index, checked);
        m_warningLights->setFaultState(index, checked);
    }
}

// ===== 音效控制菜单槽函数 =====

void MainWindow::onSoundTestActionTriggered()
{
    // 通过 sender() 获取触发动作, 从 data() 中读取 soundId
    QAction *action = qobject_cast<QAction*>(sender());
    if (!action) return;

    QString soundId = action->data().toString();
    if (!soundId.isEmpty()) {
        m_soundSystem->playTestSound(soundId);
    }
}

void MainWindow::onMuteToggled(bool checked)
{
    m_soundSystem->setMuted(checked);
}

void MainWindow::onVolumeChanged(int volume)
{
    m_soundSystem->setVolume(volume);
    // 更新音量百分比标签
    if (m_volPctLabel) {
        m_volPctLabel->setText(QString("%1%").arg(volume));
    }
}

// ===== 数据接收处理 =====

void MainWindow::onDataReceived(const QJsonObject &data)
{
    m_currentSpeed = data["speed"].toDouble();
    m_currentRpm = data["rpm"].toInt();
    m_currentFuel = data["fuel"].toDouble();
    m_currentTemp = data["temp"].toDouble();
    m_currentTurnSignal = data["turnSignal"].toInt();
    m_currentHazard = data["hazard"].toInt();

    // 更新仪表
    m_speedometer->setValue(m_currentSpeed);
    m_rpmGauge->setValue(m_currentRpm);
    m_rpmGauge->setTemp(m_currentTemp);
    m_fuelGauge->setValue(m_currentFuel);
    m_tempGauge->setValue(m_currentTemp);

    // 转向灯状态
    if (m_currentHazard) {
        m_turnIndicator->setState(TurnIndicator::Indicator_Both);
    } else if (m_currentTurnSignal == 1) {
        m_turnIndicator->setState(TurnIndicator::Indicator_Left);
    } else if (m_currentTurnSignal == 2) {
        m_turnIndicator->setState(TurnIndicator::Indicator_Right);
    } else {
        m_turnIndicator->setState(TurnIndicator::Indicator_Off);
    }

    // 报警灯状态
    applyWarningStates(data);

    // 音效报警
    QString activeSound;
    bool engFault = data["speedFault"].toInt();
    bool batFault = data["batteryFault"].toInt();
    bool brakeFault = data["brakeFault"].toInt();
    bool airbagFault = data["airbagFault"].toInt();
    bool absFault = data["absFault"].toInt();
    bool fuelLow = (m_currentFuel < 15.0);
    bool tempHigh = (m_currentTemp > 95.0);

    if (engFault) activeSound = "engine";
    else if (batFault) activeSound = "battery";
    else if (brakeFault) activeSound = "brake";
    else if (airbagFault) activeSound = "airbag";
    else if (absFault) activeSound = "abs";
    else if (fuelLow) activeSound = "fuel";
    else if (tempHigh) activeSound = "temp";

    if (!activeSound.isEmpty()) {
        qDebug()<< activeSound;
        m_soundSystem->playSound(activeSound);
    } else {
        m_soundSystem->stopAllSounds();
    }
}

void MainWindow::applyWarningStates(const QJsonObject &data)
{
    // 需求: 8个报警灯, 索引0~7
    // 0: ENG 超速 (speedFault)
    // 1: OIL 机油 (仅手动)
    // 2: BAT 电瓶 (batteryFault)
    // 3: TEMP 水温 (temp > 95)
    // 4: FUEL 油量 (fuel < 15)
    // 5: BRAKE 刹车 (brakeFault)
    // 6: AIR 安全气囊 (airbagFault)
    // 7: ABS (absFault)

    bool dataFaults[8];
    dataFaults[0] = data["speedFault"].toInt();
    dataFaults[1] = false;                    // OIL 仅手动触发
    dataFaults[2] = data["batteryFault"].toInt();
    dataFaults[3] = (m_currentTemp > 95.0);   // 水温过高
    dataFaults[4] = (m_currentFuel < 15.0);   // 油量过低
    dataFaults[5] = data["brakeFault"].toInt();
    dataFaults[6] = data["airbagFault"].toInt();
    dataFaults[7] = data["absFault"].toInt();

    for (int i = 0; i < 8; ++i) {
        // 数据驱动故障 或 手动菜单勾选 → 亮灯
        bool isActive = dataFaults[i] || m_manualWarnings.value(i, false);
        bool isFault = dataFaults[i] || m_manualWarnings.value(i, false);

        m_warningLights->setLightState(i, isActive);
        m_warningLights->setFaultState(i, isFault);
    }
}

void MainWindow::onConnectionStatusChanged(bool connected)
{
    if (connected) {
        qDebug() << "已连接到模拟器";
    } else {
        qDebug() << "连接断开, 正在重连...";
    }
}

void MainWindow::onWarningTimerTick()
{
    // 定期刷新转向灯和报警灯动画
    m_turnIndicator->update();
}
