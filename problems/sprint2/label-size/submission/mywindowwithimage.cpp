#include "mywindowwithimage.h"
#include "ui_mywindowwithimage.h"

#include <QDir>
#include <QFileInfo>

#include <QtGlobal>

// Специальная магия для получения пути изображения.
#define MACRO_TO_STR_INNER(x) #x
#define MACRO_TO_STR(x) MACRO_TO_STR_INNER(x)

MyWindowWithImage::MyWindowWithImage(QWidget *parent) : QMainWindow(parent), ui(new Ui::MyWindowWithImage) {
    ui->setupUi(this);

    // Получим изображение из переменной, которую задали в .pro-файле.
    // Не делайте так в реальных программах.
    QString image_path = MACRO_TO_STR(ILOVEQT_IMAGE_FULL_PATH);
    SetPixmap(ui->lbl_pixmap, image_path);
}

MyWindowWithImage::~MyWindowWithImage() {
    delete ui;
}

void MyWindowWithImage::SetPixmap(QLabel *label_pix, const QString path) {
    QPixmap pix(path);
    Q_ASSERT(!pix.isNull());
    label_pix->setPixmap(pix);
    FitToImage(ui->lbl_pixmap);
    label_pix->show();
}

void MyWindowWithImage::FitToImage(QLabel *label) {
    label->move(0, 0);
    QPixmap pixmap = label->pixmap();
    setFixedSize(pixmap.width(), pixmap.height());
    label->setFixedSize(pixmap.width(), pixmap.height());
}
