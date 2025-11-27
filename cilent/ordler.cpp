#include "ordler.h"
#include "ui_ordler.h"
#include "pay_for.h"  // 包含完整定义

QString Weather_mes = "等待天气数据...";

ordler::ordler(QWidget *parent,order_mes * or_mes) :
    QMainWindow(parent),
    ui(new Ui::ordler),
    client(nullptr),
    pay_ui(nullptr),
    time_thread(nullptr),
    time_task(nullptr),
    weather_get(nullptr),
    weatherTimer(nullptr)
{
    ui->setupUi(this);
    if (or_mes != nullptr)
    {
        this->or_mes_2 = *or_mes; // 拷贝订单数据（包括 desk_id）
        qDebug() << "ordler 接收订单数据：桌号" << this->or_mes_2.desk_id;
    } else
    {
        this->or_mes_2.desk_id = "未知桌号";
        qDebug() << "ordler 未接收订单数据，桌号默认未知";
    }
    this->style_init();
    this->network_init();
    this->http_init();
    this->order_ui_init();

    // 连接退出按钮
    connect(ui->exit_btn, &QPushButton::clicked, this, &ordler::on_exit_btn_clicked);
}

ordler::~ordler()
{
    // 安全停止线程
    if (time_thread && time_thread->isRunning()) {
        time_thread->quit();
        time_thread->wait();
    }

    // 停止天气定时器
    if (weatherTimer) {
        weatherTimer->stop();
    }

    // 删除所有动态分配的对象
    delete time_task;
    delete time_thread;
    delete weather_get;
    delete weatherTimer;
    delete pay_ui;
    delete ui;

    qDebug() << "ordler 窗口资源已释放";
}

void ordler::order_ui_init()
{
    // 初始化时间显示线程
    this->time_thread = new QThread;
    this->time_task = new QThread_Task(*ui->label_time);
    this->time_task->moveToThread(this->time_thread);
    QObject::connect(this->time_thread, &QThread::started, this->time_task, &QThread_Task::timeTask);
    this->time_thread->start();

    // 支付页面初始化 - 传入this指针
    this->pay_ui = new pay_for(nullptr, this);
    pay_ui->setWindowFlags(Qt::WindowCloseButtonHint);
    pay_ui->setWindowTitle("支付页面");

    // 初始化天气定时器 - 每3分钟自动更新一次
    weatherTimer = new QTimer(this);
    weatherTimer->setInterval(3 * 60 * 1000); // 3分钟
    connect(weatherTimer, &QTimer::timeout, this, &ordler::requestWeather);

    // 程序启动后立即请求一次天气数据
    QTimer::singleShot(1000, this, &ordler::requestWeather);

    // 启动定时器
    weatherTimer->start();

    qDebug() << "天气自动更新已启动，每3分钟更新一次";
}

void ordler::http_init()
{
    this->weather_get = new QNetworkAccessManager(this);

    // 连接信号和槽
    QObject::connect(this->weather_get, &QNetworkAccessManager::finished,
                     this, &ordler::Show_Weather);
}

void ordler::requestWeather()
{
    if (!weather_get) {
        qDebug() << "天气网络管理器未初始化";
        return;
    }

    // 显示加载状态
    ui->label_Weather->setText("");
    Weather_mes = "更新中...";

    QUrl weatherUrl(GET_WEATHER_URL);
    QNetworkRequest request(weatherUrl);
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0");
    request.setRawHeader("Accept", "application/json");

    // 设置超时
    QTimer *timeoutTimer = new QTimer(this);
    timeoutTimer->setSingleShot(true);
    timeoutTimer->start(10000); // 10秒超时

    QNetworkReply *reply = weather_get->get(request);

    // 连接超时信号
    QObject::connect(timeoutTimer, &QTimer::timeout, [reply, timeoutTimer, this]()
    {
        if (reply && reply->isRunning())
        {
            reply->abort();
            qDebug() << "天气请求超时";
            ui->label_Weather->setText("请求超时");
            Weather_mes = "请求超时";
        }
        timeoutTimer->deleteLater();
    });

    // 连接完成信号，清理定时器
    QObject::connect(reply, &QNetworkReply::finished, [timeoutTimer]()
    {
        timeoutTimer->stop();
        timeoutTimer->deleteLater();
    });

    qDebug() << "正在请求天气数据...";
}

