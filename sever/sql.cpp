#include "sql.h"
#include "ui_sql.h"

// 全局变量定义
QString Weather_mes = "等待天气数据...";
SQL* SQL::instance = nullptr;  // 单例实例

SQL::SQL(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::SQL),
    weather_url(new QUrl(GET_WEATHER_URL)),
    weather_request(new QNetworkRequest()),
    weather_get(new QNetworkAccessManager(this)),
    time_thread(nullptr),
    time_task(nullptr),
    weather_thread(nullptr),
    weather_task(nullptr)
{
    ui->setupUi(this);
    this->sql_ui_init();
    this->network_init();
    this->sql_init();
    this->setupTableViewStyle();
    this->setWindowTitle("服务器");
}

SQL::~SQL()
{
    // 断开所有客户端连接
    for(QTcpSocket *client : this->clients) {
        if(client) {
            client->disconnectFromHost();
            if(client->state() != QAbstractSocket::UnconnectedState) {
                client->waitForDisconnected(1000);
            }
            client->deleteLater();
        }
    }
    this->clients.clear();

    // 关闭服务器
    if(this->server) {
        this->server->close();
        delete this->server;
    }

    if(time_thread && time_thread->isRunning()) {
        time_thread->quit();
        time_thread->wait();
    }
    if(weather_thread && weather_thread->isRunning()) {
        weather_thread->quit();
        weather_thread->wait();
    }

    delete time_task;
    delete time_thread;
    delete weather_task;
    delete weather_thread;
    delete weather_url;
    delete weather_request;
    delete ui;

    instance = nullptr;
}

// 获取单例实例
SQL* SQL::getInstance()
{
    if (!instance) {
        instance = new SQL();
    }
    return instance;
}

void SQL::on_pushButton_clicked()
{
}

void SQL::sql_ui_init()
{
    //创建线程进行时间显示
    this->time_thread = new QThread;
    this->time_task = new QThread_Task(*ui->label_time);
    this->time_task->moveToThread(this->time_thread);
    QObject::connect(this->time_thread, &QThread::started, this->time_task, &QThread_Task::task);
    this->time_thread->start();

    //创建独立线程显示天气
    this->Http_Init();

    this->weather_thread = new QThread;
    this->weather_task = new QThread_Task(*ui->label_Weather);
    this->weather_task->moveToThread(this->weather_thread);

    QObject::connect(this->weather_task, &QThread_Task::requestWeatherSignal, this, &SQL::requestWeather);
    QObject::connect(this->weather_thread, &QThread::started, this->weather_task, &QThread_Task::weatherTask);
    this->weather_thread->start();

    this->requestWeather();

    //控制界面显示
    this->ui->older_w->show();
    this->ui->mune_w->hide();
}

void SQL::Http_Init()
{
    this->weather_request->setUrl(*(this->weather_url));
    QObject::connect(this->weather_get, &QNetworkAccessManager::finished, this, &SQL::Show_Weather);
}

void SQL::requestWeather()
{
    this->weather_get->get(*(this->weather_request));
    qDebug() << "SQL正在请求天气数据...";
}

void SQL::Show_Weather(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << "网络请求错误:" << reply->errorString();
        ui->label_Weather->setText("网络错误");
        Weather_mes = "网络错误";
        reply->deleteLater();
        return;
    }

    QByteArray weather_data = reply->readAll();
    reply->deleteLater();

    QString response = QString::fromUtf8(weather_data);
    qDebug() << "天气API响应:" << response;

    try {
        int tempStart = response.indexOf("\"temperature\":\"") + 15;
        int tempEnd = response.indexOf("\"", tempStart);

        if (tempStart > 14 && tempEnd > tempStart) {
            QString temperature = response.mid(tempStart, tempEnd - tempStart);

            int textStart = response.indexOf("\"text\":\"") + 8;
            int textEnd = response.indexOf("\"", textStart);
            QString weatherText = "未知";
            if (textStart > 7 && textEnd > textStart) {
                weatherText = response.mid(textStart, textEnd - textStart);
            }

            QString displayText = temperature + "°C " + weatherText;
            ui->label_Weather->setText(displayText);

            // 更新全局变量
            Weather_mes = displayText;
            qDebug() << "SQL更新天气:" << Weather_mes;
        } else {
            ui->label_Weather->setText("数据解析失败");
            Weather_mes = "数据解析失败";
        }
    } catch (...) {
        ui->label_Weather->setText("数据处理错误");
        Weather_mes = "数据处理错误";
    }
}


