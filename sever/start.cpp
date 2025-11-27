#include "start.h"
#include "ui_start.h"
#include "sql.h"  // 包含SQL头文件
#include <QDebug>
#include <QMessageBox>

start::start(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::start)
    , weatherTimer(nullptr)
    , m_sql(nullptr)
{
    ui->setupUi(this);
    this->ui->widget->hide();

    // 启动时立即创建SQL实例（但不显示）
    m_sql = SQL::getInstance();

    start_ui_init();
    this->setWindowTitle("点餐终端");
}

start::~start()
{
    if (weatherTimer) {
        weatherTimer->stop();
        delete weatherTimer;
    }
    delete ui;
}

void start::start_ui_init()
{
    // 时间线程
    this->time_thread = new QThread;
    this->time_task = new QThread_Task(*ui->label_time);
    this->time_task->moveToThread(this->time_thread);
    QObject::connect(this->time_thread, &QThread::started, this->time_task, &QThread_Task::task);
    this->time_thread->start();

    // 创建定时器实时更新天气显示
    weatherTimer = new QTimer(this);
    connect(weatherTimer, &QTimer::timeout, this, &start::updateWeatherDisplay);
    weatherTimer->start(1000);  // 每秒更新一次

    // 立即显示一次
    updateWeatherDisplay();
}

void start::updateWeatherDisplay()
{
    // 直接从全局变量获取天气信息并显示
    extern QString Weather_mes;  // 声明外部变量
    ui->label_Weather->setText(Weather_mes);
}

void start::on_Login_clicked()
{
    this->ui->widget->show();
    this->ui->Login->hide();
}

void start::on_Sure_clicked()
{
    if(this->ui->admin_pswd->text() == PASSWD)
    {
       qDebug() << "成功进入后台";
       // 显示已经创建的SQL实例
       if (m_sql) {
           m_sql->show();
       }
       this->close();
    }
    else
    {
        QMessageBox::critical(this, "警告!", "密码错误！");
    }
}
