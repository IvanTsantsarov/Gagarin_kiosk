#ifndef WIDGETPAD_H
#define WIDGETPAD_H

#include <QWidget>

class QLineEdit;
class ButtonKBD;
class QPropertyAnimation;
class QLayout;

class Keyboard : public QWidget
{
    Q_OBJECT
    QLineEdit* mLineEdit;
    QPropertyAnimation* mAnim;
public:
    explicit Keyboard();
    ~Keyboard();

    bool setLineEdit(QLineEdit *lineEdit);
    void buttonClicked(ButtonKBD* btn);

    void initButtons(QLayout* layout);
signals:

public slots:
};

#endif // WIDGETPAD_H
