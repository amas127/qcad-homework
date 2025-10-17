#include "command/view/pan.h"

#include <QGraphicsSceneMouseEvent>
#include <QGraphicsView>
#include <QPointF>
#include <QRectF>

#include "diagram/scene.h"

CViewPan::CViewPan (DiagramScene *pScene) : m_pView (nullptr)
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

CViewPan::~CViewPan () {}

int
CViewPan::getType ()
{
    return ECommandType::ctViewPan;
}

int
CViewPan::onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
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
CViewPan::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
{
    switch (m_nStep)
        {
        case 0:
            {
                break;
            }
        case 1:
            {
                QPointF delta = mouseEvent->scenePos () - m_basePos;
                QRectF rect (m_pView->sceneRect ().topLeft () - delta,
                             m_pView->sceneRect ().bottomRight () - delta);
                m_pView->setSceneRect (rect);
                break;
            }
        }
    return 0;
}