//菜品数据库初始化
void SQL::sql_init()
{
    qDebug() << "开始数据库初始化...";
    this->add_num = new int(1);
    this->order_sql = QSqlDatabase::addDatabase("QSQLITE", "order_connection");
    this->order_sql.setDatabaseName("./order.db");

    if(this->order_sql.open()) {
        qDebug() << "打开数据库成功";
    } else {
        qDebug() << "打开数据库失败:" << this->order_sql.lastError().text();
        return;
    }
    this->query = new QSqlQuery(this->order_sql);

    QString createTableSQL =
        "CREATE TABLE IF NOT EXISTS c_kind ("
        "ID INTEGER PRIMARY KEY, "
        "菜类 TEXT, "
        "菜名 TEXT, "
        "价格 INTEGER, "
        "IMAGE TEXT)";

    if(!this->query->exec(createTableSQL))
    {
        qDebug() << "创建菜品数据库表格失败！" << this->query->lastError().text();
        return;
    }
    else
    {
        qDebug() << "创建菜品数据库表格成功！";
    }

    query->prepare("SELECT COUNT(*) FROM c_kind");
    if(query->exec() && query->next()) {
        qDebug() << "菜品表格现有记录数:" << query->value(0).toInt();
    }

    QString insertSQL = "INSERT OR IGNORE INTO c_kind (ID, 菜类, 菜名, 价格, IMAGE) VALUES (1, '荤菜', '红烧肉', 188, ':/images/food1.png')";
    if(!query->exec(insertSQL)) {
        qDebug() << "插入菜品数据失败:" << this->query->lastError().text();
    } else {
        qDebug() << "插入菜品数据成功";
    }

    // 1. 创建订单表时添加桌号字段（INT类型，非空），使用 IF NOT EXISTS 避免重复创建
    QString createOrderTableSQL =
        "CREATE TABLE IF NOT EXISTS orders ("
        "订单号 INTEGER PRIMARY KEY AUTOINCREMENT, "
        "桌号 INT NOT NULL, "  // 新增桌号字段，非空约束
        "订单信息 TEXT, "
        "总价格 REAL, "
        "下单时间 TEXT, "
        "配送状态 TEXT DEFAULT '待配送')";

    if(!this->query->exec(createOrderTableSQL))
    {
        qDebug() << "创建订单数据库表格失败！" << this->query->lastError().text();
        return;
    }
    else
    {
        qDebug() << "创建订单数据库表格成功！";
    }

    // 2. 检查订单表是否为空，只在为空时插入初始数据
    query->prepare("SELECT COUNT(*) FROM orders");
    int orderCount = 0;
    if(query->exec() && query->next()) {
        orderCount = query->value(0).toInt();
        qDebug() << "订单表格现有记录数:" << orderCount;
    }

    // 只在表为空时插入初始数据
    if(orderCount == 0) {
        qDebug() << "订单表为空，插入初始数据...";
        QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

        // 插入订单数据时添加桌号值（分别给3个订单分配12、11、10号桌）
        QStringList insertSQLs;
        insertSQLs << QString("INSERT INTO orders (桌号, 订单信息, 总价格, 下单时间, 配送状态) VALUES (12, '红烧肉 x2, 米饭 x1', 376.0, '%1', '待配送')").arg(currentTime);
        insertSQLs << QString("INSERT INTO orders (桌号, 订单信息, 总价格, 下单时间, 配送状态) VALUES (11, '鱼香肉丝 x1, 米饭 x2', 156.0, '%1', '已完成')").arg(currentTime);
        insertSQLs << QString("INSERT INTO orders (桌号, 订单信息, 总价格, 下单时间, 配送状态) VALUES (10, '宫保鸡丁 x1, 饮料 x1', 128.0, '%1', '已完成')").arg(currentTime);

        for(const QString &sql : insertSQLs) {
            if(!query->exec(sql)) {
                qDebug() << "插入订单数据失败:" << query->lastError().text();
            } else {
                qDebug() << "插入订单数据成功";
            }
        }
    } else {
        qDebug() << "订单表已有数据，跳过初始数据插入";
    }

    query->prepare("SELECT COUNT(*) FROM orders");
    if(query->exec() && query->next()) {
        qDebug() << "订单表格现有记录数:" << query->value(0).toInt();
    }

    this->order_table_mode = new QSqlTableModel(this, this->order_sql);
    this->order_table_mode->setTable("c_kind");
    this->order_table_mode->setEditStrategy(QSqlTableModel::OnFieldChange);//设置双击修改后自动保存

    this->ui->tableView_kind->verticalHeader()->setVisible(false);

    this->order_table_mode->setHeaderData(0, Qt::Horizontal, "ID");
    this->order_table_mode->setHeaderData(1, Qt::Horizontal, "菜类");
    this->order_table_mode->setHeaderData(2, Qt::Horizontal, "菜名");
    this->order_table_mode->setHeaderData(3, Qt::Horizontal, "价格");
    this->order_table_mode->setHeaderData(4, Qt::Horizontal, "图片");

    if(!this->order_table_mode->select()) {
        qDebug() << "菜品数据查询失败:" << this->order_table_mode->lastError().text();
        return;
    }

    this->ui->tableView_kind->setModel(this->order_table_mode);

    this->ui->tableView_kind->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    this->ui->tableView_kind->setColumnWidth(0, 60);
    this->ui->tableView_kind->setColumnWidth(1, 100);
    this->ui->tableView_kind->setColumnWidth(2, 150);
    this->ui->tableView_kind->setColumnWidth(3, 80);
    this->ui->tableView_kind->setColumnWidth(4, 500);
    this->ui->tableView_kind->verticalHeader()->setDefaultSectionSize(60);

    this->ui->tableView_kind->setAlternatingRowColors(true);
    this->ui->tableView_kind->setSelectionBehavior(QAbstractItemView::SelectRows);
    this->ui->tableView_kind->setSelectionMode(QAbstractItemView::SingleSelection);
    this->ui->tableView_kind->horizontalHeader()->setVisible(true);
    this->ui->tableView_kind->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    this->ui->tableView_kind->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);

    qDebug() << "菜品表格数据加载完成，记录数:" << this->order_table_mode->rowCount();

    this->order_table_model = new QSqlTableModel(this, this->order_sql);
    this->order_table_model->setTable("orders");
    this->order_table_model->setEditStrategy(QSqlTableModel::OnFieldChange);//设置双击修改后自动保存

    this->ui->tableView_older->verticalHeader()->setVisible(false);

    // 3. 订单表格模型添加桌号列的表头（列索引1，因为订单号是0）
    this->order_table_model->setHeaderData(0, Qt::Horizontal, "订单号");
    this->order_table_model->setHeaderData(1, Qt::Horizontal, "桌号");    // 新增桌号表头
    this->order_table_model->setHeaderData(2, Qt::Horizontal, "订单信息");
    this->order_table_model->setHeaderData(3, Qt::Horizontal, "总价格");
    this->order_table_model->setHeaderData(4, Qt::Horizontal, "下单时间");
    this->order_table_model->setHeaderData(5, Qt::Horizontal, "配送状态");

    if(!this->order_table_model->select()) {
        qDebug() << "订单数据查询失败:" << this->order_table_model->lastError().text();
        return;
    }

    this->ui->tableView_older->setModel(this->order_table_model);

    // 4. 调整订单表格的列宽（新增桌号列的宽度设置）
    this->ui->tableView_older->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    this->ui->tableView_older->setColumnWidth(0, 80);   // 订单号
    this->ui->tableView_older->setColumnWidth(1, 60);   // 桌号（新增列）
    this->ui->tableView_older->setColumnWidth(2, 400);  // 订单信息（适当缩减以适应新增列）
    this->ui->tableView_older->setColumnWidth(3, 100);  // 总价格
    this->ui->tableView_older->setColumnWidth(4, 150);  // 下单时间
    this->ui->tableView_older->setColumnWidth(5, 100);  // 配送状态
    this->ui->tableView_older->verticalHeader()->setDefaultSectionSize(40);

    this->ui->tableView_older->setAlternatingRowColors(true);
    this->ui->tableView_older->setSelectionBehavior(QAbstractItemView::SelectRows);
    this->ui->tableView_older->setSelectionMode(QAbstractItemView::SingleSelection);
    this->ui->tableView_older->horizontalHeader()->setVisible(true);
    this->ui->tableView_older->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    this->ui->tableView_older->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);

    qDebug() << "订单表格数据加载完成，记录数:" << this->order_table_model->rowCount();
    qDebug() << "订单表格列数:" << this->order_table_model->columnCount();  // 现在应该输出6列

    for(int i = 0; i < this->order_table_model->columnCount(); ++i) {
        qDebug() << "列" << i << ":" << this->order_table_model->headerData(i, Qt::Horizontal).toString();
    }

    qDebug() << "数据库初始化完成！";
}

