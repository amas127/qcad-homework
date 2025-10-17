#include "mainWindow.h"

// #include <QDebug>
// #include <QGraphicsItem>
// #include <QGraphicsLineItem>
// #include <QGraphicsScene>
#include <QGraphicsView>
#include <QFileDialog>

void
MainWindow::newFile ()
{
    delete view;
    delete scene;
    scene = new QGraphicsScene (this);
    view = new QGraphicsView (scene);
    setCentralWidget (view);
    view->setMouseTracking (true);
    view->fitInView (InitConfig::mainWindowView);
    currentFileName = defaultNewFileName;
    setWindowTitle (QStringLiteral ("QCAD - ") + currentFileName);
}

void
MainWindow::openFile ()
{
    QString openFileName = QFileDialog::getOpenFileName (
        nullptr, tr ("Open File"), defaultNewFileDir, defaultNewFileFilter);
    if (openFileName.isEmpty ())
        {
            return;
        }
    currentFileName = openFileName;

    QFile file (currentFileName);
    if (!file.open (QIODevice::ReadOnly))
        {
            qWarning () << tr ("Failed to open file for reading:")
                        << file.errorString ();
            return;
        }

    QDataStream istream (&file);
    istream.setVersion (defaultIOVersion);
    deserializeScene (istream, scene);
    file.close ();
    setWindowTitle (QStringLiteral ("QCAD - ") + currentFileName);
}

void
MainWindow::saveFile ()
{
    if (currentFileName == defaultNewFileName)
        {
            QString newFileName = QFileDialog::getSaveFileName (
                nullptr, tr ("Save File"),
                defaultNewFileDir + defaultNewFileName + defaultNewFileSuffix,
                defaultNewFileFilter);
            if (newFileName.isEmpty ())
                {
                    return;
                }
            currentFileName = newFileName;
        }

    QFile file (currentFileName);
    if (!file.open (QIODevice::WriteOnly))
        {
            qWarning () << tr ("Failed to open file for writing:")
                        << file.errorString ();
            return;
        }

    QDataStream ostream (&file);
    ostream.setVersion (defaultIOVersion);
    serializeScene (ostream, scene);
    file.close ();
    setWindowTitle (QStringLiteral ("QCAD - ") + currentFileName);
}

void
MainWindow::saveAsFile ()
{
    QString newFileName = QFileDialog::getSaveFileName (
        nullptr, tr ("Save File As"),
        defaultNewFileDir + currentFileName + defaultNewFileSuffix,
        defaultNewFileFilter);
    if (newFileName.isEmpty ())
        {
            return;
        }
    currentFileName = newFileName;

    QFile file (currentFileName);
    if (!file.open (QIODevice::WriteOnly))
        {
            qWarning () << tr ("Failed to open file for writing:")
                        << file.errorString ();
            return;
        }

    QDataStream ostream (&file);
    ostream.setVersion (defaultIOVersion);
    serializeScene (ostream, scene);
    file.close ();
    setWindowTitle (QStringLiteral ("QCAD - ") + currentFileName);
}

void
MainWindow::serializeScene (QDataStream &ostream, QGraphicsScene *scene)
{
    ostream << static_cast<quint32> (scene->items ().count ());
    for (QGraphicsItem *item : scene->items ())
        {
            serializeCommonItemProperties (ostream, item);

            switch (item->type ())
                {
                case QGraphicsLineItem::Type:
                    {
                        serializeLineItem (
                            ostream,
                            qgraphicsitem_cast<QGraphicsLineItem *> (item));
                        break;
                    }
                case QGraphicsRectItem::Type:
                    {
                        serializeRectItem (
                            ostream,
                            qgraphicsitem_cast<QGraphicsRectItem *> (item));
                        break;
                    }
                case QGraphicsEllipseItem::Type:
                    {
                        serializeEllipseItem (
                            ostream,
                            qgraphicsitem_cast<QGraphicsEllipseItem *> (item));
                        break;
                    }
                case QGraphicsPolygonItem::Type:
                    {
                        serializePolygonItem (
                            ostream,
                            qgraphicsitem_cast<QGraphicsPolygonItem *> (item));
                        break;
                    }
                case QGraphicsTextItem::Type:
                    {
                        serializeTextItem (
                            ostream,
                            qgraphicsitem_cast<QGraphicsTextItem *> (item));
                        break;
                    }
                case QGraphicsPathItem::Type:
                    {
                        serializePathItem (
                            ostream,
                            qgraphicsitem_cast<QGraphicsPathItem *> (item));
                        break;
                    }
                default:
                    {
                        qWarning ()
                            << tr ("Failure took place during serialization!");
                    }
                }
        }
}

