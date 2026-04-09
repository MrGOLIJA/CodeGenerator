#pragma once
#include <QXmlStreamReader>
#include <QFile>

class ReaderXML
{
public:
	ReaderXML(QString filename);
	~ReaderXML();
private:
	QXmlStreamReader reader;
	void parse();
};

