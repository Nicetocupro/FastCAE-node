#include "view/widget/mainwindow.h"
#include <QtWidgets/QApplication>

#include <qmutex.h>
#include <qdatetime.h>
#include <qfile.h>
#include <qtextstream.h>

#include "view/widget/canvasmodel.h"

void msgOutput(QtMsgType type, const QMessageLogContext& context, const QString& msg)
{
	// 锁
	static QMutex mutex;
	mutex.lock();

	QByteArray localMsg = msg.toLocal8Bit();

	QString msgType("");
	switch (type)
	{
	case QtDebugMsg:
		msgType = QString("Debug:");
		break;
	case QtWarningMsg:
		msgType = QString("Warning:");
		break;
	case QtCriticalMsg:
		msgType = QString("Critical:");
		break;
	case QtFatalMsg:
		msgType = QString("Fatal:");
		break;
	default:
		msgType = QString("Info");
		break;
	}

	// 设置输出格式
	QString strDateTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss ddd");
	QString strMessage = QString("Type:%1  Content:%2  File:%3  Line:%4  Function:%5  DateTime:%6")
		.arg(msgType).arg(localMsg.constData()).arg(context.file).arg(context.line).arg(context.function).arg(strDateTime);

	// 保存输出信息
	QFile file("log.txt");
	file.open(QIODevice::ReadWrite | QIODevice::Append);
	QTextStream stream(&file);
	stream << strMessage << "\r\n";
	file.flush();
	file.close();
}

int main(int argc, char* argv[])
{
	// qInstallMessageHandler(msgOutput);

	QApplication a(argc, argv);


	CanvasModel* model = new CanvasModel;
	MainWindow* w = new MainWindow(model);
	w->setWindowTitle(QStringLiteral("节点"));
	w->showMaximized();
	return a.exec();
}
