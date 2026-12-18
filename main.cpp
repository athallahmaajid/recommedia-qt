#include "mainwindow.h"

#include <QApplication>

int main(int argc, char* argv[])
{
	QApplication app(argc, argv);
	app.setApplicationName("recommedia");
	app.setApplicationDisplayName("recommedia");
	app.setOrganizationName("recommedia");

	MainWindow window;
	window.show();

	return app.exec();
}
