#ifndef MESSAGEBOX_H
#define MESSAGEBOX_H

#include <QDialog>

class QMovie;

namespace Ui {
class MessageBox;
}

class MessageBox : public QDialog
{
    Q_OBJECT

    QMovie* mIconAnim;
    bool mResult;
    void setVisible(bool visible);
    void animate();
    void showInfo(QString text, QString note);
    void showQuestion(QString text, QString note);
    void showError(QString text, QString note);
    void showWarning(QString text, QString note);
    void showWait(QString text, QString note);
    void showChat(QString text, QString sender);
    QString getChatAnswer();

public:
    explicit MessageBox(QWidget *parent = 0);
    ~MessageBox();

    static void info(QString text, QString note = QString());
    static bool question(QString text, QString note = QString());
    static void error(QString text, QString note = QString());
    static QString chat(QString text, QString sender);
    static void warning(QString text, QString note = QString());
    static void waitShow(QString text, QString note = QString() );
    static void waitHide();

    void waiting(bool isShow = true);
private slots:
    void on_btnOK_clicked();
    void on_btnCancel_clicked();

    void on_editChat_returnPressed();

    void on_editChat_textChanged(const QString&);

    void on_btnSend_clicked();

private:
    Ui::MessageBox *ui;

};

#endif // MESSAGEBOX_H
