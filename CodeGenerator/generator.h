#pragma once
#include "ReaderXML.h"
#include <QVariant>

class Generator
{
public:
	Generator(ReaderXML* reader);
	~Generator();

	bool generateCode();
private:
	bool writeStruct();
	bool writeHeader();
	bool writeStep();

	QFile* file;
	ReaderXML* reader;
	QHash<QPair<int, QString>, QHash<int, QString>> ioSID;
	QList<Block> blocks;
};