void SQL::Create_Table(QString table_name)
{
    // 原有代码保持不变
}

void SQL::on_older_manege_clicked()
{
    this->ui->older_w->show();
    this->ui->mune_w->hide();
}

void SQL::on_menu_manege_clicked()
{
    this->ui->older_w->hide();
    this->ui->mune_w->show();
}

void SQL::on_Add_kind_clicked()
{
    //  实例化添加窗口
    Add_kind *add_ui = new Add_kind(this);

    // 连接信号槽：处理提交和取消
    connect(add_ui, &Add_kind::submitSuccess, this, [=]() {
        // 用户提交成功后，通过子类方法获取子类窗口输入的数据
        QString category = add_ui->getKind();
        QString name = add_ui->getName();
        int price = add_ui->getPrice(); // int 类型，匹配数据库
        QString imagePath = add_ui->getPicPath();

        //查询当前数据库中最大的 ID
        int maxId = 0;
        QSqlQuery maxQuery(this->order_sql); // 单独的查询对象，避免影响原有 query
        if (maxQuery.exec("SELECT MAX(ID) FROM c_kind")) {
            if (maxQuery.next()) {
                // 如果数据库有数据，取最大 ID；如果无数据，maxId 保持 0
                maxId = maxQuery.value(0).toInt();
            }
        } else {
            qDebug() << "查询最大 ID 失败:" << maxQuery.lastError().text();
            QMessageBox::critical(this, "错误", "查询数据失败，无法添加菜品！");
            add_ui->deleteLater();
            return;
        }

        // 新 ID = 最大 ID + 1
        int newId = maxId + 1;
        qDebug() << "当前最大 ID：" << maxId << "，新菜品 ID：" << newId;

        // 5. 插入数据库
        query->prepare("INSERT INTO c_kind (ID, 菜类, 菜名, 价格, IMAGE) VALUES (?, ?, ?, ?, ?)");
        query->addBindValue(newId); // 用查询到的新 ID，替代 *add_num
        query->addBindValue(category);
        query->addBindValue(name);
        query->addBindValue(price);
        query->addBindValue(imagePath);

        if(!query->exec()) {
            qDebug() << "插入数据失败:" << query->lastError().text();
            QMessageBox::critical(this, "错误", "添加菜品失败：" + query->lastError().text());
        } else {
            qDebug() << "插入数据成功：" << name << "（ID：" << newId << "）";
            this->order_table_mode->select(); // 刷新表格显示
            QMessageBox::information(this, "成功", "添加菜品成功！");
        }

        // 释放窗口内存
        add_ui->deleteLater();
    });

    // 处理取消：直接释放内存
    connect(add_ui, &Add_kind::cancelClicked, this, [=]() {
        qDebug() << "用户取消添加菜品";
        add_ui->deleteLater();
    });

    add_ui->show();
}

