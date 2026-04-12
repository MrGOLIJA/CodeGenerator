#pragma once
#include "ReaderXML.h"
#include <QVariant>

constexpr const char* nameStruct = "model";
constexpr const char* exit_ports = "ext_ports";
constexpr const char* nameExitStruct = "ExitPorts";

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
	bool writeExitPorts();

	QFile* file;
	ReaderXML* reader;
	QList<Block> blocks;
};

