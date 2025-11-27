#ifndef ITEMS_H
#define ITEMS_H

#include <QWidget>
#include <QString>
#include <QPixmap>
#include <QDebug>
#include <QObject>
#include <QTcpServer>
#include <QHostAddress>
#include <QTcpSocket>

#define DEFAULT_PIC_PATH ":/images/"

namespace Ui {
class items;
}

class items : public QWidget
{
    Q_OBJECT

public:
    explicit items(QWidget *parent,
                   QString set_food_name,
                   QString set_food_kind,
                   QString set_food_pic_name,
                   int set_food_id,
                   int set_food_number,
                   double set_price);
    ~items();
    QString food_name;
    QString food_kind;
    QString food_pic_name;
    int     food_id;
    int food_number;
    double  food_price;

    QPixmap food_pic;

private slots:
    void on_add_btn_clicked();

    void on_reduce_btn_clicked();

public:
    Ui::items *ui;
};

#endif // ITEMS_H
