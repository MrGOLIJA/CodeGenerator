#include <QtCore/QCoreApplication>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QFile file("model.xml");
    file.open(, QIODevice::ReadOnly);

    return app.exec();
}
