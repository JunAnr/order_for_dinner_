#include "pay_for.h"
#include "ui_pay_for.h"
#include "QtDebug"
#include "items.h"
#include "ui_items.h"  // 包含UI定义以访问Ui::items成员
#include "QListWidgetItem"
#include "QDateTime"
#include "QMessageBox"
#include "ordler.h"  // 包含完整定义
#include "ui_ordler.h"  // 包含UI定义以访问Ui::ordler成员

pay_for::pay_for(QWidget *parent, ordler *parentOrdler) :
    QMainWindow(parent),
    ui(new Ui::pay_for),
    m_parentOrdler(parentOrdler)
{
    ui->setupUi(this);

    this->setWindowModality(Qt::ApplicationModal);
}

pay_for::~pay_for()
{
    delete ui;
}

void pay_for::on_cancel_pay_for_clicked()
{
    this->hide();
    qDebug()<<"取消支付";
}

void pay_for::on_already_pay_for_clicked()
{
    if (!m_parentOrdler) {
        qDebug() << "父窗口指针为空，无法获取订单数据";
        return;
    }

    // 1. 构造订单信息
    QString orderInfo;
    double totalPrice = 0.0;

    // 遍历所有菜品，统计数量>0的菜品
    for (int i = 0; i < m_parentOrdler->ui->food_listWidget->count(); ++i) {
        QListWidgetItem *item = m_parentOrdler->ui->food_listWidget->item(i);
        items *foodItem = dynamic_cast<items*>(m_parentOrdler->ui->food_listWidget->itemWidget(item));

        if (foodItem && foodItem->food_number > 0) {
            QString itemStr = QString("%1 x%2")
                                .arg(foodItem->food_name)
                                .arg(foodItem->food_number);
            orderInfo += itemStr + ", ";
            totalPrice += foodItem->food_price * foodItem->food_number;
        }
    }

    // 移除末尾的", "
    if (orderInfo.length() > 2) {
        orderInfo = orderInfo.left(orderInfo.length() - 2);
    }

    // 2. 更新订单结构体
    m_parentOrdler->or_mes_2.order_mes = orderInfo;
    m_parentOrdler->or_mes_2.price = QString::number(totalPrice, 'f', 2);
    m_parentOrdler->or_mes_2.time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    qDebug() << "订单信息构造完成:";
    qDebug() << "桌号:" << m_parentOrdler->or_mes_2.desk_id;
    qDebug() << "订单内容:" << m_parentOrdler->or_mes_2.order_mes;
    qDebug() << "总价格:" << m_parentOrdler->or_mes_2.price;
    qDebug() << "下单时间:" << m_parentOrdler->or_mes_2.time;

    // 3. 发送订单到服务器
    if (m_parentOrdler->client && m_parentOrdler->client->state() == QAbstractSocket::ConnectedState) {
        // 序列化订单结构体
        QByteArray orderData;
        QDataStream out(&orderData, QIODevice::WriteOnly);
        out.setVersion(QDataStream::Qt_DefaultCompiledVersion);

        out << m_parentOrdler->or_mes_2.desk_id
            << m_parentOrdler->or_mes_2.order_mes
            << m_parentOrdler->or_mes_2.price
            << m_parentOrdler->or_mes_2.time;

        // 添加订单标识头
        QByteArray sendData = QByteArray(PUSH_ORDER) + orderData;
        m_parentOrdler->client->write(sendData);
        m_parentOrdler->client->flush();

        qDebug() << "订单数据已发送到服务器，大小:" << sendData.size();

        QMessageBox::information(this, "支付成功", "订单已提交，感谢您的光临！");
        this->hide();

        // 清空已选菜品数量
        for (int i = 0; i < m_parentOrdler->ui->food_listWidget->count(); ++i) {
            QListWidgetItem *item = m_parentOrdler->ui->food_listWidget->item(i);
            items *foodItem = dynamic_cast<items*>(m_parentOrdler->ui->food_listWidget->itemWidget(item));
            if (foodItem && foodItem->food_number > 0) {
                foodItem->food_number = 0;
                foodItem->ui->food_number_label->setText("数量：" + QString::number(foodItem->food_number));
            }
        }

    } else {
        QMessageBox::warning(this, "网络错误", "与服务器连接断开，无法提交订单");
        qDebug() << "服务器未连接，无法发送订单";
    }
}
