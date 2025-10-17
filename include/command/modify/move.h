#pragma once

#include <QPointF>

#include "command/command.h"

class QGraphicsLineItem;
class QGraphicsItem;
class QGraphicsSceneMouseEvent;
class DiagramScene;

class CModifyMove : public CCommand
{
  private:
    QPointF m_basePos;
    QPointF m_desPos;

    QGraphicsLineItem *m_pTempLine;
    QGraphicsItem *m_pSelectItem;

  public:
    CModifyMove (DiagramScene *pScene);
    ~CModifyMove () override;

    int getType () override;
    int cancel () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
};
