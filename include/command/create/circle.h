#pragma once

#include <QPointF>
#include <QtGlobal>

#include "command/command.h"

class QGraphicsEllipseItem;
class QGraphicsLineItem;
class QGraphicsSceneMouseEvent;
class DiagramScene;

class CCreateCircle : public CCommand
{
  private:
    QPointF m_center;
    QPointF m_pos;
    QGraphicsEllipseItem *m_pCircle;
    QGraphicsLineItem *m_pTempLine;
    qreal r;

  public:
    CCreateCircle (DiagramScene *pDiagramScene);
    ~CCreateCircle () override;

    int getType () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onRButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
};
