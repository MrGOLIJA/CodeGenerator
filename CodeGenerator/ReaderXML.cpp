#include "ReaderXML.h"

ReaderXML::ReaderXML(QString filename) {
	file = new QFile(filename);
	
	reader.setDevice(file);
}

ReaderXML::~ReaderXML() {
	//reader.clear();
}

void ReaderXML::parse() {
	if (!file->open(QIODevice::ReadOnly | QIODevice::Text)) {
		qDebug() << "Failed open file";
	}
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
					Block* block = new Block;
					block->type = Type::Output;
					block->name = reader.attributes().value("Name").toString();
					block->SID = reader.attributes().value("SID").toString().toInt();
					blocks.append(block);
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
	file->close();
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
					line.outSID = list[0].toInt();
				}
				else if (pName == "Dst") {
					QStringList list = value.split("#in:");
					line.inSIDs.append({ list[0].toInt(),list[1].toInt() });
				}				
			}
		}
	}
	lines.append(line);
}

const QString ReaderXML::findName(int SID) const {
	for (const auto& b : blocks) {
		if (b->SID == SID) {
			switch (b->type)
			{
				case Type::Inport:
					return b->name + "inPort";
				case Type::Sum:
					return b->name + "Sum";
				case Type::Gain:
					return b->name + "Gain";
				case Type::Output:
					return b->name + "Output";
				case Type::Delay:
					return b->name + "Delay";
			default:
				return "";
			}
		}
	}
}

void ReaderXML::parseBlockInport(){
	InportBlock* block = new InportBlock();
	block->type = Type::Inport;
	block->name = reader.attributes().value("Name").toString().replace(' ', '_');;
	block->SID = reader.attributes().value("SID").toString().toInt();

	reader.readNext();
	while (!(reader.isEndElement() && reader.name() == "Block")) {
		reader.readNext();
		if (reader.isStartElement()) {
			if (reader.name() == "P") continue;
			else if (reader.name() == "Port") {
				parsePort(*block);
			}
		}
	}

	blocks.append(block);
}

void ReaderXML::parsePort(InportBlock& inblock) {
	while (!(reader.isEndElement() && reader.name() == "Port")) {
		reader.readNext();
		if (reader.isStartElement() && reader.name() == "P") {
			QString pName = reader.attributes().value("Name").toString().replace(' ', '_');;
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
	SumBlock* block = new SumBlock();
	block->type = Type::Sum;
	block->name = reader.attributes().value("Name").toString().replace(' ', '_');;
	block->SID = reader.attributes().value("SID").toString().toInt();

	while (!(reader.isEndElement() && reader.name() == "Block")) {
		reader.readNext();
		if (reader.isStartElement() && reader.name() == "P") {
			auto attr = reader.attributes();
			QString name = attr.value("Name").toString();
			QString value = reader.readElementText();

			if (name == "Ports") {
				QStringList list = value.mid(1, value.length() - 2).split(", ");
				for (const auto& l : list) {
					block->ports.append(l.toInt());
				}	
			}
			else if (name == "PortNumber") {
				block->port.portNumber = value.toInt();
			}
			else if (name == "Name") {
				block->port.portName = value;
			}
			else if (name == "Inputs") {
				int i = 1;
				for (const auto& v : value) {
					block->inputs[i++] = v.toLatin1();
				}
			}
		}
	}
	blocks.append(block);
}

void ReaderXML::parseGainBlock() {
	GainBlock* block = new GainBlock();
	block->type = Type::Gain;
	block->name = reader.attributes().value("Name").toString().replace(' ', '_');
	block->SID = reader.attributes().value("SID").toString().toInt();

	while (!(reader.isEndElement() && reader.name() == "Block")) {
		reader.readNext();
		if (reader.isStartElement() && reader.name() == "P") {
			auto attr = reader.attributes();
			QString name = attr.value("Name").toString();
			QString value = reader.readElementText();
			if (name == "Gain") {
				if (value.contains('.')) {
					block->gain.d = value.toDouble();
				}
				else {
					block->gain.i = value.toInt();
				}
			}
		}
	}
	blocks.append(block);
}

void ReaderXML::parseDelayBlock() {
	DelayBlock* block = new DelayBlock();
	block->type = Type::Delay;
	block->name = reader.attributes().value("Name").toString().replace(' ', '_');
	block->SID = reader.attributes().value("SID").toString().toInt();

	while (!(reader.isEndElement() && reader.name() == "Block")) {
		reader.readNext();
		if (reader.isStartElement() && reader.name() == "P") {
			auto attr = reader.attributes();
			QString name = attr.value("Name").toString().replace(' ','_');
			QString value = reader.readElementText();

			if (name == "SampleTime") {
				block->delay = value.toDouble();
			}
		}
	}
	blocks.append(block);
}

Block* ReaderXML::findBlock(int SID) const {
	for (const auto& b : blocks) {
		if (b->SID == SID) return b;
	}
}

const QList<QPair<int, QList<QPair<int, int>>>> ReaderXML::getIO_SID() const{
	QList<QPair<int, QList<QPair<int, int>>>> res;
	for (const auto& l : lines) {
		res.append({l.outSID, l.inSIDs});
	}
	return res;
}