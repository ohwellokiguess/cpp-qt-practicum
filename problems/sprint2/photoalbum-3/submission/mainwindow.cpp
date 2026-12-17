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
    connect(ui->btn_right, &QPushButton::clicked, this, &MainWindow::onBtn_rightClicked);
    connect(ui->btn_left, &QPushButton::clicked, this, &MainWindow::onBtn_leftClicked);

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
    QList list = dir.entryList();

    int qty_img = int(list.size());

    int file_index = std::min(cur_file_index_, qty_img - 1);
    file_index = std::max(0, file_index);

    return dir.filePath(list[file_index]);
}

void MainWindow::UpdateEnabled() {

    QDir dir(current_folder_);
    QList list = dir.entryList();

    int qty_img = list.size();

    ui->btn_left->setEnabled(cur_file_index_ > 0);

    ui->btn_right->setEnabled(cur_file_index_ < qty_img - 1);
}

void MainWindow::resizeEvent(QResizeEvent *) {
    FitImage();
}

void MainWindow::onBtn_leftClicked() {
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
