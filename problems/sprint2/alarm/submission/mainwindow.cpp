#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <prac/QFileDialog>
#include <QFileInfo>
#include <prac/QDateTime>

QString TimeToString(QTime time) {
    return QString("%1:%2:%3").arg(time.hour(), 2, 10, QChar('0')).arg(time.minute(), 2, 10, QChar('0')).arg(time.second(), 2, 10, QChar('0'));
}

QString TimeToString(std::chrono::milliseconds ms) {
    return TimeToString(QTime::fromMSecsSinceStartOfDay(ms.count() + 500));
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    OnTimer();

    player_.setAudioOutput(&output_);

    connect(ui->pb_start_stop, &QPushButton::clicked, this, &MainWindow::onPb_start_stopClicked);
    connect(ui->action_load_file, &QAction::triggered, this, &MainWindow::onLoadFile);
    connect(&timer_, &prac::QTimer::timeout, this, &MainWindow::OnTimer);


}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::SetAlarm() {
    auto now(prac::QDateTime::currentDateTime());

    prac::QTime alarm_time = prac::QTime(ui->sb_hour->value(), ui->sb_min->value(), ui->sb_sec->value());

    alarm_moment_ = prac::QDateTime(now.date(), alarm_time);

    if (alarm_moment_ < now) {
        alarm_moment_ = alarm_moment_.addDays(1);
    }
}

void MainWindow::ProcessAlarm() {

    if (alarm_moment_ != prac::QDateTime{}) {  // Если установлен будильник

        auto now = prac::QDateTime::currentDateTime(); // время сейчас

        if (alarm_moment_ > now) { // Если будильник позже

            auto time_to_alarm = alarm_moment_ - now; // время до будильника
            ui->lbl_timeout->setText(TimeToString(time_to_alarm));

        } else { // если будильник раньше

            if (player_.playbackState() != prac::QMediaPlayer::PlaybackState::PlayingState) {
                player_.play();
            }
            ui->lbl_timeout->setText("Пора вставать");
        }

    } else {
        ui->lbl_timeout->setText("Установите будильник");
    }
}

void MainWindow::OnTimer() {
    auto now = prac::QTime::currentTime();

    ui->lbl_now->setText(TimeToString(now));

    timer_.start(1000 - now.msec());

    ProcessAlarm();
}

void MainWindow::onPb_start_stopClicked() {
    if (alarm_moment_ == prac::QDateTime{}) {
        SetAlarm();
        ui->pb_start_stop->setText("Стоп");

    } else if (alarm_moment_ > prac::QDateTime::currentDateTime()) {
        alarm_moment_ = prac::QDateTime{};
        ui->pb_start_stop->setText("Старт");

    } else {
        player_.stop();
        alarm_moment_ = prac::QDateTime{};
        ui->pb_start_stop->setText("Старт");
    }
    ProcessAlarm();
}

void MainWindow::onLoadFile() {
    QString path = prac::QFileDialog::getOpenFileName(
        this,
        QString::fromUtf8("Открыть файл"),
        QDir::currentPath(),
        "*.wav;*.mp3"
    );
    player_.setSource(QUrl::fromLocalFile(path));
    ui->lbl_melody->setText(QFileInfo(path).fileName());
}
