#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <prac/QFileDialog>
#include <prac/QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void SetPixmap(const QString path);
    void SetFolder(const QString& path);

    void FitImage();

    QString GetCurrentFile();
    bool HasImage();

    void UpdateEnabled();

    void SetTimer(int ms);

    void OnTimeOut();


private slots:
    void onBtn_leftClicked();
    void onBtn_rightClicked();
    void slotCustomMenuRequested(QPoint pos);
    void slotAboveAllWindows();
    void slotSetFolder();
    void slotSetResourceFolder();
    void slotClose();

    void slotTimer1sec(bool toggled);
    void slotTimer5sec(bool toggled);
    void slotTimer10sec(bool toggled);
    void slotTimerStop();

private:
    void resizeEvent(QResizeEvent *event) override;

private:
    Ui::MainWindow *ui;
    QPixmap active_pixmap;
    QLabel lbl_new_{this};
    QString current_folder_;
    int cur_file_index_ = 0;
    prac::QTimer timer_{this};
};
#endif // MAINWINDOW_H