void SQL::on_delete_kind_clicked()
{
    QString del_food_name = QInputDialog::getText(this,"删除菜名","请输入菜名");

    this->query->prepare("DELETE FROM c_kind WHERE 菜名=:food_name");
    this->query->bindValue(":food_name", del_food_name);

    if(!this->query->exec())
    {
        qDebug()<<"执行删除失败！";
    }

    this->order_table_mode->select();
}

void SQL::on_find_kind_clicked()
{

    QString del_food_name2 = QInputDialog::getText(this, "查找菜名", "请输入菜名");

    // 输入验证
    if (del_food_name2.trimmed().isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请输入有效的菜名");
        return;
    }

    // 精确匹配查询菜名
    this->query->prepare("SELECT * FROM c_kind WHERE 菜名 = :food_name");
    this->query->bindValue(":food_name", del_food_name2.trimmed());

    if (this->query->exec()) {
        if (this->query->next()) {
            qDebug() << "找到菜名:" << del_food_name2;

            // 获取找到的数据
            QString foodName = this->query->value("菜名").toString();
            QString category = this->query->value("菜类").toString();
            int price = this->query->value("价格").toInt();

            // 给用户明确的反馈
            QMessageBox::information(this, "查找结果",
                QString("找到菜品:\n菜名: %1\n菜类: %2\n价格: %3元")
                .arg(foodName).arg(category).arg(price));

            // 设置过滤器，视图只显示查询到的菜品（精确匹配）
            this->order_table_mode->setFilter(QString("菜名 = '%1'").arg(del_food_name2.trimmed()));
            this->order_table_mode->select();

        } else {
            qDebug() << "未找到菜名:" << del_food_name2;
            QMessageBox::information(this, "查找结果",
                QString("未找到菜名: %1").arg(del_food_name2));

            // 未找到时清空表格显示
            this->order_table_mode->setFilter("1=0");
            this->order_table_mode->select();
        }
    } else {
        qDebug() << "查询执行失败:" << this->query->lastError().text();
        QMessageBox::critical(this, "查询错误",
            "查询执行失败: " + this->query->lastError().text());

        // 查询失败时显示所有菜品
        this->order_table_mode->setFilter("");
        this->order_table_mode->select();
    }
}

