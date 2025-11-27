/********************************************************************************
** Form generated from reading UI file 'ordler.ui'
**
** Created by: Qt User Interface Compiler version 5.12.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ORDLER_H
#define UI_ORDLER_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ordler
{
public:
    QWidget *centralwidget;
    QLabel *label_time;
    QLabel *label_Weather;
    QLabel *label_3;
    QWidget *widget;
    QPushButton *flush_btn;
    QPushButton *sever_btn;
    QPushButton *order_list_btn;
    QPushButton *pay_btn;
    QPushButton *exit_btn;
    QPushButton *soup_btn;
    QPushButton *huncai_btn;
    QPushButton *vegtble_btn;
    QPushButton *milk_btn;
    QPushButton *noddles_btn;
    QPushButton *rice_btn;
    QLabel *label_4;
    QPushButton *dk_btn;
    QListWidget *food_listWidget;

    void setupUi(QMainWindow *ordler)
    {
        if (ordler->objectName().isEmpty())
            ordler->setObjectName(QString::fromUtf8("ordler"));
        ordler->resize(1024, 600);
        ordler->setStyleSheet(QString::fromUtf8("QMainWindow{background-image: url(:/image/image4.png);}"));
        centralwidget = new QWidget(ordler);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        label_time = new QLabel(centralwidget);
        label_time->setObjectName(QString::fromUtf8("label_time"));
        label_time->setGeometry(QRect(10, 0, 141, 51));
        label_time->setStyleSheet(QString::fromUtf8("font: 15pt \"Agency FB\";"));
        label_Weather = new QLabel(centralwidget);
        label_Weather->setObjectName(QString::fromUtf8("label_Weather"));
        label_Weather->setGeometry(QRect(180, 0, 101, 51));
        label_Weather->setStyleSheet(QString::fromUtf8("font: 15pt \"Agency FB\";"));
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(300, -10, 391, 61));
        label_3->setStyleSheet(QString::fromUtf8("font: 30pt \"Agency FB\";"));
        label_3->setAlignment(Qt::AlignCenter);
        widget = new QWidget(centralwidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(0, 50, 121, 541));
        widget->setStyleSheet(QString::fromUtf8("#widget {\n"
"    background-color: rgba(247, 200, 135, 50)\n"
"}"));
        flush_btn = new QPushButton(widget);
        flush_btn->setObjectName(QString::fromUtf8("flush_btn"));
        flush_btn->setGeometry(QRect(0, 0, 121, 81));
        flush_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon;
        icon.addFile(QString::fromUtf8("../../../image/gx.png"), QSize(), QIcon::Normal, QIcon::Off);
        flush_btn->setIcon(icon);
        flush_btn->setIconSize(QSize(64, 64));
        sever_btn = new QPushButton(widget);
        sever_btn->setObjectName(QString::fromUtf8("sever_btn"));
        sever_btn->setGeometry(QRect(0, 90, 121, 150));
        sever_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/image/image12.png"), QSize(), QIcon::Normal, QIcon::Off);
        sever_btn->setIcon(icon1);
        sever_btn->setIconSize(QSize(50, 50));
        order_list_btn = new QPushButton(widget);
        order_list_btn->setObjectName(QString::fromUtf8("order_list_btn"));
        order_list_btn->setGeometry(QRect(0, 240, 121, 150));
        order_list_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/image/image13.png"), QSize(), QIcon::Normal, QIcon::Off);
        order_list_btn->setIcon(icon2);
        order_list_btn->setIconSize(QSize(50, 50));
        pay_btn = new QPushButton(widget);
        pay_btn->setObjectName(QString::fromUtf8("pay_btn"));
        pay_btn->setGeometry(QRect(0, 390, 121, 150));
        pay_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/image/image17.png"), QSize(), QIcon::Normal, QIcon::Off);
        pay_btn->setIcon(icon3);
        pay_btn->setIconSize(QSize(50, 50));
        exit_btn = new QPushButton(centralwidget);
        exit_btn->setObjectName(QString::fromUtf8("exit_btn"));
        exit_btn->setGeometry(QRect(920, 5, 81, 41));
        exit_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/image/image16.png"), QSize(), QIcon::Normal, QIcon::Off);
        exit_btn->setIcon(icon4);
        exit_btn->setIconSize(QSize(36, 36));
        soup_btn = new QPushButton(centralwidget);
        soup_btn->setObjectName(QString::fromUtf8("soup_btn"));
        soup_btn->setGeometry(QRect(860, 50, 145, 81));
        soup_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/image/image9.png"), QSize(), QIcon::Normal, QIcon::Off);
        soup_btn->setIcon(icon5);
        soup_btn->setIconSize(QSize(64, 64));
        huncai_btn = new QPushButton(centralwidget);
        huncai_btn->setObjectName(QString::fromUtf8("huncai_btn"));
        huncai_btn->setGeometry(QRect(131, 50, 145, 81));
        huncai_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/image/image7.png"), QSize(), QIcon::Normal, QIcon::Off);
        huncai_btn->setIcon(icon6);
        huncai_btn->setIconSize(QSize(100, 100));
        vegtble_btn = new QPushButton(centralwidget);
        vegtble_btn->setObjectName(QString::fromUtf8("vegtble_btn"));
        vegtble_btn->setGeometry(QRect(277, 50, 145, 81));
        vegtble_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/image/sc.png"), QSize(), QIcon::Normal, QIcon::Off);
        vegtble_btn->setIcon(icon7);
        vegtble_btn->setIconSize(QSize(64, 64));
        milk_btn = new QPushButton(centralwidget);
        milk_btn->setObjectName(QString::fromUtf8("milk_btn"));
        milk_btn->setGeometry(QRect(714, 50, 145, 81));
        milk_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/image/image8.png"), QSize(), QIcon::Normal, QIcon::Off);
        milk_btn->setIcon(icon8);
        milk_btn->setIconSize(QSize(64, 64));
        noddles_btn = new QPushButton(centralwidget);
        noddles_btn->setObjectName(QString::fromUtf8("noddles_btn"));
        noddles_btn->setGeometry(QRect(568, 50, 145, 81));
        noddles_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/image/image10.png"), QSize(), QIcon::Normal, QIcon::Off);
        noddles_btn->setIcon(icon9);
        noddles_btn->setIconSize(QSize(64, 64));
        rice_btn = new QPushButton(centralwidget);
        rice_btn->setObjectName(QString::fromUtf8("rice_btn"));
        rice_btn->setGeometry(QRect(423, 50, 145, 81));
        rice_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/image/image11.png"), QSize(), QIcon::Normal, QIcon::Off);
        rice_btn->setIcon(icon10);
        rice_btn->setIconSize(QSize(64, 64));
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(610, 10, 31, 31));
        label_4->setStyleSheet(QString::fromUtf8("background-image: url(:/image/image00.png);"));
        dk_btn = new QPushButton(centralwidget);
        dk_btn->setObjectName(QString::fromUtf8("dk_btn"));
        dk_btn->setGeometry(QRect(870, 10, 31, 31));
        dk_btn->setStyleSheet(QString::fromUtf8("background-image: url(:/image/dk.png);\n"
"font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        food_listWidget = new QListWidget(centralwidget);
        food_listWidget->setObjectName(QString::fromUtf8("food_listWidget"));
        food_listWidget->setGeometry(QRect(130, 140, 871, 451));
        ordler->setCentralWidget(centralwidget);

        retranslateUi(ordler);

        QMetaObject::connectSlotsByName(ordler);
    } // setupUi

    void retranslateUi(QMainWindow *ordler)
    {
        ordler->setWindowTitle(QApplication::translate("ordler", "MainWindow", nullptr));
        label_time->setText(QString());
        label_Weather->setText(QString());
        label_3->setText(QApplication::translate("ordler", "\347\202\271\351\244\220\347\263\273\347\273\237", nullptr));
        flush_btn->setText(QString());
        sever_btn->setText(QApplication::translate("ordler", "\346\234\215\345\212\241", nullptr));
        order_list_btn->setText(QApplication::translate("ordler", "\350\256\242\345\215\225", nullptr));
        pay_btn->setText(QApplication::translate("ordler", "\344\273\230\346\254\276", nullptr));
        exit_btn->setText(QString());
        soup_btn->setText(QApplication::translate("ordler", "\346\261\244\347\261\273", nullptr));
        huncai_btn->setText(QApplication::translate("ordler", "\350\215\244\350\217\234", nullptr));
        vegtble_btn->setText(QApplication::translate("ordler", "\350\224\254\350\217\234", nullptr));
        milk_btn->setText(QApplication::translate("ordler", "\351\245\256\346\226\231", nullptr));
        noddles_btn->setText(QApplication::translate("ordler", "\351\235\242\351\243\237", nullptr));
        rice_btn->setText(QApplication::translate("ordler", "\347\202\222\351\245\255", nullptr));
        label_4->setText(QString());
        dk_btn->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class ordler: public Ui_ordler {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ORDLER_H
