#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow* myApp = new MainWindow();
    myApp->setWindowTitle("SOLVER");
    myApp->show();

    return app.exec();
}