//订单查询
void SQL::on_older_find_clicked()
{
    QString orderNumber = QInputDialog::getText(this, "查找订单", "请输入订单号");

    // 输入验证
    if (orderNumber.trimmed().isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请输入有效的订单号");
        return;
    }

    // 验证输入是否为数字
    bool ok;
    int orderNum = orderNumber.toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "输入错误", "订单号必须为数字");
        return;
    }

    this->query->prepare("SELECT * FROM orders WHERE 订单号 = :order_number");
    this->query->bindValue(":order_number", orderNum);

    if (this->query->exec()) {
        if (this->query->next()) {
            qDebug() << "找到订单:" << orderNumber;

            // 获取找到的订单数据
            int orderId = this->query->value("订单号").toInt();
            QString orderInfo = this->query->value("订单信息").toString();
            double totalPrice = this->query->value("总价格").toDouble();
            QString deliveryStatus = this->query->value("配送状态").toString();

            // 设置过滤器，只显示查询到的订单
            this->order_table_model->setFilter(QString("订单号 = %1").arg(orderNum));
            this->order_table_model->select();

            // 给用户明确的反馈
            QMessageBox::information(this, "查找结果",
                QString("找到订单:\n"
                       "订单号: %1\n"
                       "订单信息: %2\n"
                       "总价格: %3元\n"
                       "配送状态: %4")
                .arg(orderId)
                .arg(orderInfo)
                .arg(totalPrice, 0, 'f', 2)
                .arg(deliveryStatus));

            qDebug() << "表格已更新，只显示订单号:" << orderNum;

        } else {
            qDebug() << "未找到订单:" << orderNumber;
            QMessageBox::information(this, "查找结果",
                QString("未找到订单号: %1").arg(orderNumber));

            // 未找到时清空表格显示
            this->order_table_model->setFilter("1=0"); // 设置一个永远为假的条件
            this->order_table_model->select();
        }
    } else {
        qDebug() << "查询执行失败:" << this->query->lastError().text();
        QMessageBox::critical(this, "查询错误",
            "查询执行失败: " + this->query->lastError().text());
    }
}

//显示所有订单
void SQL::on_older_list_clicked()
{
    this->order_table_model->setFilter(""); // 清空过滤器
    this->order_table_model->select();
    qDebug() << "显示所有订单，记录数:" << this->order_table_model->rowCount();

    QMessageBox::information(this, "提示", "已显示所有订单");
}

void SQL::on_unship_older_clicked()
{

    this->order_table_model->setFilter("配送状态= '待配送'");// ' '表示字符串
    this->order_table_model->select();
    qDebug() << "显示所有待配送的订单，记录数:" << this->order_table_model->rowCount();

    QMessageBox::information(this, "提示", "已显示所有未配送的订单");
}

void SQL::on_show_kind_clicked()
{
    // 清空过滤器，显示所有菜品
    this->order_table_mode->setFilter("");
    // 重新查询并加载所有数据
    if (this->order_table_mode->select()) {
        qDebug() << "已显示所有菜品，共" << this->order_table_mode->rowCount() << "条记录";
        QMessageBox::information(this, "提示", "已显示所有菜品，共" + QString::number(this->order_table_mode->rowCount()) + "条");
    } else {
        qDebug() << "加载所有菜品失败:" << this->order_table_mode->lastError().text();
        QMessageBox::warning(this, "错误", "加载所有菜品失败: " + this->order_table_mode->lastError().text());
    }
}

void SQL::network_init()
{
    this->server = new QTcpServer;

    //监听
    if(this->server->listen(QHostAddress::Any,TCP_PORT) == false)
    {
        qWarning()<<"listen";
    }
    else
    {
        QObject::connect(this->server,&QTcpServer::newConnection,this,&SQL::Accept);//接收请求
        qDebug()<<"服务器等待连接！";
    }

}
//连接后触发信号，客户端准备接受
void SQL::Accept()
{
    // 获取新连接的客户端
    QTcpSocket *newClient = this->server->nextPendingConnection();
    
    // 将新客户端添加到列表
    this->clients.append(newClient);
    
    // 连接信号槽：接收数据
    QObject::connect(newClient, &QTcpSocket::readyRead, this, &SQL::recv_mes);
    
    // 连接信号槽：处理断开连接
    QObject::connect(newClient, &QTcpSocket::disconnected, this, &SQL::clientDisconnected);
    
    // 客户端连接成功后，立即发送菜品数据
    qDebug() << "新客户端连接：" << newClient->peerAddress().toString() 
             << "，当前连接数：" << this->clients.size();
    
    QTimer::singleShot(100, this, [=]() {
        this->Send_Foods_Inf(newClient);
    });
}

