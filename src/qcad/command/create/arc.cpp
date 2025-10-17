#include "command/create/arc.h"

#include <cmath>

#include <QGraphicsLineItem>
#include <QGraphicsPathItem>
#include <QGraphicsSceneMouseEvent>
#include <QLineF>
#include <QPainterPath>
#include <QPointF>
#include <QRectF>
#include <QtGlobal>

#include "diagram/scene.h"

CCreateArc::CCreateArc (DiagramScene *pDiagramScene)
    : m_center (0, 0), m_begin (0, 0), m_end (0, 0), m_pArc (nullptr),
      m_pLineItem (nullptr)
{
    m_nStep = 0;
    m_pDiagramScene = pDiagramScene;
}

CCreateArc::~CCreateArc () {}

int
CCreateArc::getType ()
{
    return ECommandType::ctCreateArc;
}

int
CCreateArc::onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
{
    m_nStep++;
    QPainterPath path;
    switch (m_nStep)
        {
        case 1:
            {
                m_center = mouseEvent->scenePos ();
                r = 0;
                path.arcMoveTo (m_center.x (), m_center.y (), r, r, 0);
                path.arcTo (m_center.x (), m_center.y (), r, r, 0, 0);
                m_pArc = new QGraphicsPathItem;
                m_pArc->setPath (path);
                m_pDiagramScene->addItem (m_pArc);
                QLineF line (m_center, m_center);
                m_pLineItem = new QGraphicsLineItem ();
                m_pLineItem->setLine (line);
                m_pDiagramScene->addItem (m_pLineItem);
                break;
            }
        case 2:
            {
                m_begin = mouseEvent->scenePos ();
                break;
            }
        case 3:
            {
                m_end = mouseEvent->scenePos ();
                m_pDiagramScene->removeItem (m_pLineItem);
                delete m_pLineItem;
                m_nStep = 0;
                break;
            }
        }
    return 0;
}

int
CCreateArc::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
{
    //::SetCursor(AfxGetApp()->LoadCursor(IDC_DRAW_ARC));

    switch (m_nStep)
        {
        case 0:
            break;
        case 1:
            {
                QLineF line (m_center, mouseEvent->scenePos ());
                m_pLineItem->setLine (line);
                break;
            }
        case 2:
            {
                m_end = mouseEvent->scenePos ();
                qreal dx1 = m_begin.x () - m_center.x ();
                qreal dy1 = m_begin.y () - m_center.y ();
                r = std::hypot (dx1, dy1);
                QPointF topLeft (m_center.x () - r, m_center.y () - r);
                QPointF bottomRight (m_center.x () + r, m_center.y () + r);
                QRectF rect (topLeft, bottomRight);

                qreal startAng = std::acos (dx1 / r);
                qreal dx2 = m_end.x () - m_center.x ();
                qreal dy2 = m_end.y () - m_center.y ();
                r = std::hypot (dx2, dy2);
                qreal endAng = std::acos (dx2 / r);

                QPainterPath path;
                path.arcMoveTo (rect, startAng * 180 / 3.14);
                path.arcTo (rect, startAng * 180 / 3.14,
                            (endAng - startAng) * 180 / 3.14);
                m_pArc->setPath (path);
                break;
            }
        }
    return 0;
}
