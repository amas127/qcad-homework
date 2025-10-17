#pragma once

#include <QPointF>
#include <QRectF>

#include "command/command.h"

class QGraphicsEllipseItem;
class DiagramScene;
class QGraphicsSceneMouseEvent;

class CCreateEllipse : public CCommand
{
  private:
    QPointF m_topLeft;
    QPointF m_bottomRight;
    QGraphicsEllipseItem *m_pEllipse;

  public:
    CCreateEllipse (DiagramScene *pDiagramScene);
    ~CCreateEllipse () override;

    int getType () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
};
