#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "contactdialog.h"

#include<QSqlQuery>//执行sql语句
#include<QSqlError>//获得报错信息
#include<QDebug>//调试
#include<QMessageBox>//弹窗
#include<QHBoxLayout>
#include<QHeaderView>
#include<QModelIndex>
#include <QSqlRecord>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //创建表格
    tableView =new QTableView(this);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);//选中整行
    setCentralWidget(tableView);//让表格铺满整个主窗口中心区域
    setupUI();//初始化界面
    initDatabase();//数据库初始函数

}

MainWindow::~MainWindow()
{
    delete ui;
}


//初始化界面
void MainWindow::setupUI()
{
    // 1. 创建顶部控件
    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("输入姓名或电话搜索");//提示信息

    btnAdd =new QPushButton("新增",this);
    btnDelete = new QPushButton("删除",this);
    btnExport =new QPushButton("导出",this);

    //2.创建水平布局
    QHBoxLayout *topLayout =new QHBoxLayout;
    topLayout->addWidget(searchEdit);
    topLayout->addWidget(btnAdd);
    topLayout->addWidget(btnDelete);
    topLayout->addWidget(btnExport);

    //3.创建表格
    tableView = new QTableView(this);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);//选中整行

    //4.创建垂直布局
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addLayout(topLayout);//先放顶排
    mainLayout->addWidget(tableView);//再放表格

    //5.创建一个中心部件，把主布局放进去
    QWidget * central =new QWidget(this);
    central->setLayout(mainLayout);
    setCentralWidget(central);//设置为主窗口中心

    //6.连接信号和槽
    connect(btnAdd,&QPushButton::clicked,this,&MainWindow::onAdd);
    connect(btnDelete,&QPushButton::clicked,this,&MainWindow::onDelete);
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearch);
    connect(btnExport, &QPushButton::clicked, this, &MainWindow::onExport);
}


//初始化数据库
void MainWindow::initDatabase()
{
    //1.链接数据库
    db =QSqlDatabase::addDatabase("QSQLITE");//添加SQLite驱动
    db .setDatabaseName("contact.de");//数据库文件名
    if(!db.open())
    {
        QMessageBox::critical(this, "错误", "数据库打开失败：" + db.lastError().text());
        return;
    }

    //2.创建表
    QSqlQuery query(db);
    bool ok =query.exec(
        "CREATE TABLE IF NOT EXISTS contacts("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "phone TEXT NOT NULL,"
        "email TEXT,"
        "address TEXT)"
        );
    if(!ok)
    {
        QMessageBox::critical(this, "错误", "建表失败：" + query.lastError().text());
        return;
    }

    //3.创建模型，绑定数据库和表
    model =new QSqlTableModel(this,db);
    model->setTable("contacts");//指定表
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);//手动提交修改
    model->select();//查询所有数据

    // 设置表头中文显示
    model->setHeaderData(1, Qt::Horizontal, "姓名");
    model->setHeaderData(2, Qt::Horizontal, "电话");
    model->setHeaderData(3, Qt::Horizontal, "邮箱");
    model->setHeaderData(4, Qt::Horizontal, "地址");

    // 4. 把模型设置给界面上的 tableView
    tableView->setModel(model);

    //5.小修改
    // 隐藏 id 列
    tableView->hideColumn(0);
    //改变显示信息的比例
    tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);//horizontalHeader()是调教比例函数，Stretch：自动均匀分配比例
    //防止表头高亮
    tableView->horizontalHeader()->setHighlightSections(false);
    //隐藏表格的序号
    tableView->verticalHeader()->setVisible(false);

}



//添加功能
void MainWindow::onAdd()
{
    QString name, phone, email, address;
    //调用对话框获得输入
    if(!ContactDialog::getContactInfo(this,name,phone,email,address))
    {
        return;//用户输入不合法，直接返回
    }

    //准备sql插入语句
    QSqlQuery query(db);//使用db，确保init成功
    query.prepare("INSERT INTO contacts(name,phone,email,address)"
                  "VALUES(:name,:phone,:email,:address)");
    query.bindValue(":name",name);
    query.bindValue(":phone",phone);
    query.bindValue(":email",email);
    query.bindValue(":address",address);

    if(!query.exec())
    {
        QMessageBox::warning(this, "错误", "添加联系人失败：" + query.lastError().text());
        return;
    }
    // 刷新表格，显示新数据
    model->select();

}

//删除功能
void MainWindow::onDelete()
{
    QModelIndex currentIndex = tableView->currentIndex();//获取用户选择的位置
    if(!currentIndex.isValid())
    {
        QMessageBox::information(this,"提示","先在表格中选一个联系人");//判断是否选中，如果没选择就给出提示，并退出
        return;
    }

    int row =currentIndex.row();//返回读取行数的行号
    int id =model->record(row).value("id").toInt();//取出整行信息，并将id转换为int类型
    QString name =model->record(row).value("name").toString();//取出名字信息
    QMessageBox::StandardButton reply;
    // 返回值是一个枚举，表示用户点了哪个按钮
    reply = QMessageBox::question(this, "确认删除",
                                  QString("确定要删除联系人 \"%1\" 吗？").arg(name),
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes)
        return;  // 提前返回，不做删除操作
    //创建一个QSqlQuery对象，绑定db数据库
    QSqlQuery query(db);
    query.prepare("DELETE FROM contacts WHERE id = ?");//准备一条删除语句，用‘？’作为占位符
    query.bindValue(0,id);//把真实id放置占位符上
    if (!query.exec())
    {
        // 如果执行失败（比如数据库被锁），弹出错误提示
        QMessageBox::warning(this, "错误", "删除失败：" + query.lastError().text());
        return;
    }
    //刷新表格显示
     model->select();

}


//搜索功能
void MainWindow::onSearch(const QString &text)
{
    if(text.isEmpty())
    {
        model->setFilter("");//表示清空过滤条件，恢复显示所有数据
    }else
    {
        QString filter =QString("name LIKE '%%1%' OR phone LIKE '%%1%'").arg(text);//进行匹配
        model->setFilter(filter);
    }

    //更新查询的数据
    model->select();

}


//导出信息


void MainWindow::onExport()
{
    //弹出保存文件对话框
    QString fileName = QFileDialog::getSaveFileName(
        this,                   // 父窗口
        "导出通讯录",            // 对话框标题
        "contacts.csv",         // 默认文件名
        "CSV 文件 (*.csv)"      // 过滤器，只显示 .csv 文件
        );

    //如果点击取消，返回
    if(fileName.isEmpty())
    {
        return;
    }

    //创建并保存文件
    QFile file(fileName);
    //以“只写”和“文本”模式打开
    if(!file.open(QIODevice::WriteOnly|QIODevice::Text))
    {
        QMessageBox::warning(this, "错误", "无法创建文件：" + file.errorString());
        return;
    }

    //用 QTextStream 写入内容
    QTextStream out(&file);
    out << QChar(0xFEFF);  // 写入 UTF-8 BOM

    out << "姓名,电话,邮箱,地址\n";

    for (int i = 0; i < model->rowCount(); ++i)
    {
        QString name    = model->record(i).value("name").toString();
        QString phone   = model->record(i).value("phone").toString();
        QString email   = model->record(i).value("email").toString();
        QString address = model->record(i).value("address").toString();
        out << name << "," << phone << "," << email << "," << address << "\n";
    }

    file.close();
    QMessageBox::information(this, "成功", "通讯录已导出到：" + fileName);

}

