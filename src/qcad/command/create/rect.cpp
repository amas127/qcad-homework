#include "command/create/rect.h"

#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QRectF>

#include "diagram/scene.h"

CCreateRect::CCreateRect (DiagramScene *pDiagramScene)
    : m_LeftTop (0, 0), m_RightBottom (0, 0), m_pRect (nullptr)
{
    m_nStep = 0;
    m_pDiagramScene = pDiagramScene;
}

CCreateRect::~CCreateRect () {}

int
CCreateRect::getType ()
{
    return ECommandType::ctCreateRectangle;
}

int
CCreateRect::onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
{
    m_nStep++;
    switch (m_nStep)
        {
        case 1:
            {
                m_LeftTop = m_RightBottom = mouseEvent->scenePos ();

                m_pRect = new QGraphicsRectItem ();
                QRectF rect;
                rect.setTopLeft (m_LeftTop);
                rect.setBottomRight (m_RightBottom);
                m_pRect->setRect (rect);
                m_pDiagramScene->addItem (m_pRect);
                break;
            }
        case 2:
            {
                m_RightBottom = mouseEvent->scenePos ();
                QRectF rect;
                rect.setTopLeft (m_LeftTop);
                rect.setBottomRight (m_RightBottom);
                m_pRect->setRect (rect);
                m_nStep = 0;
                break;
            }
        }
    return 0;
}

int
CCreateRect::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
{
    switch (m_nStep)
        {
        case 0:
            break;
        case 1:
            {
                m_RightBottom = mouseEvent->scenePos ();
                QRectF rect;
                rect.setTopLeft (m_LeftTop);
                rect.setBottomRight (m_RightBottom);
                m_pRect->setRect (rect);
                break;
            }
        }
    return 0;
}
