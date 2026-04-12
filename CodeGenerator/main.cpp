#include <QtCore/QCoreApplication>
#include "ReaderXML.h"
#include "generator.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    ReaderXML* reader = new ReaderXML("model.xml");
    reader->parse();
    Generator* generator = new Generator(reader);
    generator->generateCode();
   
    return app.exec();
}
