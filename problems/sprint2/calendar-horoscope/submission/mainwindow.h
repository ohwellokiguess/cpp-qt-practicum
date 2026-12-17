#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

enum class Calendar {
    kEastern,
    kTibetan,
    kZoroastrian
};

enum class Horoscope {
    kZodiac,
    kDruid
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QString FormatEastern(int year);
    QString FormatTibetan(int year);
    QString FormatZoroastrian(int year);

    QString FormatZodiac(int day, int month, int year);
    QString FormatDruid(int day, int month, int year);

    void SetCalendar(QString text);
    void ShowCalendar();

    void SetHoroscope(QString text);
    void ShowHoroscope();

private slots:

    void onLe_yearTextChanged(const QString);

    void onRb_tibetanToggled(bool checked);

    void onRb_easternToggled(bool checked);

    void onRb_zoroastrianToggled(bool checked);


    void onCb_is_dateToggled(bool checked);

    void onRb_zodiacToggled(bool checked);

    void onRb_druidToggled(bool checked);

    void onSb_dayValueChanged(int arg1);

    void onCb_monthCurrentIndexChanged(int index);

private:
    Ui::MainWindow *ui;
    Calendar calendar_ = Calendar::kEastern;
    Horoscope horoscope_ = Horoscope::kZodiac;
};
#endif // MAINWINDOW_H
