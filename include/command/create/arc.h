#pragma once

#include <QPointF>

#include "command/command.h"

class QGraphicsPathItem;
class QGraphicsLineItem;
class QGraphicsSceneMouseEvent;
class DiagramScene;

class CCreateArc : public CCommand
{
  private:
    QPointF m_center;
    QPointF m_begin;
    QPointF m_end;
    QGraphicsPathItem *m_pArc;
    QGraphicsLineItem *m_pLineItem;
    qreal r;

  public:
    CCreateArc (DiagramScene *pDiagramScene);
    ~CCreateArc () override;

    int getType () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
};
