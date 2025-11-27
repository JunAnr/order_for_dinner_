#ifndef START_H
#define START_H

#include <QMainWindow>
#include <QThread>
#include <QtDebug>
#include <QTime>
#include <QLabel>
#include "ordler.h"

QT_BEGIN_NAMESPACE
namespace Ui { class start; }
QT_END_NAMESPACE

class QThread_Task;
class start : public QMainWindow
{
    Q_OBJECT

public:
    start(QWidget *parent = nullptr);
    ~start();

    QThread *time_thread;
    QThread_Task *time_task;
    void show_time();

private slots:
    void on_Sure_1_clicked();

private:
    Ui::start *ui;
    ordler *ordler_ui;
    order_mes *or_mes;
};
#endif // START_H
