#ifndef CONTACTDIALOG_H
#define CONTACTDIALOG_H

#include <QDialog>

namespace Ui {
class ContactDialog;
}

class ContactDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ContactDialog(QWidget *parent = nullptr);
    ~ContactDialog();

    //静态方法，用户通过传入数据判断并传出数据
static bool getContactInfo(QWidget *parent,
                           QString &name,
                           QString &phone,
                           QString &email,
                           QString &address
                               );




private:
    Ui::ContactDialog *ui;
};

#endif // CONTACTDIALOG_H