void ordler::Show_Weather(QNetworkReply *reply)
{
    if (!reply)
    {
        return;
    }

    // 检查回复状态
    if (reply->error() != QNetworkReply::NoError)
    {
        qDebug() << "天气网络请求错误:" << reply->errorString();

        // 根据错误类型显示不同的提示信息
        if (reply->error() == QNetworkReply::OperationCanceledError)
        {
            ui->label_Weather->setText("请求超时");
            Weather_mes = "请求超时";
        } else {
            ui->label_Weather->setText("网络错误");
            Weather_mes = "网络错误";
        }

        reply->deleteLater();
        return;
    }

    // 检查HTTP状态码
    QVariant statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
    if (statusCode.isValid() && statusCode.toInt() != 200)
    {
        qDebug() << "HTTP错误:" << statusCode.toInt();
        ui->label_Weather->setText("服务器错误");
        Weather_mes = "服务器错误";
        reply->deleteLater();
        return;
    }

    QByteArray weather_data = reply->readAll();
    reply->deleteLater();

    qDebug() << "天气API响应长度:" << weather_data.length();

    // 解析天气数据
    this->parseWeatherData(weather_data);
}

void ordler::parseWeatherData(const QByteArray &data)
{
    if (data.isEmpty())
    {
        qDebug() << "天气数据为空";
        ui->label_Weather->setText("无数据");
        Weather_mes = "无数据";
        return;
    }

    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(data, &parseError);

    if (parseError.error != QJsonParseError::NoError)
    {
        qDebug() << "JSON解析错误:" << parseError.errorString();
        ui->label_Weather->setText("数据解析失败");
        Weather_mes = "数据解析失败";
        return;
    }

    if (!jsonDoc.isObject())
    {
        qDebug() << "天气数据格式错误: 不是JSON对象";
        ui->label_Weather->setText("数据格式错误");
        Weather_mes = "数据格式错误";
        return;
    }

    QJsonObject rootObj = jsonDoc.object();

    // 检查API返回状态
    if (rootObj.contains("status") && rootObj["status"].isString())
    {
        QString status = rootObj["status"].toString();
        if (status != "ok")
        {
            qDebug() << "天气API返回错误状态:" << status;
            ui->label_Weather->setText("API错误");
            Weather_mes = "API错误";
            return;
        }
    }

    // 解析results数组
    if (rootObj.contains("results") && rootObj["results"].isArray())
    {
        QJsonArray resultsArray = rootObj["results"].toArray();
        if (resultsArray.isEmpty())
        {
            qDebug() << "天气数据为空";
            ui->label_Weather->setText("无数据");
            Weather_mes = "无数据";
            return;
        }

        QJsonObject resultObj = resultsArray.first().toObject();

        // 解析now对象
        if (resultObj.contains("now") && resultObj["now"].isObject())
        {
            QJsonObject nowObj = resultObj["now"].toObject();

            QString temperature = "未知";
            QString weatherText = "未知";

            if (nowObj.contains("temperature") && nowObj["temperature"].isString())
            {
                temperature = nowObj["temperature"].toString();
            }

            if (nowObj.contains("text") && nowObj["text"].isString())
            {
                weatherText = nowObj["text"].toString();
            }

            QString displayText = temperature + "°C " + weatherText;
            ui->label_Weather->setText(displayText);
            Weather_mes = displayText;

            qDebug() << "成功更新天气:" << Weather_mes;

        } else
        {
            qDebug() << "缺少now对象";
            ui->label_Weather->setText("数据不完整");
            Weather_mes = "数据不完整";
        }
    } else
    {
        qDebug() << "缺少results数组";
        ui->label_Weather->setText("数据格式错误");
        Weather_mes = "数据格式错误";
    }
}

void ordler::network_init()
{
    this->client = new QTcpSocket;
    QObject::connect(this->client,&QTcpSocket::connected,this,[&]()
    {
        qDebug()<<"连接服务器成功";
        // 连接成功后主动请求菜品数据
        this->client->write(QByteArray(GET_FOODS_INF));
    });
    QObject::connect(this->client,&QTcpSocket::disconnected,this,[&]()
    {
        qDebug()<<"与服务器断开连接";
        ui->food_listWidget->clear(); // 断开连接时清空列表
    });
    //先绑定再连接
    QObject::connect(this->client,&QTcpSocket::readyRead,this,&ordler::Get_Result);
    this->client->connectToHost(SERVER_IP,SERVER_PORT);
}

