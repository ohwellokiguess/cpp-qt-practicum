/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label;
    QLineEdit *le_year;
    QGroupBox *gb_calendar;
    QHBoxLayout *horizontalLayout;
    QRadioButton *rb_tibetan;
    QRadioButton *rb_eastern;
    QRadioButton *rb_zoroastrian;
    QCheckBox *cb_is_date;
    QGroupBox *gb_horoscope;
    QHBoxLayout *horizontalLayout_2;
    QRadioButton *rb_zodiac;
    QRadioButton *rb_druid;
    QHBoxLayout *horizontalLayout_3;
    QSpinBox *sb_day;
    QComboBox *cb_month;
    QSpacerItem *verticalSpacer;
    QLabel *label_2;
    QLabel *lbl_calendar;
    QLabel *lbl_horoscope;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(577, 384);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label = new QLabel(centralwidget);
        label->setObjectName("label");

        horizontalLayout_4->addWidget(label);

        le_year = new QLineEdit(centralwidget);
        le_year->setObjectName("le_year");

        horizontalLayout_4->addWidget(le_year);


        verticalLayout->addLayout(horizontalLayout_4);

        gb_calendar = new QGroupBox(centralwidget);
        gb_calendar->setObjectName("gb_calendar");
        horizontalLayout = new QHBoxLayout(gb_calendar);
        horizontalLayout->setObjectName("horizontalLayout");
        rb_tibetan = new QRadioButton(gb_calendar);
        rb_tibetan->setObjectName("rb_tibetan");
        rb_tibetan->setChecked(true);

        horizontalLayout->addWidget(rb_tibetan);

        rb_eastern = new QRadioButton(gb_calendar);
        rb_eastern->setObjectName("rb_eastern");

        horizontalLayout->addWidget(rb_eastern);

        rb_zoroastrian = new QRadioButton(gb_calendar);
        rb_zoroastrian->setObjectName("rb_zoroastrian");

        horizontalLayout->addWidget(rb_zoroastrian);


        verticalLayout->addWidget(gb_calendar);

        cb_is_date = new QCheckBox(centralwidget);
        cb_is_date->setObjectName("cb_is_date");

        verticalLayout->addWidget(cb_is_date);

        gb_horoscope = new QGroupBox(centralwidget);
        gb_horoscope->setObjectName("gb_horoscope");
        gb_horoscope->setEnabled(false);
        horizontalLayout_2 = new QHBoxLayout(gb_horoscope);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        rb_zodiac = new QRadioButton(gb_horoscope);
        rb_zodiac->setObjectName("rb_zodiac");

        horizontalLayout_2->addWidget(rb_zodiac);

        rb_druid = new QRadioButton(gb_horoscope);
        rb_druid->setObjectName("rb_druid");

        horizontalLayout_2->addWidget(rb_druid);


        verticalLayout->addWidget(gb_horoscope);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        sb_day = new QSpinBox(centralwidget);
        sb_day->setObjectName("sb_day");
        sb_day->setEnabled(false);
        sb_day->setMaximum(31);
        sb_day->setValue(1);

        horizontalLayout_3->addWidget(sb_day);

        cb_month = new QComboBox(centralwidget);
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->addItem(QString());
        cb_month->setObjectName("cb_month");
        cb_month->setEnabled(false);

        horizontalLayout_3->addWidget(cb_month);


        verticalLayout->addLayout(horizontalLayout_3);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        lbl_calendar = new QLabel(centralwidget);
        lbl_calendar->setObjectName("lbl_calendar");

        verticalLayout->addWidget(lbl_calendar);

        lbl_horoscope = new QLabel(centralwidget);
        lbl_horoscope->setObjectName("lbl_horoscope");

        verticalLayout->addWidget(lbl_horoscope);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\232\320\260\320\273\320\265\320\275\320\264\320\260\321\200\320\270 \320\270 \320\263\320\276\321\200\320\276\321\201\320\272\320\276\320\277\321\213", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        gb_calendar->setTitle(QCoreApplication::translate("MainWindow", "GroupBox", nullptr));
        rb_tibetan->setText(QCoreApplication::translate("MainWindow", "RadioButton", nullptr));
        rb_eastern->setText(QCoreApplication::translate("MainWindow", "RadioButton", nullptr));
        rb_zoroastrian->setText(QCoreApplication::translate("MainWindow", "RadioButton", nullptr));
        cb_is_date->setText(QCoreApplication::translate("MainWindow", "CheckBox", nullptr));
        gb_horoscope->setTitle(QCoreApplication::translate("MainWindow", "GroupBox", nullptr));
        rb_zodiac->setText(QCoreApplication::translate("MainWindow", "RadioButton", nullptr));
        rb_druid->setText(QCoreApplication::translate("MainWindow", "RadioButton", nullptr));
        cb_month->setItemText(0, QCoreApplication::translate("MainWindow", "\320\257\320\275\320\262\320\260\321\200\321\214", nullptr));
        cb_month->setItemText(1, QCoreApplication::translate("MainWindow", "\320\244\320\265\320\262\321\200\320\260\320\273\321\214", nullptr));
        cb_month->setItemText(2, QCoreApplication::translate("MainWindow", "\320\234\320\260\321\200\321\202", nullptr));
        cb_month->setItemText(3, QCoreApplication::translate("MainWindow", "\320\220\320\277\321\200\320\265\320\273\321\214", nullptr));
        cb_month->setItemText(4, QCoreApplication::translate("MainWindow", "\320\234\320\260\320\271", nullptr));
        cb_month->setItemText(5, QCoreApplication::translate("MainWindow", "\320\230\321\216\320\275\321\214", nullptr));
        cb_month->setItemText(6, QCoreApplication::translate("MainWindow", "\320\230\321\216\320\273\321\214", nullptr));
        cb_month->setItemText(7, QCoreApplication::translate("MainWindow", "\320\220\320\262\320\263\321\203\321\201\321\202", nullptr));
        cb_month->setItemText(8, QCoreApplication::translate("MainWindow", "\320\241\320\265\320\275\321\202\321\217\320\261\321\200\321\214", nullptr));
        cb_month->setItemText(9, QCoreApplication::translate("MainWindow", "\320\236\320\272\321\202\321\217\320\261\321\200\321\214", nullptr));
        cb_month->setItemText(10, QCoreApplication::translate("MainWindow", "\320\235\320\276\321\217\320\261\321\200\321\214", nullptr));
        cb_month->setItemText(11, QCoreApplication::translate("MainWindow", "\320\224\320\265\320\272\320\260\320\261\321\200\321\214", nullptr));

        label_2->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        lbl_calendar->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        lbl_horoscope->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
