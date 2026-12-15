#include "imagewimdow.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    ImageWimdow w;
    w.show();
    return QApplication::exec();
}
