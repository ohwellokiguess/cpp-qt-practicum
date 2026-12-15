#ifndef IMAGEWIMDOW_H
#define IMAGEWIMDOW_H
#include <QLabel>

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class ImageWimdow;
}
QT_END_NAMESPACE

class ImageWimdow : public QMainWindow {
    Q_OBJECT

public:
    explicit ImageWimdow(QWidget *parent = nullptr);
    ~ImageWimdow() override;

    void SetPixmap(QLabel* label_pix, const QString path);

private:
    Ui::ImageWimdow *ui;
};
#endif // IMAGEWIMDOW_H
