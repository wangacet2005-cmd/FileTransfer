#include <QApplication>
#include "ui/mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("FileTransfer");
    app.setApplicationVersion("1.0");

    MainWindow w;
    w.show();
    return app.exec();
}