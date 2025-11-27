/********************************************************************************
** Form generated from reading UI file 'pay_for.ui'
**
** Created by: Qt User Interface Compiler version 5.12.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PAY_FOR_H
#define UI_PAY_FOR_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_pay_for
{
public:
    QWidget *centralwidget;
    QLabel *label;
    QLabel *label_2;
    QPushButton *already_pay_for;
    QPushButton *cancel_pay_for;

    void setupUi(QMainWindow *pay_for)
    {
        if (pay_for->objectName().isEmpty())
            pay_for->setObjectName(QString::fromUtf8("pay_for"));
        pay_for->resize(254, 326);
        pay_for->setStyleSheet(QString::fromUtf8("border-color: rgb(255, 23, 38);"));
        centralwidget = new QWidget(pay_for);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        label = new QLabel(centralwidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(10, 10, 230, 250));
        label->setStyleSheet(QString::fromUtf8("background-image: url(:/image/IMG_5967.JPG);"));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(100, 20, 51, 16));
        label_2->setStyleSheet(QString::fromUtf8("font: 12pt \"Agency FB\";\n"
"font: 12pt \"MS Reference Sans Serif\";"));
        already_pay_for = new QPushButton(centralwidget);
        already_pay_for->setObjectName(QString::fromUtf8("already_pay_for"));
        already_pay_for->setGeometry(QRect(10, 280, 71, 31));
        cancel_pay_for = new QPushButton(centralwidget);
        cancel_pay_for->setObjectName(QString::fromUtf8("cancel_pay_for"));
        cancel_pay_for->setGeometry(QRect(170, 280, 71, 31));
        pay_for->setCentralWidget(centralwidget);

        retranslateUi(pay_for);

        QMetaObject::connectSlotsByName(pay_for);
    } // setupUi

    void retranslateUi(QMainWindow *pay_for)
    {
        pay_for->setWindowTitle(QApplication::translate("pay_for", "MainWindow", nullptr));
        label->setText(QString());
        label_2->setText(QApplication::translate("pay_for", "12.5\345\205\203", nullptr));
        already_pay_for->setText(QApplication::translate("pay_for", "\345\267\262\346\224\257\344\273\230", nullptr));
        cancel_pay_for->setText(QApplication::translate("pay_for", "\345\217\226\346\266\210\346\224\257\344\273\230", nullptr));
    } // retranslateUi

};

namespace Ui {
    class pay_for: public Ui_pay_for {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PAY_FOR_H
