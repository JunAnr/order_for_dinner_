#include "start.h"
#include "ui_start.h"


start::start(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::start)
{
    ui->setupUi(this);
    this->show_time();
    this->setWindowTitle("点餐系统");

}

start::~start()
{
    delete ui;
}

//创建线程，单独显示时间
void start::show_time()
{
    //创建线程进行时间显示
    this->time_thread = new QThread;
    this->time_task = new QThread_Task(*ui->label_time);
    this->time_task->moveToThread(this->time_thread);
    QObject::connect(this->time_thread, &QThread::started, this->time_task, &QThread_Task::timeTask);
    this->time_thread->start();
}

void start::on_Sure_1_clicked()
{

    //桌号与人数都不为空
    if(this->ui->comboBox_seat_number->currentText()  != "请选择桌号~" && this->ui->comboBox_people_number->currentText()  != "请选择人数~" )
    {
        qDebug()<<"PASS";

        // 第一步：创建并初始化订单数据
        order_mes tempOrder; // 栈上创建，无需手动释放
        tempOrder.desk_id = this->ui->comboBox_seat_number->currentText(); // 桌号
        tempOrder.order_mes = "";
        tempOrder.price = "0.0";
        tempOrder.time = "";

        // 第二步：创建 ordler 时，传递订单数据（关键！）
        this->ordler_ui = new ordler(this,&tempOrder); // 传递 tempOrder 的地址

        this->ordler_ui->show();
        this->ordler_ui->setWindowTitle("点餐系统");
        this->hide();
    }
    else
    {
        QMessageBox::critical(this, "提示", "桌号或人数未选择", QMessageBox::Yes);
    }
}


