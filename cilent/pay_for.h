#ifndef PAY_FOR_H
#define PAY_FOR_H

#include <QMainWindow>


class ordler;

namespace Ui {
class pay_for;
}

class pay_for : public QMainWindow
{
    Q_OBJECT

public:
    explicit pay_for(QWidget *parent, ordler *parentOrdler);
    ~pay_for();

private slots:
    void on_cancel_pay_for_clicked();
    void on_already_pay_for_clicked();

private:
    Ui::pay_for *ui;
    ordler *m_parentOrdler; // 保存父窗口指针用于访问订单数据
};

#endif
