#include "command/command.h"

#include <QGraphicsSceneMouseEvent>
#include <QStatusBar>
#include <QString>

void
CCommand::showCapturePoint (const QPointF &pos, bool bShow)
{
    // Not implemented
}

bool
CCommand::getNearKeyPoint (QPointF &pt)
{
    return false; // Not implemented
}

int
CCommand::onMouseMove (QGraphicsSceneMouseEvent *mouseEvent)
{
    QPointF pt = mouseEvent->scenePos ();

    if (getNearKeyPoint (pt))
        {
            if (!m_bCaptured)
                {
                    showCapturePoint (pt, true);
                }

            m_bCaptured = true;
            m_ptCapture = pt;
        }
    else if (m_bCaptured)
        {
            showCapturePoint (m_ptCapture, true);
        }
    return 0;
}

int
CCommand::onLButtonDblClk (QGraphicsSceneMouseEvent *mouseEvent)
{
    return 0;
}

int
CCommand::onRButtonDown (QGraphicsSceneMouseEvent *mouseEvent)
{
    cancel ();
    return 0;
}

int
CCommand::cancel ()
{
    m_nStep = 0;
    return 0;
}
