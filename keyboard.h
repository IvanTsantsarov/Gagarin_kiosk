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

    friend class LineEdit;

    bool mIsUpdatePosition;
    QLineEdit* mLineEdit;
    QTimer mTimer;
    bool mCanShow;

    bool setLineEdit(QLineEdit *lineEdit = NULL);
public:
    explicit Keyboard();
    ~Keyboard();

    void buttonClicked(ButtonKBD* btn);
    void initButtons(QLayout* layout);
    void showUnder(QLineEdit* lineEdit);

signals:

public slots:

private slots:
    void onUpdatePosition();
    void onCanShowElapsed();

};

#endif // WIDGETPAD_H
