#ifndef SQL_H
#define SQL_H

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
#include "add_kind.h"

#define GET_WEATHER_URL "http://api.seniverse.com/v3/weather/now.json?key=SbslwZ6X47ih3u-bX&location=guangzhou&language=zh-Hans&unit=c"
#define TCP_PORT 8888
#define  GET_FOODS_INF "获取菜品"
#define  PUSH_ORDER    "上传订单"
#define  CALL_WAITER   "呼叫服务员"

#pragma pack(push, 1) // 禁止结构体内存对齐，确保字节对齐为1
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
class SQL;
}

// 前置声明
class QThread_Task;

// 全局变量声明
extern QString Weather_mes;

class SQL : public QMainWindow
{
    Q_OBJECT

public:
    explicit SQL(QWidget *parent = nullptr);
    ~SQL();
    int *add_num;
    //线程创建
    QThread *time_thread;
    QThread_Task *time_task;
    QThread *weather_thread;
    QThread_Task *weather_task;

    //http获取天气
    QUrl *weather_url;
    QNetworkRequest *weather_request;
    QNetworkAccessManager *weather_get;

    //服务器
    QTcpServer * server;
    QList<QTcpSocket*> clients;  // 客户端列表，支持多个客户端连接
    //SQL
    QSqlDatabase order_sql;
    QSqlQuery * query;
    QSqlTableModel * order_table_mode;
    QSqlTableModel * order_table_model;  // 订单表格模型

    QTableView *orderTableView;

    Add_kind * add_ui;

    void sql_ui_init();
    void Http_Init();
    void requestWeather();
    void network_init();
    void Accept();
    void recv_mes();
    void clientDisconnected();  // 处理客户端断开连接
    void sql_init();
    void Create_Table(QString table_name);
    static SQL* getInstance();  // 获取单例实例
    void Send_Foods_Inf(QTcpSocket * obj_client);
    void ProcessOrderData(const order_mes &order); // 新增：处理订单数据
    void setupTableViewStyle();

private slots:
    void on_pushButton_clicked();
    void Show_Weather(QNetworkReply *reply);

    void on_older_manege_clicked();

    void on_menu_manege_clicked();

    void on_Add_kind_clicked();

    void on_delete_kind_clicked();

    void on_find_kind_clicked();

    void on_older_find_clicked();

    void on_older_list_clicked();

    void on_unship_older_clicked();

    void on_show_kind_clicked();

private:
    Ui::SQL *ui;
    static SQL* instance;  // 单例实例
};

//线程任务类
class QThread_Task:public QObject
{
    Q_OBJECT
public:
    QThread_Task(QLabel &obj_label):lable_t(obj_label){}
    QLabel &lable_t;

public slots:
    void task()
    {
        while(1)
        {
            QThread::sleep(1);
            QString tstr = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
            lable_t.setText(tstr);
        }
    }

    void weatherTask()
    {
        while(1)
        {
            emit requestWeatherSignal();
            QThread::sleep(180);
        }
    }

signals:
    void requestWeatherSignal();
};

#endif // SQL_H
