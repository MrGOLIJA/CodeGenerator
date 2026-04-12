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
	if (!writeStruct()) {
		qDebug() << "Failed write struct";
		return -1;
	}
	if (!writeStep()) {
		qDebug() << "Failed write step";
		return -1;
	}
	if (!writeExitPorts()) {
		qDebug() << "Failed write exit ports";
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
	file->write("\nstruct{\n");
	for (const auto& block : reader->getBlocks()) {
		if (InportBlock* b = dynamic_cast<InportBlock*>(block)) {
			file->write(QString("\t%1 %2;\n").arg("InportBlock").arg(b->name).toUtf8());
		}
		else if (SumBlock* b = dynamic_cast<SumBlock*>(block)) {
			file->write(QString("\t%1 %2;\n").arg("SumBlock").arg(b->name).toUtf8());
		}
		else if (GainBlock* b = dynamic_cast<GainBlock*>(block)) {
			file->write(QString("\t%1 %2;\n").arg("GainBlock").arg(b->name).toUtf8());
		}
		else if (DelayBlock* b = dynamic_cast<DelayBlock*>(block)) {
			file->write(QString("\t%1 %2;\n").arg("DelayBlock").arg(b->name).toUtf8());
		}
	}
	file->write(QString("}%1;\n").arg(nameStruct).toUtf8());
	return true;
}

bool Generator::writeStep() {
	QHash<int, QString> memstr;
	QList<QPair<int, QList<QPair<int, int>>>> ioSID = reader->getIO_SID();

	file->write("\nvoid generated_step(){\n");

	for (auto it = ioSID.cbegin(); it != ioSID.cend(); it++) {
		auto outSID = it->first;
		const auto inSIDs = it->second;
		for (const auto& inSID : inSIDs) {
			Block* block = reader->findBlock(inSID.first);
			if (InportBlock* b = dynamic_cast<InportBlock*>(block)) {
				continue;
			}
			else if (SumBlock* b = dynamic_cast<SumBlock*>(block)) {
				if (memstr[inSID.first] == "") {
					if (b->inputs[inSID.second] == '+') {
						memstr[inSID.first] = QString("\t%1.%2 = %1.%3")
							.arg(nameStruct)
							.arg(b->name)
							.arg(reader->findBlock(outSID)->name);
					}
					else {
						memstr[inSID.first] = QString("\t%1.%2 = -%1.%3")
							.arg(nameStruct)
							.arg(b->name)
							.arg(reader->findBlock(outSID)->name);
					}
				}
				else {
					if (b->inputs[inSID.second] = '+') {
						memstr[inSID.first] += QString(" + %1.%2;\n")
							.arg(nameStruct)
							.arg(reader->findBlock(outSID)->name);
					}
					else {
						memstr[inSID.first] += QString(" - %1.%2;\n")
							.arg(nameStruct)
							.arg(reader->findBlock(outSID)->name);
					}
					file->write(memstr[inSID.first].toUtf8());
				}
			}
			else if (GainBlock* b = dynamic_cast<GainBlock*>(block)) {
					file->write(QString("\t%1.%2 = %1.%3 * %4;\n")
						.arg(nameStruct).arg(b->name)
						.arg(reader->findBlock(outSID)->name)
						.arg(QString::number(b->gain.d < 1e-200 ? b->gain.i : b->gain.d)).toUtf8());
			}
			else if (DelayBlock* b = dynamic_cast<DelayBlock*>(block)) {
				file->write(QString("\t%1.%2 = %1.%3;\n")
					.arg(nameStruct)
					.arg(b->name)
					.arg(reader->findBlock(outSID)->name).toUtf8());
			}

		}
	}

	file->write("}\n");
	return true;
}

bool Generator::writeExitPorts() {
	file->write(QString("\nstatic const %1 %2[] = \n{\n")
		.arg(nameExitStruct)
		.arg(exit_ports).toUtf8());

	for (const auto& block : reader->getBlocks()) {
		if (InportBlock* b = dynamic_cast<InportBlock*>(block)) {
			file->write(QString("\t{ \"%1\", &%2.%3, %4 },\n")
				.arg(b->port.portName)
				.arg(nameStruct)
				.arg(b->name)
				.arg(b->port.portNumber).toUtf8());
		}
		if (SumBlock* b = dynamic_cast<SumBlock*>(block)) {
			if (b->port.portName == "") continue;
			file->write(QString("\t{ \"%1\", &%2.%3, %4 },\n")
				.arg(b->port.portName)
				.arg(nameStruct)
				.arg(b->name)
				.arg(b->port.portNumber).toUtf8());
		}
	}
	file->write("};\n");
	file->write(QString("\nconst size_t %1_size = sizeof(%1);\n").arg(exit_ports).toUtf8());
	return true;
}
