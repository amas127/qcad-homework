#pragma once

#include <QPointF>
#include <QString>

class QGraphicsSceneMouseEvent;
class DiagramScene;

enum ECommandType
{
    ctSelect = 0,

    ctCreateLine = 1,
    ctCreateRectangle,
    ctCreateCircle,
    ctCreateArc,
    ctCreateEllipse,
    ctCreatePolygon,
    ctCreateText,

    // ctMove = 11,
    // ctRotate,
    // ctMirror,

    ctModifyMove = 11,
    ctModifyRotate,
    ctModifyMirror,

    // ctZoomPan = 20,
    // ctZoomWindow,
    ctViewPan = 20,
    ctViewZoom,
};

class CCommand
{
  protected:
    int m_nStep;
    bool m_bCaptured;
    QPointF m_ptCapture;

    void showCapturePoint (const QPointF &pos, bool bShow = false);
    bool getNearKeyPoint (QPointF &pt);
    DiagramScene *m_pDiagramScene;

  public:
    CCommand ()
    {
        m_nStep = 0;
        m_bCaptured = false;
    }

    CCommand (DiagramScene *pScene)
    {
        m_nStep = 0;
        m_bCaptured = false;
        m_pDiagramScene = pScene;
    }

    virtual ~CCommand () = default;

    virtual int getType () = 0;
    virtual int cancel ();
    virtual int onLButtonDown (QGraphicsSceneMouseEvent *mouseEvent) = 0;
    virtual int onLButtonDblClk (QGraphicsSceneMouseEvent *mouseEvent);
    virtual int onRButtonDown (QGraphicsSceneMouseEvent *mouseEvent);
    virtual int onMouseMove (QGraphicsSceneMouseEvent *mouseEvent);
};
