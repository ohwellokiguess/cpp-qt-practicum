#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QIntValidator>
#include "magic_horoscope.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->cb_month, &QComboBox::currentIndexChanged, this, &MainWindow::onCb_monthCurrentIndexChanged);
    connect(ui->sb_day, &QSpinBox::valueChanged, this, &MainWindow::onSb_dayValueChanged);
    connect(ui->rb_druid, &QRadioButton::toggled, this, &MainWindow::onRb_druidToggled);
    connect(ui->rb_zodiac, &QRadioButton::toggled, this, &MainWindow::onRb_zodiacToggled);
    connect(ui->cb_is_date, &QCheckBox::toggled, this, &MainWindow::onCb_is_dateToggled);
    connect(ui->rb_zoroastrian, &QRadioButton::toggled, this, &MainWindow::onRb_zoroastrianToggled);
    connect(ui->rb_eastern, &QRadioButton::toggled, this, &MainWindow::onRb_easternToggled);
    connect(ui->rb_tibetan, &QRadioButton::toggled, this, &MainWindow::onRb_tibetanToggled);
    connect(ui->le_year, &QLineEdit::textChanged, this, &MainWindow::onLe_yearTextChanged);
    ShowCalendar();
    ShowHoroscope();
}

MainWindow::~MainWindow()
{
    delete ui;
}

int DaysPerMonth(int month, int year) {
    if (month == 2) {
        if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
            return 28; // February in a leap year.
        } else {
            return 28; // February in a non-leap year.
        }
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30; // April, June, September, November have 30 days.
    } else {
        return 31; // All other months have 31 days.
    }
}

QString MainWindow::FormatEastern(int year) {
    return QString("%1 — это год %2. Стихия/цвет — %3")
        .arg(year, 4, 10, QChar('0'))
        .arg(GetAnimalForEasternCalendar(year))
        .arg(GetElementForEasternCalendar(year));

}

QString MainWindow::FormatTibetan(int year) {
    return QString("%1 — это год %2")
        .arg(year, 4, 10, QChar('0'))
        .arg(GetAnimalForTibetanCalendar(year));
}

QString MainWindow::FormatZoroastrian(int year) {
    return QString("%1 — это год %2")
        .arg(year, 4, 10, QChar('0'))
        .arg(GetAnimalForZoroastrianCalendar(year));
}

QString MainWindow::FormatZodiac(int day, int month, int year) {
    return QString("%1.%2 — ваш знак зодиака %3 по зодиакальному гороскопу")
        .arg(day, 2, 10, QChar('0'))
        .arg(month, 2, 10, QChar('0'))
        .arg(GetZodiac(day, month, year));
}

QString MainWindow::FormatDruid(int day, int month, int year) {
    return QString("%1.%2 — ваше тотемное дерево %3 по гороскопу друидов")
        .arg(day, 2, 10, QChar('0'))
        .arg(month, 2, 10, QChar('0'))
        .arg(GetTree(day, month, year));
}

void MainWindow::SetCalendar(QString text) {
    ui->lbl_calendar->setText(text);
}

void MainWindow::ShowCalendar() {
    if (ui->le_year->text().isEmpty()) {
        SetCalendar(QString("Введите год"));
        return;
    }
    int year = ui->le_year->text().toInt();

    if (ui->rb_eastern->isChecked()) {
        SetCalendar(FormatEastern(year));

    } else if (ui->rb_tibetan->isChecked()) {
        SetCalendar(FormatTibetan(year));

    } else if (ui->rb_zoroastrian->isChecked()) {
        SetCalendar(FormatZoroastrian(year));
    }
}

void MainWindow::SetHoroscope(QString text) {
    ui->lbl_horoscope->setText(text);
}

void MainWindow::ShowHoroscope() {
    if (!(ui->cb_is_date->isChecked())) {
        SetHoroscope(QString("Ввод даты отключён"));
        return;
    }

    int day = ui->sb_day->value();
    int month = ui->cb_month->currentIndex() + 1;
    int year = ui->le_year->text().toInt();

    if (day > DaysPerMonth(month, year)) {
        SetHoroscope(QString("Такой даты не существует"));
        return;
    }

    if (ui->rb_zodiac->isChecked()) {
        SetHoroscope(FormatZodiac(day, month, year));

    } else if (ui->rb_druid->isChecked()) {
        SetHoroscope(FormatDruid(day, month, year));
    }
}

void MainWindow::onLe_yearTextChanged(const QString) {
    ShowCalendar();
}

void MainWindow::onRb_tibetanToggled(bool checked) {
    ShowCalendar();
}

void MainWindow::onRb_easternToggled(bool checked) {
    ShowCalendar();
}

void MainWindow::onRb_zoroastrianToggled(bool checked) {
    ShowCalendar();
}

void MainWindow::onCb_is_dateToggled(bool checked) {
    ui->gb_horoscope->setEnabled(checked);
    ui->cb_month->setEnabled(checked);
    ui->sb_day->setEnabled(checked);
    ShowHoroscope();
}

void MainWindow::onRb_zodiacToggled(bool checked) {
    ShowHoroscope();
}

void MainWindow::onRb_druidToggled(bool checked) {
    ShowHoroscope();
}

void MainWindow::onSb_dayValueChanged(int arg1) {
    ShowHoroscope();
}

void MainWindow::onCb_monthCurrentIndexChanged(int index) {
    ShowHoroscope();
}
