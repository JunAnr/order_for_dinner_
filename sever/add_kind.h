#ifndef ADD_KIND_H
#define ADD_KIND_H

#include <QMainWindow>
#include <QFileDialog>
#include <QMessageBox>
#include <QtDebug>
#include <QScreen>

namespace Ui {
class Add_kind;
}

class Add_kind : public QMainWindow
{
    Q_OBJECT

public:
    explicit Add_kind(QWidget *parent = nullptr);
    ~Add_kind();
    void ui_init();

    // 获取用户输入数据的接口
    QString getKind() const { return m_kind; }
    QString getName() const { return m_name; }
    int getPrice() const { return m_price; }
    QString getPicPath() const { return m_picPath; }

signals:
    void submitSuccess(); // 提交成功信号
    void cancelClicked(); // 取消信号

private slots:
    void on_choce_pic_clicked();
    void on_submit_clicked();
    void on_cancel_clicked();

private:
    Ui::Add_kind *ui;
    // 存储用户输入数据
    QString m_kind;
    QString m_name;
    int m_price; // 菜品价格（int类型匹配数据库）
    QString m_picPath; // 图片路径
    QString *m_filePath; // 图片选择路径指针（需初始化）
};

#endif // ADD_KIND_H
