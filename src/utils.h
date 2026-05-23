#pragma once

#include <QLineEdit>
#include <QKeyEvent>

static const int g_button_width = 100;
static const int g_button_height = 30;
static const QSize g_button_size(g_button_width, g_button_height);

class MyLineEdit : public QLineEdit
{
public:
    MyLineEdit(QString value, QWidget* parent = nullptr) : QLineEdit(value, parent) 
    {
        bool isOk = false;
        old_value = value.toDouble(&isOk);
        if (!isOk) old_value = 0.0;
    }

    bool isCallOk = false;
    bool isPressEsc = false;
    double old_value = 0.0;
    double i_old_value = 0;

    void keyPressEvent(QKeyEvent* event) override
    {
        if (event->key() == Qt::Key_Plus ||
            event->key() == Qt::Key_plusminus ||
            event->key() == Qt::Key_Minus ||
            event->key() == Qt::Key_Comma)
        {
            return;
        }
        else if (event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return)
        {
            isCallOk = true;
            editingFinished();
            if (isCallOk == true)
            {
                QLineEdit::keyPressEvent(event);
                isCallOk = false;
            }
        }
        else if (event->key() == Qt::Key_Escape)
        {
            isPressEsc = true;
            QLineEdit::keyPressEvent(event);
        }
        else
        {
            QLineEdit::keyPressEvent(event);
        }
    }

    void mouseDoubleClickEvent(QMouseEvent* e) override
    {
        selectAll();
    }
};