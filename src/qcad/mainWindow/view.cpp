#include "mainWindow.h"

#include <QDebug>
#include <QGraphicsScene>
#include <QGraphicsView>

void
MainWindow::panDynamic ()
{
    qDebug () << "Pan Dynamic command triggered";
    // TODO: Implement dynamic pan command
}

void
MainWindow::zoomDynamic ()
{
    qDebug () << "Zoom Dynamic command triggered";
    // TODO: Implement dynamic zoom command
}

void
MainWindow::zoomIn ()
{
    qDebug () << "Zoom In command triggered";
    if (view)
        {
            view->scale (1.2, 1.2);
        }
}

void
MainWindow::zoomOut ()
{
    qDebug () << "Zoom Out command triggered";
    if (view)
        {
            view->scale (1.0 / 1.2, 1.0 / 1.2);
        }
}

void
MainWindow::zoomAll ()
{
    qDebug () << "Zoom All command triggered";
    if (view && scene)
        {
            view->fitInView (scene->itemsBoundingRect (), Qt::KeepAspectRatio);
        }
}