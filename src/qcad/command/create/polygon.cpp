#include "command/create/polygon.h"

#include <QGraphicsLineItem>
#include <QGraphicsPolygonItem>
#include <QGraphicsSceneMouseEvent>
#include <QLineF>
#include <QPointF>
#include <QPolygonF>
#include <QVector>

#include "diagram/scene.h"

CCreatePolygon::CCreatePolygon (DiagramScene *pDiagramScene)
    : m_begin (0, 0), m_end (0, 0), m_pPolygon (nullptr), m_pTempLine (nullptr)
{
    m_nStep = 0;
    m_pDiagramScene = pDiagramScene;
}

CCreatePolygon::~CCreatePolygon () { m_pPositions.clear (); }

int
CCreatePolygon::getType ()
{
    return ECommandType::ctCreatePolygon;
}

int
CCreatePolygon::onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
{
    m_nStep++;

    switch (m_nStep)
        {
        case 1:
            {
                m_begin = m_end = mouseEvent->scenePos ();

                QVector<QPointF> vPoints;
                vPoints.push_back (m_begin);
                QPolygonF polygon (vPoints);
                m_pPolygon = new QGraphicsPolygonItem ();
                m_pPolygon->setPolygon (polygon);
                m_pDiagramScene->addItem (m_pPolygon);

                QLineF line (m_begin, m_end);
                m_pTempLine = new QGraphicsLineItem ();
                m_pTempLine->setLine (line);
                m_pDiagramScene->addItem (m_pTempLine);
                break;
            }
        default:
            {
                m_end = mouseEvent->scenePos ();
                QLineF line (m_begin, m_end);
                m_pTempLine->setLine (line);
                m_pTempLines.push_back (m_pTempLine);
                m_pDiagramScene->addItem (m_pTempLine);

                m_begin = m_end;
                QLineF line2 (m_begin, m_end);
                m_pTempLine = new QGraphicsLineItem ();
                m_pTempLine->setLine (line2);
                m_pDiagramScene->addItem (m_pTempLine);
            }
        }

    return 0;
}

int
CCreatePolygon::onLButtonDblClk (QGraphicsSceneMouseEvent *mouseEvent)
{
    m_pDiagramScene->removeItem (m_pTempLine);
    delete m_pTempLine;
    QPolygonF polygon;
    QPointF lastPoint;
    foreach (QGraphicsLineItem *pItem, m_pTempLines)
        {
            polygon.append (pItem->line ().p1 ());
            lastPoint = pItem->line ().p2 ();
            m_pDiagramScene->removeItem (pItem);
            delete pItem;
        }
    m_pTempLines.clear ();
    polygon.append (lastPoint);

    m_pPolygon->setPolygon (polygon);
    m_nStep = 0;
    return 0;
}

int
CCreatePolygon::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
{
    switch (m_nStep)
        {
        case 0:
            break;
        default:
            {
                m_end = mouseEvent->scenePos ();
                QLineF line (m_begin, m_end);
                m_pTempLine->setLine (line);
            }
        }
    return 0;
}
