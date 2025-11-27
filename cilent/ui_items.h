/********************************************************************************
** Form generated from reading UI file 'items.ui'
**
** Created by: Qt User Interface Compiler version 5.12.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ITEMS_H
#define UI_ITEMS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_items
{
public:
    QLabel *food_id_label;
    QLabel *food_pic_label;
    QLabel *food_name_label;
    QLabel *food_kind_label;
    QLabel *food_price_label;
    QPushButton *add_btn;
    QPushButton *reduce_btn;
    QLabel *food_number_label;

    void setupUi(QWidget *items)
    {
        if (items->objectName().isEmpty())
            items->setObjectName(QString::fromUtf8("items"));
        items->resize(870, 100);
        food_id_label = new QLabel(items);
        food_id_label->setObjectName(QString::fromUtf8("food_id_label"));
        food_id_label->setGeometry(QRect(13, 1, 81, 101));
        food_id_label->setStyleSheet(QString::fromUtf8("font: 87 14pt \"Arial Black\";\n"
"background-color: rgba(247, 200, 135,120);"));
        food_id_label->setAlignment(Qt::AlignCenter);
        food_pic_label = new QLabel(items);
        food_pic_label->setObjectName(QString::fromUtf8("food_pic_label"));
        food_pic_label->setGeometry(QRect(110, 0, 131, 101));
        food_pic_label->setStyleSheet(QString::fromUtf8("font: 87 14pt \"Arial Black\";\n"
"background-color: rgba(247, 200, 135,60);"));
        food_pic_label->setAlignment(Qt::AlignCenter);
        food_name_label = new QLabel(items);
        food_name_label->setObjectName(QString::fromUtf8("food_name_label"));
        food_name_label->setGeometry(QRect(260, 0, 131, 101));
        food_name_label->setStyleSheet(QString::fromUtf8("font: 87 14pt \"Arial Black\";\n"
"background-color: rgba(247, 200, 135,40);"));
        food_name_label->setAlignment(Qt::AlignCenter);
        food_kind_label = new QLabel(items);
        food_kind_label->setObjectName(QString::fromUtf8("food_kind_label"));
        food_kind_label->setGeometry(QRect(410, 0, 131, 101));
        food_kind_label->setStyleSheet(QString::fromUtf8("font: 87 14pt \"Arial Black\";\n"
"background-color: rgba(247, 200, 135,100);"));
        food_kind_label->setAlignment(Qt::AlignCenter);
        food_price_label = new QLabel(items);
        food_price_label->setObjectName(QString::fromUtf8("food_price_label"));
        food_price_label->setGeometry(QRect(560, 0, 81, 101));
        food_price_label->setStyleSheet(QString::fromUtf8("font: 87 14pt \"Arial Black\";\n"
"background-color: rgba(247, 200, 135,90);"));
        food_price_label->setAlignment(Qt::AlignCenter);
        add_btn = new QPushButton(items);
        add_btn->setObjectName(QString::fromUtf8("add_btn"));
        add_btn->setGeometry(QRect(740, 10, 80, 41));
        reduce_btn = new QPushButton(items);
        reduce_btn->setObjectName(QString::fromUtf8("reduce_btn"));
        reduce_btn->setGeometry(QRect(740, 50, 80, 41));
        food_number_label = new QLabel(items);
        food_number_label->setObjectName(QString::fromUtf8("food_number_label"));
        food_number_label->setGeometry(QRect(650, 0, 71, 101));
        food_number_label->setStyleSheet(QString::fromUtf8("font: 87 14pt \"Arial Black\";\n"
"background-color: rgba(247, 200, 135,50);"));
        food_number_label->setAlignment(Qt::AlignCenter);

        retranslateUi(items);

        QMetaObject::connectSlotsByName(items);
    } // setupUi

    void retranslateUi(QWidget *items)
    {
        items->setWindowTitle(QApplication::translate("items", "Form", nullptr));
        food_id_label->setText(QApplication::translate("items", "ID", nullptr));
        food_pic_label->setText(QApplication::translate("items", "\345\233\276\347\211\207", nullptr));
        food_name_label->setText(QApplication::translate("items", "\345\220\215\345\255\227", nullptr));
        food_kind_label->setText(QApplication::translate("items", "\347\247\215\347\261\273", nullptr));
        food_price_label->setText(QApplication::translate("items", "\344\273\267\346\240\274", nullptr));
        add_btn->setText(QApplication::translate("items", "+", nullptr));
        reduce_btn->setText(QApplication::translate("items", "\357\274\215", nullptr));
        food_number_label->setText(QApplication::translate("items", "\346\225\260\351\207\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class items: public Ui_items {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ITEMS_H
