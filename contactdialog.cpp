#include "contactdialog.h"
#include "ui_contactdialog.h"
#include<QMessageBox>
#include<QPushButton>

ContactDialog::ContactDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ContactDialog)
{
    ui->setupUi(this);
    //确认按钮，接受对话框
    connect(ui->btnOk,&QPushButton::clicked,this,&QDialog::accept);
    //取消按钮，拒绝对话框
    connect(ui->btnCancel,&QPushButton::clicked,this,&QDialog::reject);
}

ContactDialog::~ContactDialog()
{
    delete ui;
}


bool ContactDialog::getContactInfo(QWidget *parent,
                                   QString &name,
                                   QString &phone,
                                   QString &email,
                                   QString &address)
{
    ContactDialog dlg(parent);
    if (dlg.exec() == QDialog::Accepted)
    {
        // 获取用户输入，去除首尾空白
        name    = dlg.ui->editName->text().trimmed();
        phone   = dlg.ui->editPhone->text().trimmed();
        email   = dlg.ui->editEmail->text().trimmed();
        address = dlg.ui->editAddress->text().trimmed();

        // 基本验证：姓名和电话不能为空
        if (name.isEmpty() || phone.isEmpty())
        {
            QMessageBox::warning(parent, "提示", "姓名和电话不能为空！");
            return false;
        }
        return true;
    }
    return false;
}