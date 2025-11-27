/********************************************************************************
** Form generated from reading UI file 'start.ui'
**
** Created by: Qt User Interface Compiler version 5.12.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_START_H
#define UI_START_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_start
{
public:
    QWidget *centralwidget;
    QWidget *widget;
    QLabel *label_3;
    QPushButton *Sure_1;
    QLabel *label_5;
    QComboBox *comboBox_seat_number;
    QComboBox *comboBox_people_number;
    QLabel *label_7;
    QLabel *label_4;
    QLabel *label;
    QLabel *label_time;
    QLabel *label_Weather;
    QLabel *label_8;

    void setupUi(QMainWindow *start)
    {
        if (start->objectName().isEmpty())
            start->setObjectName(QString::fromUtf8("start"));
        start->resize(1024, 600);
        start->setStyleSheet(QString::fromUtf8("QMainWindow{background-image: url(:/image/image5.png);}"));
        centralwidget = new QWidget(start);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        widget = new QWidget(centralwidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(270, 90, 461, 411));
        widget->setStyleSheet(QString::fromUtf8("#widget {\n"
"    background-color: rgba(247, 200, 135, 28);\n"
"\n"
"}"));
        label_3 = new QLabel(widget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(30, 180, 111, 61));
        label_3->setStyleSheet(QString::fromUtf8("font: 28pt \"Arial Rounded MT Bold\";\n"
""));
        label_3->setAlignment(Qt::AlignCenter);
        Sure_1 = new QPushButton(widget);
        Sure_1->setObjectName(QString::fromUtf8("Sure_1"));
        Sure_1->setGeometry(QRect(140, 280, 221, 51));
        Sure_1->setStyleSheet(QString::fromUtf8("font: 18pt \"Agency FB\";"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/image/image26.png"), QSize(), QIcon::Normal, QIcon::Off);
        Sure_1->setIcon(icon);
        Sure_1->setIconSize(QSize(32, 32));
        label_5 = new QLabel(widget);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(30, 80, 111, 61));
        label_5->setStyleSheet(QString::fromUtf8("font: 28pt \"Arial Rounded MT Bold\";\n"
""));
        label_5->setAlignment(Qt::AlignCenter);
        comboBox_seat_number = new QComboBox(widget);
        comboBox_seat_number->addItem(QString());
        comboBox_seat_number->addItem(QString());
        comboBox_seat_number->addItem(QString());
        comboBox_seat_number->addItem(QString());
        comboBox_seat_number->addItem(QString());
        comboBox_seat_number->addItem(QString());
        comboBox_seat_number->addItem(QString());
        comboBox_seat_number->setObjectName(QString::fromUtf8("comboBox_seat_number"));
        comboBox_seat_number->setGeometry(QRect(140, 90, 221, 41));
        comboBox_seat_number->setMouseTracking(false);
        comboBox_seat_number->setStyleSheet(QString::fromUtf8("font: 20pt \"Arial Narrow\";\n"
"background-color: rgb(255, 255, 255);"));
        comboBox_people_number = new QComboBox(widget);
        comboBox_people_number->addItem(QString());
        comboBox_people_number->addItem(QString());
        comboBox_people_number->addItem(QString());
        comboBox_people_number->addItem(QString());
        comboBox_people_number->addItem(QString());
        comboBox_people_number->addItem(QString());
        comboBox_people_number->addItem(QString());
        comboBox_people_number->addItem(QString());
        comboBox_people_number->addItem(QString());
        comboBox_people_number->setObjectName(QString::fromUtf8("comboBox_people_number"));
        comboBox_people_number->setGeometry(QRect(140, 190, 221, 41));
        comboBox_people_number->setStyleSheet(QString::fromUtf8("font: 20pt \"Arial Narrow\";\n"
"background-color: rgb(255, 255, 255);"));
        label_7 = new QLabel(widget);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(380, 70, 61, 61));
        label_7->setStyleSheet(QString::fromUtf8("font: 28pt \"Arial Rounded MT Bold\";\n"
"background-image: url(:/image/image22.png);\n"
""));
        label_7->setAlignment(Qt::AlignCenter);
        label_4 = new QLabel(widget);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(370, 170, 61, 61));
        label_4->setStyleSheet(QString::fromUtf8("font: 28pt \"Arial Rounded MT Bold\";\n"
"background-image: url(:/image/image23.png);\n"
""));
        label_4->setAlignment(Qt::AlignCenter);
        label = new QLabel(centralwidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(340, 40, 361, 51));
        label->setStyleSheet(QString::fromUtf8("font: 36pt \"Agency FB\";"));
        label->setAlignment(Qt::AlignCenter);
        label_time = new QLabel(centralwidget);
        label_time->setObjectName(QString::fromUtf8("label_time"));
        label_time->setGeometry(QRect(10, 0, 201, 81));
        label_time->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";"));
        label_Weather = new QLabel(centralwidget);
        label_Weather->setObjectName(QString::fromUtf8("label_Weather"));
        label_Weather->setGeometry(QRect(160, 0, 101, 41));
        label_8 = new QLabel(centralwidget);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setGeometry(QRect(320, 40, 61, 61));
        label_8->setStyleSheet(QString::fromUtf8("font: 28pt \"Arial Rounded MT Bold\";\n"
"background-image: url(:/image/image27.png);\n"
""));
        label_8->setAlignment(Qt::AlignCenter);
        start->setCentralWidget(centralwidget);

        retranslateUi(start);

        QMetaObject::connectSlotsByName(start);
    } // setupUi

    void retranslateUi(QMainWindow *start)
    {
        start->setWindowTitle(QApplication::translate("start", "start", nullptr));
        label_3->setText(QApplication::translate("start", "\344\272\272\346\225\260\357\274\232", nullptr));
        Sure_1->setText(QApplication::translate("start", "\347\241\256\345\256\232", nullptr));
        label_5->setText(QApplication::translate("start", "\346\241\214\345\217\267\357\274\232", nullptr));
        comboBox_seat_number->setItemText(0, QApplication::translate("start", "\350\257\267\351\200\211\346\213\251\346\241\214\345\217\267~", nullptr));
        comboBox_seat_number->setItemText(1, QApplication::translate("start", "001\345\217\267", nullptr));
        comboBox_seat_number->setItemText(2, QApplication::translate("start", "002\345\217\267", nullptr));
        comboBox_seat_number->setItemText(3, QApplication::translate("start", "003\345\217\267", nullptr));
        comboBox_seat_number->setItemText(4, QApplication::translate("start", "004\345\217\267", nullptr));
        comboBox_seat_number->setItemText(5, QApplication::translate("start", "005\345\217\267", nullptr));
        comboBox_seat_number->setItemText(6, QApplication::translate("start", "006\345\217\267", nullptr));

        comboBox_people_number->setItemText(0, QApplication::translate("start", "\350\257\267\351\200\211\346\213\251\344\272\272\346\225\260~", nullptr));
        comboBox_people_number->setItemText(1, QApplication::translate("start", "1\344\272\272", nullptr));
        comboBox_people_number->setItemText(2, QApplication::translate("start", "2\344\272\272", nullptr));
        comboBox_people_number->setItemText(3, QApplication::translate("start", "3\344\272\272", nullptr));
        comboBox_people_number->setItemText(4, QApplication::translate("start", "4\344\272\272", nullptr));
        comboBox_people_number->setItemText(5, QApplication::translate("start", "5\344\272\272", nullptr));
        comboBox_people_number->setItemText(6, QApplication::translate("start", "6\344\272\272", nullptr));
        comboBox_people_number->setItemText(7, QApplication::translate("start", "7\344\272\272", nullptr));
        comboBox_people_number->setItemText(8, QApplication::translate("start", "8\344\272\272", nullptr));

        label_7->setText(QString());
        label_4->setText(QString());
        label->setText(QApplication::translate("start", "\347\202\271\351\244\220\345\256\242\346\210\267\347\253\257", nullptr));
        label_time->setText(QString());
        label_Weather->setText(QString());
        label_8->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class start: public Ui_start {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_START_H
