#include "generator.h"
Generator::Generator(ReaderXML* reader) : reader(reader) {
	
}

Generator::~Generator() {
	file->close();
	file->deleteLater();
}

bool Generator::generateCode() {
	file = new QFile("code_generated.c");
	if (!file->isOpen()) {
		if (!file->open(QIODevice::WriteOnly)) {
			qDebug() << "Failed open file";
			return false;
		}
	}
	if (!writeHeader()) {
		qDebug()<< "Failed write header";
		return -1;
	}
	ioSID = reader->getIO_SID();
	if (!writeStruct()) {
		qDebug() << "Failed write struct";
		return -1;
	}
	file->close();
	return true;
}

bool Generator::writeHeader() {
	QString text = R"()";
	return file->write(text.toUtf8()) == text.size();
}

bool Generator::writeStruct() {
	file->write("struct{\n");
	for (const auto& n : reader->getInBlocks())
	{
		QString text = QString("\t%1 %2;\n").arg("InportBlock").arg(n.name);
		file->write(text.toUtf8());
	}

	for (const auto& n : reader->getSumBlocks())
	{
		QString text = QString("\t%1 %2;\n").arg("SumBlock").arg(n.name);
		file->write(text.toUtf8());
	}

	for (const auto& n : reader->getGainBlocks())
	{
		QString text = QString("\t%1 %2;\n").arg("GainBlock").arg(n.name);
		file->write(text.toUtf8());
	}

	for (const auto& n : reader->getDelayBlocks())
	{
		QString text = QString("\t%1 %2;\n").arg("DelayBlock").arg(n.name);
		file->write(text.toUtf8());
	}

	for (const auto& n : reader->getOutputBlocks())
	{
		QString text = QString("\t%1 %2;\n").arg("OutputBlock").arg(n.name);
		file->write(text.toUtf8());
	}
	file->write("}model;");
	return true;
}

bool Generator::writeStep() {

	return true;
}



