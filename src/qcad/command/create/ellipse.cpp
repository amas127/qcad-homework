#include "command/create/ellipse.h"

#include <QGraphicsEllipseItem>
#include <QGraphicsSceneMouseEvent>
#include <QRectF>

#include "diagram/scene.h"

CCreateEllipse::CCreateEllipse (DiagramScene *pDiagramScene)
    : m_topLeft (0, 0), m_bottomRight (0, 0), m_pEllipse (nullptr)
{
    m_nStep = 0;
    m_pDiagramScene = pDiagramScene;
}

CCreateEllipse::~CCreateEllipse () {}

int
CCreateEllipse::getType ()
{
    return ECommandType::ctCreateEllipse;
}

int
CCreateEllipse::onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
{
    m_nStep++;
    switch (m_nStep)
        {
        case 1:
            {
                m_topLeft = m_bottomRight = mouseEvent->scenePos ();
                m_pEllipse = new QGraphicsEllipseItem ();
                QRectF rect;
                rect.setTopLeft (m_topLeft);
                rect.setBottomRight (m_bottomRight);
                m_pEllipse->setRect (rect);
                m_pDiagramScene->addItem (m_pEllipse);
                break;
            }
        case 2:
            {
                m_bottomRight = mouseEvent->scenePos ();
                QRectF rect;
                rect.setTopLeft (m_topLeft);
                rect.setBottomRight (m_bottomRight);
                m_pEllipse->setRect (rect);
                m_nStep = 0;
                break;
            }
        }
    return 0;
}

int
CCreateEllipse::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
{
    switch (m_nStep)
        {
        case 0:
            break;
        case 1:
            {
                m_bottomRight = mouseEvent->scenePos ();
                QRectF rect;
                rect.setBottomLeft (m_topLeft);
                rect.setTopRight (m_bottomRight);
                m_pEllipse->setRect (rect);
                break;
            }
        }
    return 0;
}
