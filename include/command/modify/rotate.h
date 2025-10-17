#pragma once

#include <QPointF>

#include "command/command.h"

class QGraphicsLineItem;
class QGraphicsItem;
class DiagramScene;
class QGraphicsSceneMouseEvent;

class CModifyRotate : public CCommand
{
  private:
    QPointF m_basePos;
    QPointF m_desPos;

    QGraphicsLineItem *m_pTempLine;
    QGraphicsItem *m_pSelectItem;

  public:
    CModifyRotate (DiagramScene *pScene);
    ~CModifyRotate () override;

    int getType () override;
    int cancel () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
};
