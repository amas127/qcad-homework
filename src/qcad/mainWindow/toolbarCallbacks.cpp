#include "mainWindow.h"

#include <QDebug>
#include <QToolButton>

void
MainWindow::lineTypeChanged (const QString &sType)
{
    qDebug () << "Line Type changed to:" << sType;
    // TODO: Implement line type change (solid, dashed, dotted, etc.)
    // This should update the pen style for newly created items
    // and potentially update selected items
}

void
MainWindow::lineWidthChanged (const QString &sWidth)
{
    qDebug () << "Line Width changed to:" << sWidth;
    // TODO: Implement line width change
    // Convert string to qreal and update pen width for new items
    // Example: bool ok; qreal width = sWidth.toDouble(&ok);
}

void
MainWindow::lineColorChanged ()
{
    qDebug () << "Line Color changed";
    // TODO: Implement line color change
    // This is typically connected to a color picker button
    // The new color should be retrieved from the sender widget
    // and stored in defaultLineColor
    
    QToolButton *button = qobject_cast<QToolButton *> (sender ());
    if (button)
        {
            // Get color from button's action or property
            // defaultLineColor = ...;
        }
}

void
MainWindow::floodColorChanged ()
{
    qDebug () << "Flood Color changed";
    // TODO: Implement flood/fill color change
    // This controls the brush color for filled shapes
    // Similar to lineColorChanged, retrieve color from sender
    
    QToolButton *button = qobject_cast<QToolButton *> (sender ());
    if (button)
        {
            // Get color from button's action or property
            // defaultFloodColor = ...;
        }
}

void
MainWindow::textFontChanged (const QFont &font)
{
    qDebug () << "Text Font changed to:" << font.family ();
    // TODO: Implement text font change
    // Update the default font for new text items
    // and potentially update selected text items in the scene
}

void
MainWindow::textSizeChanged (const QString &size)
{
    qDebug () << "Text Size changed to:" << size;
    // TODO: Implement text size change
    // Convert string to int and update font size
    // Example: bool ok; int pointSize = size.toInt(&ok);
}

void
MainWindow::textColorChanged ()
{
    qDebug () << "Text Color changed";
    // TODO: Implement text color change
    // This controls the color of text items
    // Retrieve color from the sender widget
    
    QToolButton *button = qobject_cast<QToolButton *> (sender ());
    if (button)
        {
            // Get color from button's action or property
            // and apply to selected text items or set as default
        }
}