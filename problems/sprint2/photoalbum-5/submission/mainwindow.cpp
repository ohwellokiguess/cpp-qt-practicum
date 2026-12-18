#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDir>
#include <QMessageBox>

// Функция подгоняет изображение под нужный размер окна.
[[nodiscard("Не игнорируйте результат функции")]] QPixmap ResizeImgToFit(const QPixmap &src, int window_width, int window_height) {
    int img_w = src.width();
    int img_h = src.height();

    double w_ratio = double(img_w) / window_width;
    double h_ratio = double(img_h) / window_height;

    if (h_ratio > w_ratio) {
        return src.scaledToWidth(window_width);
    } else {
        return src.scaledToHeight(window_height);
    }
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    ui->menuBar->hide();
    setWindowFlags(windowFlags().setFlag(Qt::WindowStaysOnTopHint, true));

    this->setContextMenuPolicy(Qt::CustomContextMenu);

    connect(ui->btn_right, &QPushButton::clicked, this, &MainWindow::onBtn_rightClicked);
    connect(ui->btn_left, &QPushButton::clicked, this, &MainWindow::onBtn_leftClicked);
    connect(this, &QMainWindow::customContextMenuRequested, this, &MainWindow::slotCustomMenuRequested);
    connect(ui->action_up_windows, &QAction::triggered, this, &MainWindow::slotAboveAllWindows);
    connect(ui->action_choose_dir, &QAction::triggered, this, &MainWindow::slotSetFolder);
    connect(ui->action_use_resources, &QAction::triggered, this, &MainWindow::slotSetResourceFolder);
    connect(ui->action_close, &QAction::triggered, this, &MainWindow::slotClose);

    connect(ui->action_1sec, &QAction::toggled, this, &MainWindow::slotTimer1sec);
    connect(ui->action_5sec, &QAction::toggled, this, &MainWindow::slotTimer5sec);
    connect(ui->action_10sec, &QAction::toggled, this, &MainWindow::slotTimer10sec);
    connect(ui->action_0sec, &QAction::toggled, this, &MainWindow::slotTimerStop);

    connect(&timer_, &prac::QTimer::timeout, this, &MainWindow::OnTimeOut);

    SetFolder(":/cats/images");
    FitImage();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::SetPixmap(const QString path) {
    active_pixmap = QPixmap(path);
    lbl_new_.setPixmap(active_pixmap);
}

void MainWindow::SetFolder(const QString &path) {

    current_folder_ = path;
    if (QDir(current_folder_).isEmpty()) {
        ui->btn_left->setDisabled(true);
        ui->btn_right->setDisabled(true);
        lbl_new_.clear();
        return;
    }

    cur_file_index_ = 0;
    SetPixmap(GetCurrentFile());
    UpdateEnabled();
}

void MainWindow::FitImage() {
    Q_ASSERT(!active_pixmap.isNull());

    QPixmap scaled_pixmap = ResizeImgToFit(active_pixmap, width(), height());

    lbl_new_.setPixmap(scaled_pixmap);
    lbl_new_.resize(scaled_pixmap.width(), scaled_pixmap.height());

    int lbl_x = (width() - scaled_pixmap.width()) / 2; // Координата x.
    int lbl_y = (height() - scaled_pixmap.height()) / 2; // Координата y.

    lbl_new_.move(lbl_x, lbl_y);

}

QString MainWindow::GetCurrentFile() {
    QDir dir(current_folder_);
    QStringList list = dir.entryList();

    int qty_img = int(list.size());

    int file_index = std::min(cur_file_index_, qty_img - 1);
    file_index = std::max(0, file_index);

    return dir.filePath(list[file_index]);
}

bool MainWindow::HasImage() {

    QDir dir(current_folder_);
    QStringList list = dir.entryList();

    for (QString file_name : list) {
        QPixmap pix_map{dir.filePath(file_name)};
        if (pix_map.isNull()) {
            continue;
        }
        return true;
    }
    return false;
}

void MainWindow::UpdateEnabled() {

    QDir dir(current_folder_);
    QList list = dir.entryList();

    int qty_img = list.size();

    ui->btn_left->setEnabled(cur_file_index_ > 0);

    ui->btn_right->setEnabled(cur_file_index_ < qty_img - 1);
}

void MainWindow::SetTimer(int ms) {
    timer_.start(ms);
}

void MainWindow::OnTimeOut() {
    if (cur_file_index_ == QDir(current_folder_).entryList().size() - 1) {
        cur_file_index_ = 0;
    } else {
        cur_file_index_ += 1;
    }
    SetPixmap(GetCurrentFile());
    FitImage();
    UpdateEnabled();
}

void MainWindow::resizeEvent(QResizeEvent *) {
    FitImage();
}

void MainWindow::onBtn_leftClicked() {
    timer_.stop();
    cur_file_index_ -= 1;
    SetPixmap(GetCurrentFile());
    FitImage();
    UpdateEnabled();
}

void MainWindow::onBtn_rightClicked() {
    cur_file_index_ += 1;
    SetPixmap(GetCurrentFile());
    FitImage();
    UpdateEnabled();
}

void MainWindow::slotCustomMenuRequested(QPoint pos) {
    ui->menu->popup(this->mapToGlobal(pos));
}

void MainWindow::slotAboveAllWindows() {
    if (windowFlags().testFlags(Qt::WindowStaysOnTopHint)) {
        setWindowFlags(windowFlags().setFlag(Qt::WindowStaysOnTopHint, false));
    } else {
        setWindowFlags(windowFlags().setFlag(Qt::WindowStaysOnTopHint, true));
    }
    show();
    // QMessageBox::information(this, "", QString::number(windowFlags().testFlags(Qt::WindowStaysOnTopHint)));
}

void MainWindow::slotSetFolder() {
    QString path = prac::QFileDialog::getExistingDirectory(this, QString("Открыть папку"), QDir::currentPath(), QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    SetFolder(path);


    if (!HasImage()) {
        ui->btn_left->setDisabled(true);
        ui->btn_right->setDisabled(true);
        lbl_new_.clear();
        return;
    }
    FitImage();
    // QMessageBox::information(this, "", QDir(current_folder_).entryList().join("\n"));
}

void MainWindow::slotSetResourceFolder() {
    SetFolder(":/cats/images");
    FitImage();
    // QMessageBox::information(this, "", QDir(current_folder_).entryList().join("\n"));
}

void MainWindow::slotClose() {
    close();
}

void MainWindow::slotTimer1sec(bool toggled) {
    if (toggled) {
        ui->action_0sec->setChecked(false);
        SetTimer(1000);
    } else {
        ui->action_0sec->setChecked(true);
    }
}

void MainWindow::slotTimer5sec(bool toggled) {
    if (toggled) {
        ui->action_0sec->setChecked(false);
        SetTimer(5000);
    } else {
        ui->action_0sec->setChecked(true);
    }
}

void MainWindow::slotTimer10sec(bool toggled) {
    if (toggled) {
        ui->action_0sec->setChecked(false);
        SetTimer(10000);
    } else {
        ui->action_0sec->setChecked(true);
    }
}

void MainWindow::slotTimerStop() {
    ui->action_1sec->setChecked(false);
    ui->action_5sec->setChecked(false);
    ui->action_10sec->setChecked(false);
    timer_.stop();
}
