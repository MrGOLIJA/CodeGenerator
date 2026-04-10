#include "ReaderXML.h"
#include <QDebug> 

ReaderXML::ReaderXML(QString filename) {
	QFile* file = new QFile(filename);
	if (!file->open(QIODevice::ReadOnly | QIODevice::Text)) {
		qDebug() << "Failed open file";
	}
	
	reader.setDevice(file);
}

ReaderXML::~ReaderXML() {
	//reader.clear();
}

void ReaderXML::parse() {
	while(!reader.isEndDocument()) {
		reader.readNext();
		if (reader.isStartElement()) {
			if (reader.name() == "Block") {
				auto blockType = reader.attributes().value("BlockType");
				if (blockType == "Inport") {
					parseBlockInport();
					reader.readNext();
				}
				else if (blockType == "Sum") {
					parseBlockSum();
					reader.readNext();
				}
				else if (blockType == "Gain") {
					parseGainBlock();
					reader.readNext();
				}
				else if (blockType == "UnitDelay") {
					parseDelayBlock();
					reader.readNext();
				}
				else if (blockType == "Outport") {
					Block block;
					block.type = Type::Output;
					block.name = reader.attributes().value("Name").toString();
					block.SID = reader.attributes().value("SID").toString().toInt();
					outputBlocks.append(block);
					reader.readNext();
				}
			}
			else if (reader.name() == "Line") {
				auto lineType = reader.attributes().value("Line");
				Line line;
				parseLine(line);
			}
		}
	}
}

void ReaderXML::parseLine(Line& line) {
	reader.readNext();
	while (!(reader.isEndElement() && reader.name() == "Line")) {
		reader.readNext();
		if (reader.isStartElement()) {
			if (reader.name() == "P") {
				QString pName = reader.attributes().value("Name").toString();
				QString value = reader.readElementText();
				if (pName == "Src") {
					QStringList list = value.split("#");
					line.inSID = list[0].toInt();
				}
				else if (pName == "Dst") {
					QStringList list = value.split("#");
					line.outSID.append(list[0].toInt());
				}
				else if (pName == "Branch") {
					reader.readNext();
					if (reader.name() == "P") {
						QString pName = reader.attributes().value("Name").toString();
						QString value = reader.readElementText();
						if (pName == "Dst") {
							QStringList list = value.split("#");
							line.outSID.append(list[0].toInt());
						}
					}
				}
				
			}
		}
	}
	lines.append(line);
}

void ReaderXML::parseBlockInport(){
	InportBlock block;
	block.type = Type::Inport;
	block.name = reader.attributes().value("Name").toString();
	block.SID = reader.attributes().value("SID").toString().toInt();

	reader.readNext();
	while (!(reader.isEndElement() && reader.name() == "Block")) {
		reader.readNext();
		if (reader.isStartElement()) {
			if (reader.name() == "P") continue;
			else if (reader.name() == "Port") {
				parsePort(block);
			}
		}
	}

	inBlocks.append(block);
}

void ReaderXML::parsePort(InportBlock& inblock) {
	while (!(reader.isEndElement() && reader.name() == "Port")) {
		reader.readNext();
		if (reader.isStartElement() && reader.name() == "P") {
			QString pName = reader.attributes().value("Name").toString();
			QString value = reader.readElementText();

			if (pName == "PortNumber") {
				inblock.port.portNumber = value.toInt();
			}
			else if (pName == "Name") {
				inblock.port.portName = value;
			}
		}
	}
}

void ReaderXML::parseBlockSum() {
	SumBlock block;
	block.type = Type::Sum;
	block.name = reader.attributes().value("Name").toString();
	block.SID = reader.attributes().value("SID").toString().toInt();

	while (!(reader.isEndElement() && reader.name() == "Block")) {
		reader.readNext();
		if (reader.isStartElement() && reader.name() == "P") {
			auto attr = reader.attributes();
			QString name = attr.value("Name").toString();
			QString value = reader.readElementText();

			if (name == "Ports") {
				QStringList list = value.mid(1, value.length() - 2).split(", ");
				for (const auto& l : list) {
					block.ports.append(l.toInt());
				}	
			}
			else if (name == "PortNumber") {
				block.port.portNumber = value.toInt();
			}
			else if (name == "Name") {
				block.port.portName = value;
			}
			else if (name == "Inputs") {
				int i = 1;
				for (const auto& v : value) {
					block.inputs[i++] = v.toLatin1();
				}
			}
		}
	}
	sumBlocks.append(block);
}

void ReaderXML::parseGainBlock() {
	GainBlock block;
	block.type = Type::Gain;
	block.name = reader.attributes().value("Name").toString();
	block.SID = reader.attributes().value("SID").toString().toInt();

	while (!(reader.isEndElement() && reader.name() == "Block")) {
		reader.readNext();
		if (reader.isStartElement() && reader.name() == "P") {
			auto attr = reader.attributes();
			QString name = attr.value("Name").toString();
			QString value = reader.readElementText();
			if (name == "Gain") {
				if (value.contains('.')) {
					block.gain.d = value.toDouble();
				}
				else {
					block.gain.i = value.toInt();
				}
			}
		}
	}
	gainBlocks.append(block);
}

void ReaderXML::parseDelayBlock() {
	DelayBlock block;
	block.type = Type::Gain;
	block.name = reader.attributes().value("Name").toString();
	block.SID = reader.attributes().value("SID").toString().toInt();

	while (!(reader.isEndElement() && reader.name() == "Block")) {
		reader.readNext();
		if (reader.isStartElement() && reader.name() == "P") {
			auto attr = reader.attributes();
			QString name = attr.value("Name").toString();
			QString value = reader.readElementText();

			if (name == "SampleTime") {
				block.ts = value.toDouble();
			}
		}
	}
	delayBlocks.append(block);
}