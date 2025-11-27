#include "items.h"
#include "ui_items.h"

items::items(QWidget *parent,QString set_food_name,
             QString set_food_kind,
             QString set_food_pic_name,
             int set_food_id,
             int set_food_number,
             double set_food_price) :
    QWidget(parent),
    food_name(set_food_name),
    food_kind(set_food_kind),
    food_pic_name(set_food_pic_name),
    food_id(set_food_id),
    food_number(set_food_number),
    food_price(set_food_price),
    ui(new Ui::items)
{
    ui->setupUi(this);


    // 设置最小尺寸确保内容可见
    setMinimumSize(480, 110);

    // 设置尺寸策略，允许扩展
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    // 修正标签赋值
    this->ui->food_name_label->setText(this->food_name);
    this->ui->food_kind_label->setText(this->food_kind);
    this->ui->food_id_label->setText("ID：" + QString::number(this->food_id));
    this->ui->food_price_label->setText(QString::number(this->food_price, 'f', 2) + "元");
    this->ui->food_number_label->setText("数量：" + QString::number(this->food_number));

    // 修复图片路径
    if (this->food_pic.load(food_pic_name)) {
        QPixmap scaledPic(this->food_pic);
        this->ui->food_pic_label->setPixmap(scaledPic);
    } else {
        qDebug() << "图片加载失败：" << food_pic_name;
        this->ui->food_pic_label->setText("无图片");
        this->ui->food_pic_label->setAlignment(Qt::AlignCenter);
    }
}


items::~items()
{
    delete ui;
}

void items::on_add_btn_clicked()
{
    if(this->food_number < 10)
    {
        this->food_number++;
        qDebug() << "数量增加：" << this->food_number;
        this->ui->food_number_label->setText("数量：" + QString::number(this->food_number));
    }
}

void items::on_reduce_btn_clicked()
{
    if(this->food_number > 0)
    {
        this->food_number--;
        qDebug() << "数量减少：" << this->food_number;
        this->ui->food_number_label->setText("数量：" + QString::number(this->food_number));
    }
}