void ordler::Get_Result()
{
    recvBuffer.append(this->client->readAll());
    QDataStream bufferStream(&recvBuffer, QIODevice::ReadOnly);
    bufferStream.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    while (true)
    {
        qint64 currentPos = bufferStream.device()->pos();
        if (bufferStream.atEnd())
        {
            break; // 缓存已读完，退出循环
        }

        struct MyData md;
        bool parseSuccess = true;
        try
        {
            // 严格对应服务器序列化顺序
            bufferStream >> md.food_id >> md.food_kind >> md.food_name >> md.food_price >> md.food_pic;
        } catch (...)
        {
            parseSuccess = false;
        }

        // 优化2：解析失败时，仅跳过当前无效字节，不清理整个缓存
        if (!parseSuccess)
        {
            qDebug() << "解析数据失败，跳过当前无效字节";
            bufferStream.device()->seek(currentPos + 1);
            continue;
        }

        // 检查结束标记（所有菜品解析完毕）
        if (md.food_name == "END_OF_FOODS")
        {
            qDebug() << "接收完所有菜品数据，共解析" << ui->food_listWidget->count() << "条";
            recvBuffer.clear();
            break;
        }

        // 校验有效数据（过滤空项/无效数据）
        if (md.food_name.isEmpty() || md.food_price < 0 || md.food_id <= 0)
        {
            qDebug() << "收到无效菜品数据（空名/负价/无效ID），跳过";
            continue;
        }

        // 去重逻辑（保留）
        bool isDuplicate = false;
        for (int i = 0; i < ui->food_listWidget->count(); ++i)
        {
            QListWidgetItem *item = ui->food_listWidget->item(i);
            items *customItem = dynamic_cast<items*>(ui->food_listWidget->itemWidget(item));
            if (customItem && customItem->food_id == md.food_id)
            {
                isDuplicate = true;
                break;
            }
        }
        if (isDuplicate)
        {
            qDebug() << "菜品" << md.food_name << "（ID:" << md.food_id << "）已存在，跳过重复项";
            continue;
        }

        // 成功解析一条，添加到列表
        qDebug() << "接收有效菜品：" << md.food_id << md.food_name << md.food_kind;

        items * tdmj = new items(nullptr,
                                md.food_name,
                                md.food_kind,
                                md.food_pic,
                                md.food_id,
                                0,
                                md.food_price);

        QListWidgetItem * item = new QListWidgetItem(ui->food_listWidget);
        ui->food_listWidget->setItemWidget(item, tdmj);
        item->setSizeHint(tdmj->size());
    }
}


void ordler::on_huncai_btn_clicked()
{
    filterItemsByCategory("荤菜");
}

void ordler::on_vegtble_btn_clicked()
{
    filterItemsByCategory("蔬菜");
}

void ordler::on_rice_btn_clicked()
{
    filterItemsByCategory("炒饭");
}

void ordler::on_noddles_btn_clicked()
{
    filterItemsByCategory("面食");
}

void ordler::on_milk_btn_clicked()
{
    filterItemsByCategory("饮料");
}

void ordler::on_soup_btn_clicked()
{
    filterItemsByCategory("汤类");
}

void ordler::on_sever_btn_clicked()
{
    // 检查客户端连接状态
    if (!client || client->state() != QAbstractSocket::ConnectedState)
    {
        QMessageBox::warning(this, "网络错误", "与服务器连接断开，无法呼叫服务员");
        qDebug() << "服务器未连接，无法呼叫服务员";
        return;
    }

    // 构造呼叫服务员消息：标识符 + 桌号
    QString deskInfo = this->or_mes_2.desk_id;
    QByteArray message = QByteArray(CALL_WAITER) + deskInfo.toUtf8();
    
    // 发送消息到服务器
    qint64 bytesWritten = client->write(message);
    client->flush();
    
    if (bytesWritten > 0)
    {
        qDebug() << "已发送呼叫服务员请求，桌号：" << deskInfo;
        QMessageBox::information(this, "提示", "已呼叫服务员...", QMessageBox::Yes);
    } else
    {
        qDebug() << "发送呼叫服务员请求失败";
        QMessageBox::warning(this, "发送失败", "无法发送呼叫服务员请求");
    }
}