//如果收到消息为指令，则再次发送菜品数据
void SQL::recv_mes()
{
    // 获取发送信号的客户端socket
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket*>(sender());
    if (!clientSocket) {
        qWarning() << "无法获取客户端socket";
        return;
    }

    QByteArray mes_rev = clientSocket->readAll();

    //startswith通过不同的前缀 指令来执行不同的方法
    // 检查是否为订单数据
    if (mes_rev.startsWith(PUSH_ORDER)) {
        // 移除订单标识头
        QByteArray orderData = mes_rev.mid(strlen(PUSH_ORDER));

        // 反序列化订单结构体
        QDataStream in(&orderData, QIODevice::ReadOnly);
        in.setVersion(QDataStream::Qt_DefaultCompiledVersion);

        order_mes order;
        in >> order.desk_id >> order.order_mes >> order.price >> order.time;

        qDebug() << "收到客户端订单 (来自" << clientSocket->peerAddress().toString() << "):";
        qDebug() << "桌号:" << order.desk_id;
        qDebug() << "订单内容:" << order.order_mes;
        qDebug() << "总价格:" << order.price;
        qDebug() << "下单时间:" << order.time;

        // 处理订单数据
        ProcessOrderData(order);

    } else if (mes_rev.startsWith(CALL_WAITER)) {
        // 处理呼叫服务员消息
        QByteArray waiterData = mes_rev.mid(strlen(CALL_WAITER));
        QString deskId = QString::fromUtf8(waiterData);
        
        qDebug() << "========================================";
        qDebug() << "【呼叫服务员】" << deskId << "呼叫服务员";
        qDebug() << "客户端IP:" << clientSocket->peerAddress().toString();
        qDebug() << "========================================";
        
        // 可选：在UI上显示通知（如果需要的话）
        // QMessageBox::information(this, "呼叫服务员", QString("%1 呼叫服务员").arg(deskId));

    } else {
        QString mes_re = QString::fromUtf8(mes_rev).trimmed();
        if (mes_re == GET_FOODS_INF) {
            qDebug() << "收到客户端获取菜品请求 (来自" << clientSocket->peerAddress().toString() << ")，延迟发送数据";
            clientSocket->readAll(); // 清空服务器端 socket 缓冲区

            // 延迟10ms发送（确保客户端已完成清空和准备）
            QTimer::singleShot(10, this, [=]() {
                this->Send_Foods_Inf(clientSocket);
            });
        }
    }
}

//处理订单数据并存入数据库
void SQL::ProcessOrderData(const order_mes &order)
{
    // 从桌号字符串中提取数字部分（例如从"001号"中提取"001"）
    QString deskNumberStr = order.desk_id;
    deskNumberStr.remove("号"); // 移除"号"字
    bool ok;
    int deskNumber = deskNumberStr.toInt(&ok);

    if (!ok) {
        deskNumber = 0; // 如果转换失败，使用默认值0
        qDebug() << "桌号转换失败，使用默认值0";
    }

    // 准备插入订单的SQL语句
    query->prepare("INSERT INTO orders (桌号, 订单信息, 总价格, 下单时间, 配送状态) "
                  "VALUES (?, ?, ?, ?, '待配送')");

    query->addBindValue(deskNumber);
    query->addBindValue(order.order_mes);
    query->addBindValue(order.price.toDouble());
    query->addBindValue(order.time);

    if (!query->exec()) {
        qDebug() << "插入订单数据失败:" << query->lastError().text();
        QMessageBox::critical(this, "错误", "订单保存失败: " + query->lastError().text());
    } else {
        qDebug() << "订单数据保存成功，桌号:" << deskNumber;

        // 刷新订单表格显示
        this->order_table_model->select();

        QMessageBox::information(this, "成功",
            QString("收到新订单!\n桌号: %1\n总金额: %2元")
            .arg(order.desk_id)
            .arg(order.price));
    }
}

