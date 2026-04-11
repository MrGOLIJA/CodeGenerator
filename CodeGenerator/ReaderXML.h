#pragma once
#include <QXmlStreamReader>
#include <QFile>
#include <QHash>
#include <QDebug>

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
	int outSID;
	QString nameOut;
	QHash<int,QString> inSID;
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
	union
	{
		double d;
		int i = 0;
	}gain;
};

struct DelayBlock : Block{
	int delay;
};

class ReaderXML
{
public:
	ReaderXML(QString filename);
	~ReaderXML();
	void parse();

	const QList<InportBlock>& getInBlocks() const { return inBlocks; }
	const QList<SumBlock>& getSumBlocks() const { return sumBlocks; }
	const QList<GainBlock>& getGainBlocks() const { return gainBlocks; }
	const QList<DelayBlock>& getDelayBlocks() const { return delayBlocks; }
	const QList<Block>& getOutputBlocks() const { return outputBlocks; }
	const QList<Line>& getLines() const { return lines; }
	const QHash<QPair<int, QString>, QHash<int, QString>>& getIO_SID() const;

private:
	QFile* file = nullptr;

	QList<InportBlock> inBlocks;
	QList<SumBlock> sumBlocks;
	QList<GainBlock> gainBlocks;
	QList<DelayBlock> delayBlocks;
	QList<Block> outputBlocks;
	QList<Line> lines;

	QList<Block> blocks;

	QHash<int, QList<int>> SIDin_SIDout;
 
	QXmlStreamReader reader;
	QHash<QString, QString> hash;

	const QString findName(int SID) const;

	void parseLine(Line& line);

	void parseBlockInport();
	void parsePort(InportBlock& inblock);

	void parseBlockSum();

	void parseGainBlock();

	void parseDelayBlock();
};

