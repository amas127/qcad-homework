#include "command/modify/move.h"

#include <QGraphicsItem>
#include <QGraphicsLineItem>
#include <QGraphicsSceneMouseEvent>
#include <QLineF>
#include <QTransform>
#include <QtGlobal>

#include "diagram/scene.h"

CModifyMove::CModifyMove (DiagramScene *pScene)
    : m_basePos (0, 0), m_desPos (0, 0), m_pTempLine (nullptr),
      m_pSelectItem (nullptr)
{
    m_nStep = 0;
    m_pDiagramScene = pScene;
    if (m_pDiagramScene->selectedItems ().count () > 0)
        {
            m_pSelectItem = m_pDiagramScene->selectedItems ().first ();
        }
}

CModifyMove::~CModifyMove () {}

int
CModifyMove::getType ()
{
    return ECommandType::ctModifyMove;
}

int
CModifyMove::onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
{
    m_nStep++;
    switch (m_nStep)
        {
        case 1:
            {
                m_basePos = m_desPos = mouseEvent->scenePos ();
                QLineF line (m_basePos, m_desPos);
                m_pTempLine = new QGraphicsLineItem;
                m_pTempLine->setLine (line);
                m_pDiagramScene->addItem (m_pTempLine);
                break;
            }
        case 2:
            {
                m_pDiagramScene->removeItem (m_pTempLine);
                delete m_pTempLine;
                if (m_pSelectItem)
                    {
                        m_pSelectItem->setSelected (true);
                        m_pSelectItem->setFocus ();
                    }
                m_nStep = 0;
                break;
            }
        }

    return 0;
}

int
CModifyMove::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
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
                QLineF line (m_basePos, m_desPos);
                m_pTempLine->setLine (line);
                QPointF delta = m_desPos - m_basePos;

                QTransform trans1;
                trans1.translate (delta.x (), delta.y ());
                m_pSelectItem->setTransform (m_pSelectItem->transform ()
                                             * trans1);
                break;
            }
        }
    return 0;
}

int
CModifyMove::cancel ()
{
    m_nStep = 0;
    m_pDiagramScene->ResetSelectStatus ();
    return 0;
}
