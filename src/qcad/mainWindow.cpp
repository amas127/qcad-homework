#include "mainWindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QDebug>

MainWindow::MainWindow ()
{
    createActions ();
    createMenus ();
    createToolBars ();
    newFile ();
}

int
main (int argc, char **argv)
{
    QApplication app (argc, argv);

    // Load translations
    QTranslator translator;
    const QStringList uiLanguages = QLocale::system ().uiLanguages ();
    for (const QString &locale : uiLanguages)
        {
            const QString baseName = "qcad_" + QLocale (locale).name ();
            if (translator.load (":/translations/" + baseName))
                {
                    app.installTranslator (&translator);
                    qDebug () << "Loaded translation:" << baseName;
                    break;
                }
        }

    MainWindow mainWindow;
    mainWindow.resize (InitConfig::mainWindowWidth,
                       InitConfig::mainWindowHeight);
    mainWindow.setUnifiedTitleAndToolBarOnMac (InitConfig::unifiedStyleOnMac);
    mainWindow.show ();
    return app.exec ();
}
