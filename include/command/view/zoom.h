#pragma once

#include <QPointF>

#include "command/command.h"

class QGraphicsView;
class QGraphicsRectItem;
class DiagramScene;
class QGraphicsSceneMouseEvent;

class CViewZoom : public CCommand
{
  private:
    QPointF m_basePos;
    QPointF m_desPos;
    QGraphicsView *m_pView;
    QGraphicsRectItem *m_pRect;

  public:
    CViewZoom (DiagramScene *pScene);
    ~CViewZoom () override;

    int getType () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
};
