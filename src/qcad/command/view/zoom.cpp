#include "command/view/zoom.h"

#include <cmath>

#include <QGraphicsSceneMouseEvent>
#include <QGraphicsView>
#include <QtGlobal>

#include "diagram/scene.h"

CViewZoom::CViewZoom (DiagramScene *pScene) : m_pView (nullptr)
{
    m_nStep = 0;
    m_pDiagramScene = pScene;
    if (m_pDiagramScene->views ().count () > 0)
        {
            m_pView = m_pDiagramScene->views ().first ();
        }
    // QList<QGraphicsView*> lstViews = m_pDiagramScene->views();
    // m_pView = *lstViews.begin();
}

CViewZoom::~CViewZoom () {}

int
CViewZoom::getType ()
{
    return ECommandType::ctViewZoom;
}

int
CViewZoom::onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
{
    m_nStep++;
    switch (m_nStep)
        {
        case 1:
            {
                m_basePos = m_desPos = mouseEvent->scenePos ();
                break;
            }
        case 2:
            {
                m_nStep = 0;
                break;
            }
        }
    return 0;
}

int
CViewZoom::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
{
    switch (m_nStep)
        {
        case 0:
            {
                break;
            }
        case 1:
            {
                m_desPos = mouseEvent->scenePos ();
                qreal scale
                    = 2.0 / (std::exp (m_desPos.x () - m_basePos.x ()) + 1);
                m_pView->scale (scale, scale);
                break;
            }
        }
    return 0;
}
