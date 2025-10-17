#include "command/modify/rotate.h"

#include <cmath>

#include <QGraphicsLineItem>
#include <QGraphicsSceneMouseEvent>
#include <QLineF>
#include <QTransform>
#include <QtGlobal>

#include "diagram/scene.h"

CModifyRotate::CModifyRotate (DiagramScene *pScene)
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

CModifyRotate::~CModifyRotate () {}

int
CModifyRotate::getType ()
{
    return ECommandType::ctModifyRotate;
}

int
CModifyRotate::onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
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
CModifyRotate::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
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

                QTransform trans1, trans2, trans3;
                qreal r = std::hypot (delta.x (), delta.y ());
                qreal endAngle = std::acos (delta.x () / r);
                trans1.translate (-m_basePos.x (), -m_basePos.y ());
                trans2.rotate (endAngle * 57);
                trans3.translate (m_basePos.x (), m_basePos.y ());
                m_pSelectItem->setTransform (m_pSelectItem->transform ()
                                             * trans1 * trans2 * trans3);
                break;
            }
        }
    return 0;
}

int
CModifyRotate::cancel ()
{
    m_nStep = 0;
    m_pDiagramScene->ResetSelectStatus ();
    return 0;
}
