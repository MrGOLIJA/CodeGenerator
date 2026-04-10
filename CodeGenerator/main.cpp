#include <QtCore/QCoreApplication>
#include "ReaderXML.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    ReaderXML* reader = new ReaderXML("model.xml");
    reader->parse();
    QHash<int, QList<int>> SID_in_SID_out;
    for (const auto& l : reader->getLines()) {
        SID_in_SID_out[l.outSID] = l.inSID;
    }
    QFile* file = new QFile("code_generator.c");
    if (!file->open(QIODevice::WriteOnly)) {
        debug("Failed open file");
        return -1;
    }
    file->write("");
    file->close();
    return app.exec();
}
