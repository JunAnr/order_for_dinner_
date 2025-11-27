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
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_start
{
public:
    QWidget *centralwidget;
    QPushButton *Login;
    QWidget *widget;
    QPushButton *Sure;
    QLabel *label_3;
    QLabel *label_4;
    QLineEdit *admin_pswd;
    QLabel *label_6;
    QLabel *label_time;
    QLabel *label_Weather;

    void setupUi(QMainWindow *start)
    {
        if (start->objectName().isEmpty())
            start->setObjectName(QString::fromUtf8("start"));
        start->resize(1024, 600);
        start->setStyleSheet(QString::fromUtf8("QMainWindow{background-image: url(:/image/image2.png);}"));
        centralwidget = new QWidget(start);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        Login = new QPushButton(centralwidget);
        Login->setObjectName(QString::fromUtf8("Login"));
        Login->setGeometry(QRect(420, 250, 181, 51));
        Login->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,20);"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/image/image666.png"), QSize(), QIcon::Normal, QIcon::Off);
        Login->setIcon(icon);
        Login->setIconSize(QSize(32, 32));
        widget = new QWidget(centralwidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(250, 40, 531, 491));
        widget->setStyleSheet(QString::fromUtf8("Widget{background-color: rgba(255, 255, 255,128);}"));
        Sure = new QPushButton(widget);
        Sure->setObjectName(QString::fromUtf8("Sure"));
        Sure->setGeometry(QRect(140, 350, 271, 51));
        Sure->setStyleSheet(QString::fromUtf8("font: 18pt \"Agency FB\";"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/image/image26.png"), QSize(), QIcon::Normal, QIcon::Off);
        Sure->setIcon(icon1);
        Sure->setIconSize(QSize(32, 32));
        label_3 = new QLabel(widget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(50, 210, 91, 61));
        label_3->setStyleSheet(QString::fromUtf8("font: 28pt \"Arial Rounded MT Bold\";"));
        label_3->setAlignment(Qt::AlignCenter);
        label_4 = new QLabel(widget);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(50, 20, 441, 121));
        label_4->setStyleSheet(QString::fromUtf8("font: 28pt \"Agency FB\";\n"
"font: 36pt \"Agency FB\";\n"
"QLabel{background-color: rgba(255, 255,255,128);}"));
        label_4->setAlignment(Qt::AlignCenter);
        admin_pswd = new QLineEdit(widget);
        admin_pswd->setObjectName(QString::fromUtf8("admin_pswd"));
        admin_pswd->setGeometry(QRect(140, 210, 271, 61));
        admin_pswd->setStyleSheet(QString::fromUtf8("QLineEdit{background-color: rgba(240, 240, 240,128);}\n"
"font: 22pt \"Agency FB\";"));
        admin_pswd->setEchoMode(QLineEdit::Password);
        label_6 = new QLabel(widget);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(420, 210, 61, 61));
        label_6->setStyleSheet(QString::fromUtf8("background-image: url(:/image/imge124.png);"));
        label_6->setAlignment(Qt::AlignCenter);
        label_time = new QLabel(centralwidget);
        label_time->setObjectName(QString::fromUtf8("label_time"));
        label_time->setGeometry(QRect(10, 10, 101, 41));
        label_time->setStyleSheet(QString::fromUtf8("font: 12pt \"Agency FB\";"));
        label_time->setAlignment(Qt::AlignCenter);
        label_Weather = new QLabel(centralwidget);
        label_Weather->setObjectName(QString::fromUtf8("label_Weather"));
        label_Weather->setGeometry(QRect(140, 10, 91, 41));
        label_Weather->setStyleSheet(QString::fromUtf8("font: 12pt \"Agency FB\";"));
        label_Weather->setAlignment(Qt::AlignCenter);
        start->setCentralWidget(centralwidget);

        retranslateUi(start);

        QMetaObject::connectSlotsByName(start);
    } // setupUi

    void retranslateUi(QMainWindow *start)
    {
        start->setWindowTitle(QApplication::translate("start", "start", nullptr));
        Login->setText(QApplication::translate("start", "\347\231\273\345\275\225", nullptr));
        Sure->setText(QApplication::translate("start", "\347\241\256\345\256\232", nullptr));
        label_3->setText(QApplication::translate("start", "\345\257\206\347\240\201:", nullptr));
        label_4->setText(QApplication::translate("start", "\351\244\220\345\216\205\350\256\242\345\215\225\347\256\241\347\220\206\347\263\273\347\273\237", nullptr));
        admin_pswd->setText(QString());
        label_6->setText(QString());
        label_time->setText(QString());
        label_Weather->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class start: public Ui_start {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_START_H
