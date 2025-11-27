/********************************************************************************
** Form generated from reading UI file 'add_kind.ui'
**
** Created by: Qt User Interface Compiler version 5.12.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADD_KIND_H
#define UI_ADD_KIND_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Add_kind
{
public:
    QWidget *centralwidget;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_5;
    QLineEdit *name;
    QLineEdit *price;
    QPushButton *submit;
    QPushButton *cancel;
    QPushButton *choce_pic;
    QComboBox *comboBox;

    void setupUi(QMainWindow *Add_kind)
    {
        if (Add_kind->objectName().isEmpty())
            Add_kind->setObjectName(QString::fromUtf8("Add_kind"));
        Add_kind->resize(200, 250);
        Add_kind->setStyleSheet(QString::fromUtf8("background-image: url(:/image/image2.png);"));
        centralwidget = new QWidget(Add_kind);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        centralwidget->setStyleSheet(QString::fromUtf8("background-color: rgba(247, 200, 135,20);"));
        label = new QLabel(centralwidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(10, 50, 54, 21));
        label->setStyleSheet(QString::fromUtf8("font: 8pt \"Agency FB\";\n"
"font: 11pt \"Agency FB\";"));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(10, 90, 54, 21));
        label_2->setStyleSheet(QString::fromUtf8("font: 8pt \"Agency FB\";\n"
"font: 11pt \"Agency FB\";"));
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(10, 120, 54, 21));
        label_3->setStyleSheet(QString::fromUtf8("font: 8pt \"Agency FB\";\n"
"font: 11pt \"Agency FB\";"));
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(50, 10, 101, 21));
        label_5->setStyleSheet(QString::fromUtf8("font: 75 18pt \"Agency FB\";\n"
""));
        name = new QLineEdit(centralwidget);
        name->setObjectName(QString::fromUtf8("name"));
        name->setGeometry(QRect(50, 90, 113, 20));
        price = new QLineEdit(centralwidget);
        price->setObjectName(QString::fromUtf8("price"));
        price->setGeometry(QRect(50, 125, 113, 20));
        submit = new QPushButton(centralwidget);
        submit->setObjectName(QString::fromUtf8("submit"));
        submit->setGeometry(QRect(10, 200, 61, 23));
        cancel = new QPushButton(centralwidget);
        cancel->setObjectName(QString::fromUtf8("cancel"));
        cancel->setGeometry(QRect(130, 200, 61, 23));
        choce_pic = new QPushButton(centralwidget);
        choce_pic->setObjectName(QString::fromUtf8("choce_pic"));
        choce_pic->setGeometry(QRect(50, 160, 111, 23));
        comboBox = new QComboBox(centralwidget);
        comboBox->setObjectName(QString::fromUtf8("comboBox"));
        comboBox->setGeometry(QRect(50, 50, 113, 20));
        Add_kind->setCentralWidget(centralwidget);

        retranslateUi(Add_kind);

        QMetaObject::connectSlotsByName(Add_kind);
    } // setupUi

    void retranslateUi(QMainWindow *Add_kind)
    {
        Add_kind->setWindowTitle(QApplication::translate("Add_kind", "MainWindow", nullptr));
        label->setText(QApplication::translate("Add_kind", "\350\217\234\347\261\273\357\274\232", nullptr));
        label_2->setText(QApplication::translate("Add_kind", "\350\217\234\345\220\215\357\274\232", nullptr));
        label_3->setText(QApplication::translate("Add_kind", "\344\273\267\346\240\274\357\274\232", nullptr));
        label_5->setText(QApplication::translate("Add_kind", "\346\267\273\345\212\240\350\217\234\345\223\201", nullptr));
        submit->setText(QApplication::translate("Add_kind", "\346\217\220\344\272\244", nullptr));
        cancel->setText(QApplication::translate("Add_kind", "\345\217\226\346\266\210", nullptr));
        choce_pic->setText(QApplication::translate("Add_kind", "\351\200\211\346\213\251\345\233\276\347\211\207", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Add_kind: public Ui_Add_kind {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADD_KIND_H
