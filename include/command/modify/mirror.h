#pragma once

#include <QPointF>

#include "command/command.h"

class QGraphicsLineItem;
class QGraphicsItem;
class DiagramScene;
class QGraphicsSceneMouseEvent;

class CModifyMirror : public CCommand
{
  private:
    QPointF m_basePos;
    QPointF m_desPos;

    QGraphicsLineItem *m_pTempLine;
    QGraphicsItem *m_pSelectItem;

  public:
    CModifyMirror (DiagramScene *pScene);
    ~CModifyMirror () override;

    int getType () override;
    int cancel () override;
    int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) override;
    int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent) override;
};
