#pragma once
#include <QXmlStreamReader>
#include <QFile>
#include <QHash>

enum class Type {
	Inport = 0,
	Sum = 1,
	Gain = 2,
	Output = 3
};

struct Block {
	Type type;
	QString name;
	int SID;
};

struct Port {
	int portNumber;
	QString portName;
};

struct Line {
	int inSID;
	QList<int> outSID;
};

struct InportBlock : Block {
	Port port;
};

struct SumBlock : Block {
	QList<int> ports;
	QHash<int, char> inputs = { {2, '+'}, {1, '+'} };
	Port port;
};

struct GainBlock : Block {
	union gain
	{
		double d;
		int i = 0;
	}gain;
};

struct DelayBlock : Block{
	int ts;
};

class ReaderXML
{
public:
	ReaderXML(QString filename);
	~ReaderXML();
	void parse();
private:
	QList<InportBlock> inBlocks;
	QList<SumBlock> sumBlocks;
	QList<GainBlock> gainBlocks;
	QList<DelayBlock> delayBlocks;
	QList<Block> outputBlocks;
	QList<Line> lines;

	QXmlStreamReader reader;
	QHash<QString, QString> hash;

	void parseLine(Line& line);

	void parseBlockInport();
	void parsePort(InportBlock& inblock);

	void parseBlockSum();

	void parseGainBlock();

	void parseDelayBlock();
};

