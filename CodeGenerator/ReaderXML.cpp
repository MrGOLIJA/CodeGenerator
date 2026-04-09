#include "ReaderXML.h"

ReaderXML::ReaderXML(QString filename) {
	QFile file(filename);
	file.open(QIODevice::ReadOnly);
	
	reader.addData(file.readAll());

}