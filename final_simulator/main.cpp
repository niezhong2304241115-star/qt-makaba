#include "simulator.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Simulator simulator;
    simulator.start();
    return a.exec();
}
