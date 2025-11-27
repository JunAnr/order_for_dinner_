#ifndef START_H
#define START_H

#include <QMainWindow>
#include <QTimer>


#define PASSWD "123456"


QT_BEGIN_NAMESPACE
namespace Ui { class start; }
QT_END_NAMESPACE

// 前置声明
class SQL;
class QThread_Task;

class start : public QMainWindow
{
    Q_OBJECT

public:
    start(QWidget *parent = nullptr);
    ~start();

    QThread *time_thread;
    QThread_Task *time_task;


    void start_ui_init();


private slots:
    void on_Login_clicked();
    void on_Sure_clicked();
    void updateWeatherDisplay();


private:
    Ui::start *ui;
    QTimer *weatherTimer;
    SQL* m_sql;
};

#endif // START_H
