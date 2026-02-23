
// main.cpp 
#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);   // Qt must be started first
    MainWindow window;              // create the main window
    window.show();                  // display it
    return app.exec();              // run the event loop (waits for user input)
}
