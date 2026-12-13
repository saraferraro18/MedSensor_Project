#include <QApplication>
#include "view/mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);


    // Passaggio di AppDataManager al costruttore di MainWindow
    MainWindow w;
    w.show();

    return a.exec();
}
