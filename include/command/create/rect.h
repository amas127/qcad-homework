#pragma once

#include <QPointF>

#include "command/command.h"

class QGraphicsRectItem;
class DiagramScene;
class QGraphicsSceneMouseEvent;

class CCreateRect : public CCommand
{
  private:
    QPointF m_LeftTop;
    QPointF m_RightBottom;
    QGraphicsRectItem *m_pRect;

  public:
    CCreateRect (DiagramScene *pDiagramScene);
    ~CCreateRect () override;

    int getType () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
};
