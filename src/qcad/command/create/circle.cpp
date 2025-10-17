#include "command/create/circle.h"

#include <cmath>

#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsSceneMouseEvent>
#include <QLineF>
#include <QPointF>
#include <QRectF>

#include "diagram/scene.h"

CCreateCircle::CCreateCircle (DiagramScene *pDiagramScene)
    : m_center (0, 0), m_pos (0, 0), m_pCircle (nullptr), m_pTempLine (nullptr)
{
    m_nStep = 0;
    m_pDiagramScene = pDiagramScene;
}

CCreateCircle::~CCreateCircle () {}

int
CCreateCircle::getType ()
{
    return ECommandType::ctCreateCircle;
}

int
CCreateCircle::onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
{
    m_nStep++;
    switch (m_nStep)
        {
        case 1:
            {
                m_center = m_pos = mouseEvent->scenePos ();
                r = 0;
                QRectF rect (m_center.x (), m_center.y (), r, r);
                m_pCircle = new QGraphicsEllipseItem (rect);
                m_pDiagramScene->addItem (m_pCircle);
                m_pTempLine = new QGraphicsLineItem ();
                QLineF line (m_center, m_pos);
                m_pTempLine->setLine (line);
                m_pDiagramScene->addItem (m_pTempLine);
                break;
            }
        case 2:
            {
                m_pos = mouseEvent->scenePos ();
                r = std::hypot ((m_center.x () - m_pos.x ()),
                                (m_center.y () - m_pos.y ()));
                QPointF leftTop (m_center.x () - r, m_center.y () - r);
                QPointF rightBottom (m_center.x () + r, m_center.y () + r);
                QRectF rect (leftTop, rightBottom);
                m_pCircle->setRect (rect);
                m_pDiagramScene->removeItem (m_pTempLine);
                delete m_pTempLine;
                m_nStep = 0;
                break;
            }
        }
    return 0;
}

int
CCreateCircle::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
{
    switch (m_nStep)
        {
        case 0:
            break;
        case 1:
            {
                m_pos = mouseEvent->scenePos ();
                r = std::hypot ((m_center.x () - m_pos.x ()),
                                (m_center.y () - m_pos.y ()));
                QPointF leftTop (m_center.x () - r, m_center.y () - r);
                QPointF rightBottom (m_center.x () + r, m_center.y () + r);
                QRectF rect (leftTop, rightBottom);
                m_pCircle->setRect (rect);
                QLineF line (m_center, m_pos);
                m_pTempLine->setLine (line);
                break;
            }
        }
    return 0;
}
