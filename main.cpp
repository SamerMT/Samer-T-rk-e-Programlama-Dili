#include <QApplication>
#include "samer.h"

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    samer w;  
    w.show();

    return a.exec();  
}