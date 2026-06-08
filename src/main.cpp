#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("TypingTrainer");
    app.setOrganizationName("TypingTrainer");

    MainWindow w;
    w.show();

    return app.exec();
}
