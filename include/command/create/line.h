#pragma once

#include <QPointF>
#include <QVector>

#include "command/command.h"

class DiagramScene;
class QGraphicsLineItem;

class CCreateLine : public CCommand
{
  private:
    QPointF m_begin;
    QPointF m_end;
    QVector<QPointF> m_pPositions;
    QGraphicsLineItem *m_pLine;

  public:
    CCreateLine (DiagramScene *pDiagramScene);
    ~CCreateLine () override;

    int getType () override;
    int cancel () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
};
