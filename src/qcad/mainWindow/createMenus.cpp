#include "mainWindow.h"

#include <QMenuBar>

void
MainWindow::createMenus ()
{
    fileMenu = menuBar ()->addMenu (tr ("&File"));
    fileMenu->addAction (newFileAction);
    fileMenu->addAction (openFileAction);
    fileMenu->addAction (saveFileAction);
    fileMenu->addAction (saveAsFileAction);
    fileMenu->addSeparator ();
    fileMenu->addAction (quitProgramAction);

    helpMenu = menuBar ()->addMenu (tr ("&Help"));
    helpMenu->addAction (aboutProgramAction);
    helpMenu->addSeparator ();
    helpMenu->addAction (whatsnewProgramAction);
}