void ordler::on_order_list_btn_clicked()
{
    for (int i = 0; i < ui->food_listWidget->count(); ++i)
    {
        QListWidgetItem *item = ui->food_listWidget->item(i);
        // 获取自定义控件（你的菜品项是 items 类）
        items *foodItem = dynamic_cast<items*>(ui->food_listWidget->itemWidget(item));

        if (foodItem)
        {

            bool isMatch = (foodItem->food_number > 0);
            item->setHidden(!isMatch);
        }
    }
}

void ordler::on_pay_btn_clicked()
{
    //更新结构体，并把订单结构体与套接字传入pay_ui中
    if (pay_ui)
    {
        pay_ui->show();
    }
}


void ordler::filterItemsByCategory(const QString &targetCategory)
{
    // 遍历所有列表项
    for (int i = 0; i < ui->food_listWidget->count(); ++i)
    {
        QListWidgetItem *item = ui->food_listWidget->item(i);
        // 获取自定义控件（你的菜品项是 items 类）
        items *foodItem = dynamic_cast<items*>(ui->food_listWidget->itemWidget(item));

        if (foodItem)
        {
            bool isMatch = (foodItem->food_kind == targetCategory);
            item->setHidden(!isMatch);
        }
    }
    qDebug() << "已筛选显示" << targetCategory << "类别菜品";
}

void ordler::style_init()
{
    QString buttonStyle =
        "QPushButton {"
        "    background-color: rgba(247, 200, 135, 20);"
        "    font: 20pt 'Agency FB';"
        "}"
        "QPushButton:hover {"
        "    background-color: rgba(247, 200, 135, 128);"
        "}";

    ui->huncai_btn->setStyleSheet(buttonStyle);
    ui->vegtble_btn->setStyleSheet(buttonStyle);
    ui->rice_btn->setStyleSheet(buttonStyle);
    ui->noddles_btn->setStyleSheet(buttonStyle);
    ui->milk_btn->setStyleSheet(buttonStyle);
    ui->soup_btn->setStyleSheet(buttonStyle);
    ui->order_list_btn->setStyleSheet(buttonStyle);
    ui->pay_btn->setStyleSheet(buttonStyle);
    ui->sever_btn->setStyleSheet(buttonStyle);
}

void ordler::on_dk_btn_clicked()
{
    if (!this->client) {
        qDebug() << "客户端未初始化";
        return;
    }

    if (this->client->state() == QAbstractSocket::ConnectedState) {
        this->client->disconnectFromHost();
        if (this->client->state() != QAbstractSocket::UnconnectedState) {
            this->client->waitForDisconnected(1000);
        }
        qDebug() << "已主动断开与服务器的连接";
        QMessageBox::information(this, "连接状态", "已断开与服务器的连接");
    } else {
        qDebug() << "当前未连接到服务器";
        QMessageBox::information(this, "连接状态", "当前未连接到服务器");
    }
}

void ordler::on_flush_btn_clicked()
{
    // 1. 清空接收缓存
    recvBuffer.clear();

    // 2. 彻底清理旧数据
    for (int i = 0; i < ui->food_listWidget->count(); ++i)
    {
        QListWidgetItem *item = ui->food_listWidget->item(i);
        items *customItem = dynamic_cast<items*>(ui->food_listWidget->itemWidget(item));
        if (customItem) delete customItem;
        delete item;
    }
    ui->food_listWidget->clear();
    qDebug() << "已清空旧菜品列表和接收缓存，准备重新获取";

    // 3. 清空 socket 接收缓冲区
    client->readAll(); // 读取并丢弃所有残留数据

    // 4. 发送请求
    QString Order = GET_FOODS_INF;
    QByteArray order = Order.toUtf8();
    this->client->write(order);
}

void ordler::on_exit_btn_clicked()
{
    qDebug() << "点击退出按钮，释放所有资源...";

    // 断开网络连接
    if (client && client->state() == QAbstractSocket::ConnectedState)
    {
        client->disconnectFromHost();
        if (client->state() != QAbstractSocket::UnconnectedState)
        {
            client->waitForDisconnected(1000);
        }
    }

    // 关闭窗口
    this->close();

    qDebug() << "客户端已退出";
}