void
MainWindow::deserializeScene (QDataStream &istream, QGraphicsScene *scene)
{
    scene->clear ();
    quint32 itemCount;
    istream >> itemCount;

    while (itemCount--)
        {
            int itemType;
            istream >> itemType;

            QPointF pos;
            qreal rotation, scale, zValue;
            bool visible;
            istream >> pos >> rotation >> scale >> zValue >> visible;

            QGraphicsItem *item = nullptr;
            switch (itemType)
                {
                case QGraphicsLineItem::Type:
                    {
                        item = deserializeLineItem (istream);
                        break;
                    }
                case QGraphicsRectItem::Type:
                    {
                        item = deserializeRectItem (istream);
                        break;
                    }
                case QGraphicsEllipseItem::Type:
                    {
                        item = deserializeEllipseItem (istream);
                        break;
                    }
                case QGraphicsPolygonItem::Type:
                    {
                        item = deserializePolygonItem (istream);
                        break;
                    }
                case QGraphicsTextItem::Type:
                    {
                        item = deserializeTextItem (istream);
                        break;
                    }
                case QGraphicsPathItem::Type:
                    {
                        item = deserializePathItem (istream);
                        break;
                    }
                default:
                    {
                        qWarning () << tr (
                            "Failure took place during deserialization!");
                    }
                }

            if (item)
                {
                    item->setPos (pos);
                    item->setRotation (rotation);
                    item->setScale (scale);
                    item->setZValue (zValue);
                    item->setVisible (visible);

                    scene->addItem (item);
                }
        }
}

void
MainWindow::serializeCommonItemProperties (QDataStream &ostream,
                                           QGraphicsItem *item)
{
    ostream << item->type ();
    ostream << item->pos ();
    ostream << item->rotation ();
    ostream << item->scale ();
    ostream << item->zValue ();
    ostream << item->isVisible ();
}

void
MainWindow::serializeLineItem (QDataStream &ostream,
                               QGraphicsLineItem *lineItem)
{
    ostream << lineItem->line ();
    ostream << lineItem->pen ();
}

void
MainWindow::serializeRectItem (QDataStream &ostream,
                               QGraphicsRectItem *rectItem)
{
    ostream << rectItem->rect ();
    ostream << rectItem->pen ();
    ostream << rectItem->brush ();
}

void
MainWindow::serializeEllipseItem (QDataStream &ostream,
                                  QGraphicsEllipseItem *ellipseItem)
{
    ostream << ellipseItem->rect ();
    ostream << ellipseItem->pen ();
    ostream << ellipseItem->brush ();
}

void
MainWindow::serializePolygonItem (QDataStream &ostream,
                                  QGraphicsPolygonItem *polygonItem)
{
    ostream << polygonItem->polygon ();
    ostream << polygonItem->pen ();
    ostream << polygonItem->brush ();
}

void
MainWindow::serializeTextItem (QDataStream &ostream,
                               QGraphicsTextItem *textItem)
{
    ostream << textItem->toPlainText ();
    ostream << textItem->font ();
    ostream << textItem->defaultTextColor ();
}

void
MainWindow::serializePathItem (QDataStream &ostream,
                               QGraphicsPathItem *pathItem)
{
    ostream << pathItem->path ();
    ostream << pathItem->pen ();
    ostream << pathItem->brush ();
}

void
MainWindow::deserializeCommonItemProperties (QGraphicsItem *item, QPointF pos,
                                             qreal rotation, qreal scale,
                                             qreal zValue, bool visible)
{
    if (item)
        {
            item->setPos (pos);
            item->setRotation (rotation);
            item->setScale (scale);
            item->setZValue (zValue);
            item->setVisible (visible);
        }
}

QGraphicsLineItem *
MainWindow::deserializeLineItem (QDataStream &istream)
{
    QLineF line;
    QPen pen;
    istream >> line >> pen;

    QGraphicsLineItem *lineItem = new QGraphicsLineItem (line);
    lineItem->setPen (pen);
    return lineItem;
}

QGraphicsRectItem *
MainWindow::deserializeRectItem (QDataStream &istream)
{
    QRectF rect;
    QPen pen;
    QBrush brush;
    istream >> rect >> pen >> brush;

    QGraphicsRectItem *rectItem = new QGraphicsRectItem (rect);
    rectItem->setPen (pen);
    rectItem->setBrush (brush);
    return rectItem;
}

QGraphicsEllipseItem *
MainWindow::deserializeEllipseItem (QDataStream &istream)
{
    QRectF rect;
    QPen pen;
    QBrush brush;
    istream >> rect >> pen >> brush;

    QGraphicsEllipseItem *ellipseItem = new QGraphicsEllipseItem (rect);
    ellipseItem->setPen (pen);
    ellipseItem->setBrush (brush);
    return ellipseItem;
}

QGraphicsPolygonItem *
MainWindow::deserializePolygonItem (QDataStream &istream)
{
    QPolygonF polygon;
    QPen pen;
    QBrush brush;
    istream >> polygon >> pen >> brush;

    QGraphicsPolygonItem *polygonItem = new QGraphicsPolygonItem (polygon);
    polygonItem->setPen (pen);
    polygonItem->setBrush (brush);
    return polygonItem;
}

QGraphicsTextItem *
MainWindow::deserializeTextItem (QDataStream &istream)
{
    QString text;
    QFont font;
    QColor color;
    istream >> text >> font >> color;

    QGraphicsTextItem *textItem = new QGraphicsTextItem (text);
    textItem->setFont (font);
    textItem->setDefaultTextColor (color);
    return textItem;
}

QGraphicsPathItem *
MainWindow::deserializePathItem (QDataStream &istream)
{
    QPainterPath path;
    QPen pen;
    QBrush brush;
    istream >> path >> pen >> brush;

    QGraphicsPathItem *pathItem = new QGraphicsPathItem (path);
    pathItem->setPen (pen);
    pathItem->setBrush (brush);
    return pathItem;
}
