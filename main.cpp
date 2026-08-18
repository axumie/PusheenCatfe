#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    MainWindow w;
    a.setWindowIcon(QIcon(":/images/pus3.png"));
    a.setStyleSheet("QMainWindow { background-color: #fff0f5; }");
    w.show();

    return a.exec();
}
