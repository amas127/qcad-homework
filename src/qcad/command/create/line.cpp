#include "command/create/line.h"

#include <QGraphicsLineItem>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>

#include "diagram/scene.h"

CCreateLine::CCreateLine (DiagramScene *pDiagramScene)
    : m_begin (0, 0), m_end (0, 0), m_pLine (nullptr)
{
    m_nStep = 0;
    m_pDiagramScene = pDiagramScene;
}

CCreateLine::~CCreateLine () { m_pPositions.clear (); }

int
CCreateLine::getType ()
{
    return ECommandType::ctCreateLine;
}

int
CCreateLine::onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
{
    if (mouseEvent->button () != Qt::MouseButton::LeftButton)
        return 0;

    QPen pen (m_pDiagramScene->penStyle ());
    pen.setColor (m_pDiagramScene->lineColor ());
    pen.setWidthF (m_pDiagramScene->penWidth ());

    m_nStep++;

    switch (m_nStep)
        {
        case 1:
            {
                m_begin = m_end = mouseEvent->scenePos ();
                m_pLine = new QGraphicsLineItem (QLineF (m_begin, m_end));
                m_pLine->setPen (pen);
                m_pDiagramScene->addItem (m_pLine);

                break;
            }
        case 2:
            {
                m_end = mouseEvent->scenePos ();
                QLineF newLine (m_pLine->line ().p1 (), m_end);
                m_pLine->setLine (newLine);
                m_nStep = 0;
                break;
            }
        }

    m_pPositions.push_back (m_end);
    return 0;
}

int
CCreateLine::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
{
    CCommand::onMouseMove (mouseEvent);
    switch (m_nStep)
        {
        case 0:
            break;
        default:
            QLineF newLine (m_pLine->line ().p1 (), mouseEvent->scenePos ());
            m_pLine->setLine (newLine);
            break;
        }
    return 0;
}

int
CCreateLine::cancel ()
{
    if (m_nStep == 1)
        {
            m_pDiagramScene->removeItem (m_pLine);
        }
    m_nStep = 0;
    return 0;
}
