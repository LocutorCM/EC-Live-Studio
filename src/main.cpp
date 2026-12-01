#include <QApplication>
#include "MainWindow.h"
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("EC Live Studio");
    QApplication::setOrganizationName("LocutorCM");
    MainWindow window;
    window.show();
    return app.exec();
}
