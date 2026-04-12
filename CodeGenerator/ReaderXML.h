#pragma once
#include <QXmlStreamReader>
#include <QFile>
#include <QHash>
#include <QDebug>

enum class Type {
	Inport = 0,
	Sum = 1,
	Gain = 2,
	Output = 3,
	Delay = 4
};

struct Block {
	virtual ~Block() {};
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
	QList<QPair<int,int>> inSIDs;
};

struct InportBlock : Block {
	~InportBlock() override {}
	Port port;
};

struct SumBlock : Block {
	~SumBlock() override {}
	QList<int> ports;
	QHash<int, char> inputs = { {2, '+'}, {1, '+'} };
	Port port;
};

struct GainBlock : Block {
	~GainBlock() override {}
	union
	{
		double d;
		int i = 0;
	}gain;
};

struct DelayBlock : Block{
	~DelayBlock() override {}
	int delay;
};

class ReaderXML
{
public:
	ReaderXML(QString filename);
	~ReaderXML();
	void parse();

	const QList<Line> getLines() const { return lines; }
	const QList<Block*> getBlocks() const { return blocks; }
	const QList<QPair<int, QList<QPair<int, int>>>> getIO_SID() const;

	Block* findBlock(int SID) const;

private:
	QFile* file = nullptr;

	QList<Line> lines;

	QList<Block*> blocks;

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

