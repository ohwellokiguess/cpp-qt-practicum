#include "imagewimdow.h"
#include "ui_imagewimdow.h"

ImageWimdow::ImageWimdow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ImageWimdow) {
    ui->setupUi(this);
    // Сохраним путь в переменную.
    QString absolute_path_file = "E:/меморис/100ANDRO/DSC_0076";

    // Вызываем созданный ранее метод.
    SetPixmap(ui->lbl_pixmap, absolute_path_file);
}

ImageWimdow::~ImageWimdow() {
    delete ui;
}

void ImageWimdow::SetPixmap(QLabel *label_pix, const QString path) {
    QPixmap pix{path};

    // Убедимся, что изображение загрузилось.
    Q_ASSERT(!pix.isNull());

    label_pix->setPixmap(pix);
}
