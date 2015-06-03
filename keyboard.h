#ifndef WIDGETPAD_H
#define WIDGETPAD_H

#include <QWidget>
#include <QTimer>

class QLineEdit;
class ButtonKBD;
class QLayout;

class Keyboard : public QWidget
{
    Q_OBJECT
    QLineEdit* mLineEdit;
    QTimer mTimer;
    bool mCanShow;
public:
    explicit Keyboard();
    ~Keyboard();

    bool setLineEdit(QLineEdit *lineEdit = NULL);
    void buttonClicked(ButtonKBD* btn);

    void initButtons(QLayout* layout);
signals:

public slots:

private slots:
    void onUpdatePosition();
    void onCanShowElapsed();

};

#endif // WIDGETPAD_H