//客户端连接后自动发送菜品数据
void SQL::Send_Foods_Inf(QTcpSocket * obj_client)
{
    if (!obj_client || !obj_client->isValid()) {
        qDebug() << "客户端连接无效，发送失败";
        return;
    }

    qDebug() << "开始向客户端发送菜品数据（多条），IP:" << obj_client->peerAddress().toString();

    QSqlQuery sendQuery(this->order_sql);
    if(!sendQuery.exec("SELECT * FROM c_kind"))
    {
        qDebug() << "数据库查询失败:" << sendQuery.lastError().text();
        return;
    }

    int sendCount = 0;
    // （关键：减少TCP粘包，多条数据逐条发送）
    obj_client->setSocketOption(QAbstractSocket::LowDelayOption, 1);

    while (sendQuery.next()) {
        QCoreApplication::processEvents();

        struct MyData md;
        // 严格对应数据库字段顺序（ID→菜类→菜名→价格→图片）
        md.food_id = sendQuery.value(0).toInt();       // 数据库第0列：ID
        md.food_kind = sendQuery.value(1).toString();  // 数据库第1列：菜类
        md.food_name = sendQuery.value(2).toString();  // 数据库第2列：菜名
        md.food_price = sendQuery.value(3).toDouble(); // 数据库第3列：价格
        md.food_pic = sendQuery.value(4).toString();   // 数据库第4列：图片

        // 序列化单个菜品（每条数据独立数据包）
        QByteArray byteArray;
        QDataStream out(&byteArray, QIODevice::WriteOnly);
        out.setVersion(QDataStream::Qt_DefaultCompiledVersion);
        out << md.food_id << md.food_kind << md.food_name << md.food_price << md.food_pic;

        // 确保数据发送完成后再发下一条（关键：避免多条数据合并为一个数据包）
        qint64 bytesWritten = 0;
        while (bytesWritten < byteArray.size()) {
            qint64 writeLen = obj_client->write(byteArray.mid(bytesWritten));
            if (writeLen == -1) {
                qWarning() << "发送菜品" << md.food_name << "失败，跳过";
                break;
            }
            bytesWritten += writeLen;
            obj_client->waitForBytesWritten(50); // 等待当前数据写入网络缓冲区
        }

        if (bytesWritten == byteArray.size()) {
                sendCount++;
                qDebug() << "已发送菜品" << sendCount << "条：" << md.food_name;
            }

        obj_client->flush();
        QThread::msleep(50); // 从20ms延长到50ms，给客户端解析时间
    }

    // 发送结束标记（所有菜品发送完毕后，客户端停止解析）
    struct MyData endMd;
    endMd.food_name = "END_OF_FOODS"; // 唯一结束标记（避免与真实菜品名冲突）
    endMd.food_kind = "END";
    QByteArray endByteArray;
    QDataStream endOut(&endByteArray, QIODevice::WriteOnly);
    endOut.setVersion(QDataStream::Qt_DefaultCompiledVersion);
    endOut << endMd.food_id << endMd.food_kind << endMd.food_name << endMd.food_price << endMd.food_pic;
    obj_client->write(endByteArray);
    obj_client->flush();

    qDebug() << "所有菜品发送完成，共发送" << sendCount << "条（数据库总条数：" << sendQuery.size() << "）";
}

//处理客户端断开连接
void SQL::clientDisconnected()
{
    // 获取断开连接的客户端socket
    QTcpSocket *disconnectedClient = qobject_cast<QTcpSocket*>(sender());
    if (!disconnectedClient) {
        qWarning() << "无法获取断开连接的客户端socket";
        return;
    }

    qDebug() << "客户端断开连接：" << disconnectedClient->peerAddress().toString();
    
    // 从列表中移除该客户端
    this->clients.removeOne(disconnectedClient);
    
    // 删除socket对象
    disconnectedClient->deleteLater();
    
    qDebug() << "当前连接数：" << this->clients.size();
}

