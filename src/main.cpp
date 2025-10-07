#include "gamewindow.h"

#include <QApplication>
#include <QIcon>

int main(int argc, char *argv[])
{
	QApplication app(argc, argv);
	app.setWindowIcon(QIcon(":/appicon.ico"));
	GameWindow window;
	window.setWindowTitle("Minesweeper");
	window.show();
	return app.exec();
}
