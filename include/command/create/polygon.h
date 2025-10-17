#pragma once

#include <QPointF>
#include <QVector>

#include "command/command.h"

class QGraphicsPolygonItem;
class QGraphicsLineItem;

class CCreatePolygon : public CCommand
{
  private:
    QPointF m_begin;
    QPointF m_end;
    QVector<QPointF> m_pPositions;
    QGraphicsPolygonItem *m_pPolygon;
    QVector<QGraphicsLineItem *> m_pTempLines;
    QGraphicsLineItem *m_pTempLine;

  public:
    CCreatePolygon (DiagramScene *pDiagramScene);
    ~CCreatePolygon () override;

    int getType () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onLButtonDblClk (QGraphicsSceneMouseEvent *mouseEvent) override;
};
