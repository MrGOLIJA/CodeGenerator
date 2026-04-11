#include <QtCore/QCoreApplication>
#include "ReaderXML.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    ReaderXML* reader = new ReaderXML("model.xml");
    reader->parse();
   
    return app.exec();
}
