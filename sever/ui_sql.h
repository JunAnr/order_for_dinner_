/********************************************************************************
** Form generated from reading UI file 'sql.ui'
**
** Created by: Qt User Interface Compiler version 5.12.10
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SQL_H
#define UI_SQL_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SQL
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout_2;
    QWidget *Widget_TOP;
    QWidget *older_w;
    QPushButton *older_list;
    QPushButton *unship_older;
    QPushButton *older_find;
    QTableView *tableView_older;
    QPushButton *upgrade_btn;
    QLabel *label_time;
    QLabel *label_Weather;
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
    QPushButton *menu_manege;
    QPushButton *older_manege;
    QWidget *mune_w;
    QPushButton *Add_kind;
    QPushButton *delete_kind;
    QPushButton *find_kind;
    QPushButton *show_kind;
    QTableView *tableView_kind;

    void setupUi(QMainWindow *SQL)
    {
        if (SQL->objectName().isEmpty())
            SQL->setObjectName(QString::fromUtf8("SQL"));
        SQL->resize(1024, 600);
        SQL->setStyleSheet(QString::fromUtf8("QMainWindow{background-image: url(:/image/image3.png);}"));
        centralwidget = new QWidget(SQL);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        gridLayout_2 = new QGridLayout(centralwidget);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        Widget_TOP = new QWidget(centralwidget);
        Widget_TOP->setObjectName(QString::fromUtf8("Widget_TOP"));
        Widget_TOP->setStyleSheet(QString::fromUtf8(""));
        older_w = new QWidget(Widget_TOP);
        older_w->setObjectName(QString::fromUtf8("older_w"));
        older_w->setGeometry(QRect(40, 60, 940, 500));
        older_list = new QPushButton(older_w);
        older_list->setObjectName(QString::fromUtf8("older_list"));
        older_list->setGeometry(QRect(460, 10, 150, 51));
        older_list->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,100);"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/image/imege34.png"), QSize(), QIcon::Normal, QIcon::Off);
        older_list->setIcon(icon);
        unship_older = new QPushButton(older_w);
        unship_older->setObjectName(QString::fromUtf8("unship_older"));
        unship_older->setGeometry(QRect(610, 10, 150, 51));
        unship_older->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,120);"));
        unship_older->setIcon(icon);
        older_find = new QPushButton(older_w);
        older_find->setObjectName(QString::fromUtf8("older_find"));
        older_find->setGeometry(QRect(760, 10, 150, 51));
        older_find->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,140);"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/image/imege31.png"), QSize(), QIcon::Normal, QIcon::Off);
        older_find->setIcon(icon1);
        tableView_older = new QTableView(older_w);
        tableView_older->setObjectName(QString::fromUtf8("tableView_older"));
        tableView_older->setGeometry(QRect(20, 70, 891, 401));
        tableView_older->setStyleSheet(QString::fromUtf8(""));
        upgrade_btn = new QPushButton(older_w);
        upgrade_btn->setObjectName(QString::fromUtf8("upgrade_btn"));
        upgrade_btn->setGeometry(QRect(310, 10, 150, 51));
        upgrade_btn->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,150);"));
        upgrade_btn->setIcon(icon);
        label_time = new QLabel(Widget_TOP);
        label_time->setObjectName(QString::fromUtf8("label_time"));
        label_time->setGeometry(QRect(720, 10, 141, 41));
        label_time->setStyleSheet(QString::fromUtf8("font: 16pt \"Agency FB\";\n"
"background-color: rgb(255, 255, 255,0);"));
        label_time->setAlignment(Qt::AlignCenter);
        label_Weather = new QLabel(Widget_TOP);
        label_Weather->setObjectName(QString::fromUtf8("label_Weather"));
        label_Weather->setGeometry(QRect(890, 10, 81, 41));
        label_Weather->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255,0);\n"
"font: 16pt \"Agency FB\";"));
        label_Weather->setAlignment(Qt::AlignCenter);
        layoutWidget = new QWidget(Widget_TOP);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(40, -10, 296, 88));
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        menu_manege = new QPushButton(layoutWidget);
        menu_manege->setObjectName(QString::fromUtf8("menu_manege"));
        menu_manege->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,140);"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/image/imge36.png"), QSize(), QIcon::Normal, QIcon::Off);
        menu_manege->setIcon(icon2);

        gridLayout->addWidget(menu_manege, 0, 1, 1, 1);

        older_manege = new QPushButton(layoutWidget);
        older_manege->setObjectName(QString::fromUtf8("older_manege"));
        older_manege->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,120);"));
        older_manege->setIcon(icon);

        gridLayout->addWidget(older_manege, 0, 0, 1, 1);

        mune_w = new QWidget(Widget_TOP);
        mune_w->setObjectName(QString::fromUtf8("mune_w"));
        mune_w->setGeometry(QRect(40, 60, 940, 500));
        mune_w->setStyleSheet(QString::fromUtf8(""));
        Add_kind = new QPushButton(mune_w);
        Add_kind->setObjectName(QString::fromUtf8("Add_kind"));
        Add_kind->setGeometry(QRect(320, 10, 151, 51));
        Add_kind->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,40);"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/image/imege37.png"), QSize(), QIcon::Normal, QIcon::Off);
        Add_kind->setIcon(icon3);
        delete_kind = new QPushButton(mune_w);
        delete_kind->setObjectName(QString::fromUtf8("delete_kind"));
        delete_kind->setGeometry(QRect(470, 10, 151, 51));
        delete_kind->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,60);"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/image/imege39.png"), QSize(), QIcon::Normal, QIcon::Off);
        delete_kind->setIcon(icon4);
        find_kind = new QPushButton(mune_w);
        find_kind->setObjectName(QString::fromUtf8("find_kind"));
        find_kind->setGeometry(QRect(620, 10, 151, 51));
        find_kind->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,80);"));
        find_kind->setIcon(icon1);
        show_kind = new QPushButton(mune_w);
        show_kind->setObjectName(QString::fromUtf8("show_kind"));
        show_kind->setGeometry(QRect(770, 10, 151, 51));
        show_kind->setStyleSheet(QString::fromUtf8("font: 20pt \"Agency FB\";\n"
"background-color: rgba(247, 200, 135,100);"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/image/image30.png"), QSize(), QIcon::Normal, QIcon::Off);
        show_kind->setIcon(icon5);
        tableView_kind = new QTableView(mune_w);
        tableView_kind->setObjectName(QString::fromUtf8("tableView_kind"));
        tableView_kind->setGeometry(QRect(20, 71, 891, 400));
        tableView_kind->setStyleSheet(QString::fromUtf8(""));

        gridLayout_2->addWidget(Widget_TOP, 1, 0, 1, 1);

        SQL->setCentralWidget(centralwidget);

        retranslateUi(SQL);

        QMetaObject::connectSlotsByName(SQL);
    } // setupUi

    void retranslateUi(QMainWindow *SQL)
    {
        SQL->setWindowTitle(QApplication::translate("SQL", "MainWindow", nullptr));
        older_list->setText(QApplication::translate("SQL", "\350\256\242\345\215\225\345\210\227\350\241\250", nullptr));
        unship_older->setText(QApplication::translate("SQL", "\345\276\205\351\205\215\351\200\201\345\215\225", nullptr));
        older_find->setText(QApplication::translate("SQL", "\350\256\242\345\215\225\346\237\245\350\257\242", nullptr));
        upgrade_btn->setText(QApplication::translate("SQL", "\345\210\267\346\226\260\350\256\242\345\215\225", nullptr));
        label_time->setText(QString());
        label_Weather->setText(QString());
        menu_manege->setText(QApplication::translate("SQL", "\350\217\234\345\215\225\347\256\241\347\220\206", nullptr));
        older_manege->setText(QApplication::translate("SQL", "\350\256\242\345\215\225\347\256\241\347\220\206", nullptr));
        Add_kind->setText(QApplication::translate("SQL", "\346\267\273\345\212\240\350\217\234\345\223\201", nullptr));
        delete_kind->setText(QApplication::translate("SQL", "\345\210\240\351\231\244\350\217\234\345\223\201", nullptr));
        find_kind->setText(QApplication::translate("SQL", "\346\237\245\346\211\276\350\217\234\345\223\201", nullptr));
        show_kind->setText(QApplication::translate("SQL", "\346\230\276\347\244\272\350\217\234\345\215\225", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SQL: public Ui_SQL {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SQL_H