void SQL::setupTableViewStyle()
{
    // 设置订单表格样式 - 红色主题
    ui->tableView_older->setStyleSheet(
        "QTableView {"
        "    background-color: #ffffff;"
        "    alternate-background-color: #fff5f5;"
        "    gridline-color: #fed7d7;"
        "    selection-background-color: #e53e3e;"
        "    selection-color: white;"
        "    border: 2px solid #e53e3e;"
        "    border-radius: 8px;"
        "    font-family: 'Microsoft YaHei';"
        "    font-size: 11px;"
        "}"
        "QTableView::item {"
        "    padding: 8px 5px;"
        "    border-bottom: 1px solid #fed7d7;"
        "    color: #2d3748;"
        "}"
        "QTableView::item:hover {"
        "    background-color: #fed7d7;"
        "}"
        "QTableView::item:selected {"
        "    background-color: #e53e3e;"
        "    color: white;"
        "    font-weight: bold;"
        "}"
        "QHeaderView::section {"
        "    background-color: #e53e3e;"
        "    color: white;"
        "    padding: 12px 5px;"
        "    border: none;"
        "    font-weight: bold;"
        "    font-size: 12px;"
        "    border-radius: 4px;"
        "}"
        "QHeaderView::section:hover {"
        "    background-color: #c53030;"
        "}"
    );

    // 设置菜品表格样式 - 绿色主题，带菜类颜色区分
    ui->tableView_kind->setStyleSheet(
        "QTableView {"
        "    background-color: #ffffff;"
        "    alternate-background-color: #f0fff4;"
        "    gridline-color: #c6f6d5;"
        "    selection-background-color: #38a169;"
        "    selection-color: white;"
        "    border: 2px solid #38a169;"
        "    border-radius: 8px;"
        "    font-family: 'Microsoft YaHei';"
        "    font-size: 11px;"
        "}"
        "QTableView::item {"
        "    padding: 8px 5px;"
        "    border-bottom: 1px solid #c6f6d5;"
        "    color: #2d3748;"
        "}"
        "QTableView::item:hover {"
        "    background-color: #c6f6d5;"
        "}"
        "QTableView::item:selected {"
        "    background-color: #38a169;"
        "    color: white;"
        "    font-weight: bold;"
        "}"
        "QHeaderView::section {"
        "    background-color: #38a169;"
        "    color: white;"
        "    padding: 12px 5px;"
        "    border: none;"
        "    font-weight: bold;"
        "    font-size: 12px;"
        "    border-radius: 4px;"
        "}"
        "QHeaderView::section:hover {"
        "    background-color: #2f855a;"
        "}"
        "/* 荤菜 - 暖色调 */"
        "QTableView::item[category='荤菜'] {"
        "    background-color: #fffaf0;"
        "    border-left: 4px solid #dd6b20;"
        "}"
        "QTableView::item[category='荤菜']:hover {"
        "    background-color: #feebc8;"
        "}"
        "/* 蔬菜 - 清新绿色 */"
        "QTableView::item[category='蔬菜'] {"
        "    background-color: #f0fff4;"
        "    border-left: 4px solid #38a169;"
        "}"
        "QTableView::item[category='蔬菜']:hover {"
        "    background-color: #c6f6d5;"
        "}"
        "/* 炒饭 - 黄色系 */"
        "QTableView::item[category='炒饭'] {"
        "    background-color: #fffaf0;"
        "    border-left: 4px solid #d69e2e;"
        "}"
        "QTableView::item[category='炒饭']:hover {"
        "    background-color: #feebc8;"
        "}"
        "/* 面食 - 浅棕色 */"
        "QTableView::item[category='面食'] {"
        "    background-color: #fef5e7;"
        "    border-left: 4px solid #b7791f;"
        "}"
        "QTableView::item[category='面食']:hover {"
        "    background-color: #fbd38d;"
        "}"
        "/* 饮料 - 蓝色系 */"
        "QTableView::item[category='饮料'] {"
        "    background-color: #ebf8ff;"
        "    border-left: 4px solid #3182ce;"
        "}"
        "QTableView::item[category='饮料']:hover {"
        "    background-color: #bee3f8;"
        "}"
        "/* 汤类 - 紫色系 */"
        "QTableView::item[category='汤类'] {"
        "    background-color: #faf5ff;"
        "    border-left: 4px solid #805ad5;"
        "}"
        "QTableView::item[category='汤类']:hover {"
        "    background-color: #e9d8fd;"
        "}"
        "/* 其他类别 - 默认灰色 */"
        "QTableView::item[category='其他'] {"
        "    background-color: #f7fafc;"
        "    border-left: 4px solid #a0aec0;"
        "}"
        "QTableView::item[category='其他']:hover {"
        "    background-color: #edf2f7;"
        "}"
    );

    // 设置表格的其他视觉属性
    ui->tableView_older->setAlternatingRowColors(true);
    ui->tableView_kind->setAlternatingRowColors(true);

    // 设置选择行为
    ui->tableView_older->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView_kind->setSelectionBehavior(QAbstractItemView::SelectRows);

    // 设置选择模式
    ui->tableView_older->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView_kind->setSelectionMode(QAbstractItemView::SingleSelection);

    // 设置网格线
    ui->tableView_older->setShowGrid(true);
    ui->tableView_kind->setShowGrid(true);

    // 设置排序
    ui->tableView_older->setSortingEnabled(true);
    ui->tableView_kind->setSortingEnabled(true);

    // 设置列宽自适应
    ui->tableView_older->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    ui->tableView_kind->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);

    // 设置行高
    ui->tableView_older->verticalHeader()->setDefaultSectionSize(35);
    ui->tableView_kind->verticalHeader()->setDefaultSectionSize(35);
}
