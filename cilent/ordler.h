#ifndef ORDLER_H
#define ORDLER_H

#include <QMainWindow>
#include <QMessageBox>
#include <QLineEdit>
#include <QString>
#include <QThread>
#include <QtDebug>
#include <QTime>
#include <QLabel>
#include <QUrl>
#include <QNetworkRequest>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTimer>
#include <QObject>
#include <QTcpServer>
#include <QHostAddress>
#include <QTcpSocket>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QTableView>
#include <QItemDelegate>
#include <QSqlError>
#include <QInputDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonParseError>
#include <QDateTime>
#include "items.h"

class pay_for;

#define GET_WEATHER_URL "http://api.seniverse.com/v3/weather/now.json?key=SbslwZ6X47ih3u-bX&location=guangzhou&language=zh-Hans&unit=c"
#define SERVER_IP "192.168.33.142"
#define SERVER_PORT 8888
#define  GET_FOODS_INF "获取菜品"
#define  PUSH_ORDER    "上传订单"
#define  CALL_WAITER   "呼叫服务员"

//
#pragma pack(push, 1)
struct MyData {
    int food_id;
    QString food_kind;
    QString food_name;
    double  food_price;
    QString food_pic;
};
//客户端发送给服务器的订单信息结构体
struct order_mes {
    QString desk_id;
    QString order_mes;
    QString price;
    QString time;
};
#pragma pack(pop)

namespace Ui {
class ordler;
}

class QThread_Task;

extern QString Weather_mes;

class ordler : public QMainWindow
{
    Q_OBJECT

public:
    explicit ordler(QWidget *parent = nullptr,order_mes * or_mes = nullptr);
    ~ordler();
    Ui::ordler *ui;

    QTcpSocket *client;
    pay_for * pay_ui;
    order_mes or_mes_2;

    // 线程相关
    QThread *time_thread;
    QThread_Task *time_task;

    // 网络相关
    QNetworkAccessManager *weather_get;
    QTimer *weatherTimer;

    void order_ui_init();
    void network_init();
    void http_init();
    void requestWeather();

private slots:
    void on_huncai_btn_clicked();
    void on_vegtble_btn_clicked();
    void on_rice_btn_clicked();
    void on_noddles_btn_clicked();
    void on_milk_btn_clicked();
    void on_soup_btn_clicked();
    void on_sever_btn_clicked();
    void on_order_list_btn_clicked();
    void on_pay_btn_clicked();
    void style_init();
    void Get_Result();
    void on_dk_btn_clicked();
    void Show_Weather(QNetworkReply *reply);
    void filterItemsByCategory(const QString &targetCategory);
    void on_flush_btn_clicked();
    void on_exit_btn_clicked(); // 新增退出按钮槽函数

private:

    void parseWeatherData(const QByteArray &data);
    QByteArray recvBuffer;
};

class QThread_Task : public QObject
{
    Q_OBJECT
public:
    QThread_Task(QLabel &obj_label) : lable_t(obj_label) {}
    QLabel &lable_t;

public slots:
    void timeTask()
    {
        while(1)
        {
            QThread::sleep(1);
            QString tstr = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            lable_t.setText(tstr);
        }
    }
};

#endif // ORDLER_H
