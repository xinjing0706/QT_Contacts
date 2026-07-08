#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QSqlTableModel>  //数据库
#include<QTableView>      //表格
#include <QLineEdit>      // 搜索输入框
#include <QPushButton>    //按钮

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    QSqlDatabase db;//数据库链接对象
    QSqlTableModel *model;//表格模型
    QTableView *tableView;//表格

    QLineEdit   *searchEdit;   // 搜索输入框
    QPushButton *btnAdd;       // 新增按钮
    QPushButton *btnDelete;    // 删除按钮
    QPushButton *btnExport;    // 导出按钮

    void initDatabase();       // 初始化数据库
    void setupUI();            // 新增：初始化界面布局的函数

private slots:                 // 槽函数，响应按钮点击
    void onAdd();              // 新增联系人
    void onDelete();           // 删除联系人
    void onSearch(const QString &text);  // 搜索（参数是输入框当前文字）
    void onExport();           // 导出
};
#endif // MAINWINDOW_H
