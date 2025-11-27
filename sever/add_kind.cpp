#include "add_kind.h"
#include "ui_add_kind.h"

Add_kind::Add_kind(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Add_kind),
    m_price(0)
{
    ui->setupUi(this);
    this->setWindowFlags(Qt::FramelessWindowHint); // 无边框窗口
    this->ui_init();
    this->setWindowModality(Qt::ApplicationModal); // 模态窗口


    const int targetWidth = 1024;
    const int targetHeight = 600;

    //屏幕居中
    QRect windowRect = this->frameGeometry();

    int baseCenterX = targetWidth / 2;
    int baseCenterY = targetHeight / 2;

    int windowX = baseCenterX - (windowRect.width() / 2);
    int windowY = baseCenterY - (windowRect.height() / 2);

    this->move(windowX, windowY);

}

Add_kind::~Add_kind()
{
    delete m_filePath; // 释放图片路径指针
    delete ui;
}

void Add_kind::ui_init()
{
    // 添加菜类下拉选项
    ui->comboBox->addItem("荤菜");
    ui->comboBox->addItem("炒饭");
    ui->comboBox->addItem("面食");
    ui->comboBox->addItem("蔬菜");
    ui->comboBox->addItem("饮料");
    ui->comboBox->addItem("汤类");

    // 初始化图片路径指针（避免野指针）
    m_filePath = new QString("");
}

void Add_kind::on_choce_pic_clicked()
{
    QFileDialog fileDialog;
    fileDialog.setWindowTitle("选择图片");
    fileDialog.setDirectory("C:/"); // 默认打开 C 盘
    fileDialog.setNameFilter("图片文件 (*.png *.jpg *.jpeg);;所有文件 (*.*)"); // 图片格式过滤
    fileDialog.setFileMode(QFileDialog::ExistingFile); // 仅允许选择已存在的文件

    if (fileDialog.exec()) {
        *m_filePath = fileDialog.selectedFiles().at(0); // 存储选择的图片路径
        qDebug() << "选择图片路径：" << *m_filePath;
    }
}

void Add_kind::on_submit_clicked()
{
    // 1. 读取用户输入并去除首尾空格
    m_kind = ui->comboBox->currentText();
    m_name = ui->name->text().trimmed();
    QString priceStr = ui->price->text().trimmed();

    // 2. 输入合法性验证
    if (m_name.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "菜名不能为空！");
        return;
    }
    if (priceStr.isEmpty() || !priceStr.toInt()) {
        QMessageBox::warning(this, "输入错误", "价格必须是正整数！");
        return;
    }
    if (m_filePath->isEmpty()) {
        QMessageBox::warning(this, "选择图片", "请选择菜品图片！");
        return;
    }

    // 3. 验证通过，存储有效数据
    m_price = priceStr.toInt(); // 价格转为 int 类型（匹配数据库）
    m_picPath = *m_filePath;    // 存储图片路径

    // 4. 二次确认添加操作
    int ret = QMessageBox::warning(this, "添加确认",
        QString("是否添加以下菜品：\n菜类：%1\n菜名：%2\n价格：%3元")
        .arg(m_kind).arg(m_name).arg(m_price),
        QMessageBox::Yes | QMessageBox::No); // 确认/取消按钮

    if (ret == QMessageBox::Yes) {
        qDebug() << "用户确认添加菜品：" << m_name;
        emit submitSuccess(); // 发送提交成功信号（供外部处理数据库插入等逻辑）
        this->close(); // 关闭添加窗口
    }
}

void Add_kind::on_cancel_clicked()
{
    emit cancelClicked(); // 发送取消信号
    this->close(); // 关闭窗口
}
