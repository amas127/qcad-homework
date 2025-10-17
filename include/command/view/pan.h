#pragma once

#include <QPointF>

#include "command/command.h"

class QGraphicsView;
class DiagramScene;
class QGraphicsSceneMouseEvent;

class CViewPan : public CCommand
{
  private:
    QPointF m_basePos;
    QPointF m_desPos;
    QGraphicsView *m_pView;

  public:
    CViewPan (DiagramScene *pScene);
    ~CViewPan () override;

    int getType () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
};
