#include "mainWindow.h"

#include <QAction>

void
MainWindow::createActions ()
{
    // file
    newFileAction
        = new QAction (QIcon (":/icons/file/new.png"), tr ("&New"), this);
    newFileAction->setShortcut (QKeySequence::New);
    newFileAction->setStatusTip (tr ("New file"));
    connect (newFileAction, &QAction::triggered, this, &MainWindow::newFile);

    openFileAction
        = new QAction (QIcon (":/icons/file/open.png"), tr ("&Open"), this);
    openFileAction->setShortcut (QKeySequence::Open);
    openFileAction->setStatusTip (tr ("Open file"));
    connect (openFileAction, &QAction::triggered, this, &MainWindow::openFile);

    saveFileAction
        = new QAction (QIcon (":/icons/file/save.png"), tr ("&Save"), this);
    saveFileAction->setShortcut (QKeySequence::Save);
    saveFileAction->setStatusTip (tr ("Save file"));
    connect (saveFileAction, &QAction::triggered, this, &MainWindow::saveFile);

    saveAsFileAction = new QAction (QIcon (":/icons/file/saveas.png"),
                                    tr ("Save &As ..."), this);
    saveAsFileAction->setShortcut (QKeySequence::SaveAs);
    saveAsFileAction->setStatusTip (tr ("Save file as ..."));
    connect (saveAsFileAction, &QAction::triggered, this,
             &MainWindow::saveAsFile);

    // draw
    drawLineAction = new QAction (QIcon (":/icons/draw/line.png"),
                                  tr ("Draw Line"), this);
    drawLineAction->setStatusTip (tr ("Draw line"));
    connect (drawLineAction, &QAction::triggered, this, &MainWindow::drawLine);

    drawCircleAction = new QAction (QIcon (":/icons/draw/circle.png"),
                                    tr ("Draw Circle"), this);
    drawCircleAction->setStatusTip (tr ("Draw circle"));
    connect (drawCircleAction, &QAction::triggered, this,
             &MainWindow::drawCircle);

    drawArcAction
        = new QAction (QIcon (":/icons/draw/arc.png"), tr ("Draw Arc"), this);
    drawArcAction->setStatusTip (tr ("Draw arc"));
    connect (drawArcAction, &QAction::triggered, this, &MainWindow::drawArc);

    drawRectAction = new QAction (QIcon (":/icons/draw/rect.png"),
                                  tr ("Draw Rect"), this);
    drawRectAction->setStatusTip (tr ("Draw rect"));
    connect (drawRectAction, &QAction::triggered, this, &MainWindow::drawRect);

    drawEllipseAction = new QAction (QIcon (":/icons/draw/ellipse.png"),
                                     tr ("Draw Ellipse"), this);
    drawEllipseAction->setStatusTip (tr ("Draw ellipse"));
    connect (drawEllipseAction, &QAction::triggered, this,
             &MainWindow::drawEllipse);

    drawPolygonAction = new QAction (QIcon (":/icons/draw/polygon.png"),
                                     tr ("Draw Polygon"), this);
    drawPolygonAction->setStatusTip (tr ("Draw polygon"));
    connect (drawPolygonAction, &QAction::triggered, this,
             &MainWindow::drawPolygon);

    drawTextAction = new QAction (QIcon (":/icons/draw/text.png"),
                                  tr ("Draw Text"), this);
    drawTextAction->setStatusTip (tr ("Draw text"));
    connect (drawTextAction, &QAction::triggered, this, &MainWindow::drawText);

    // text
    textBoldAction
        = new QAction (QIcon (":/icons/text/bold.png"), tr ("Bold"), this);
    textBoldAction->setStatusTip (tr ("Make text bold"));
    connect (textBoldAction, &QAction::triggered, this, &MainWindow::textBold);

    textItalicAction
        = new QAction (QIcon (":/icons/text/italic.png"), tr ("Italic"), this);
    textItalicAction->setStatusTip (tr ("Make text italic"));
    connect (textItalicAction, &QAction::triggered, this,
             &MainWindow::textItalic);

    textUnderlineAction = new QAction (QIcon (":/icons/text/underline.png"),
                                       tr ("Underline"), this);
    textUnderlineAction->setStatusTip (tr ("Make text underline"));
    connect (textUnderlineAction, &QAction::triggered, this,
             &MainWindow::textUnderline);

    // modify
    selectEntityAction = new QAction (QIcon (":/icons/modify/select.png"),
                                      tr ("Select Entity"), this);
    selectEntityAction->setStatusTip (tr ("Select entity"));
    connect (selectEntityAction, &QAction::triggered, this,
             &MainWindow::selectEntity);

    moveEntityAction = new QAction (QIcon (":/icons/modify/move.png"),
                                    tr ("Move Entity"), this);
    moveEntityAction->setStatusTip (tr ("Move entity"));
    connect (moveEntityAction, &QAction::triggered, this,
             &MainWindow::moveEntity);

    rotateEntityAction = new QAction (QIcon (":/icons/modify/rotate.png"),
                                      tr ("Rotate Entity"), this);
    rotateEntityAction->setStatusTip (tr ("Rotate entity"));
    connect (rotateEntityAction, &QAction::triggered, this,
             &MainWindow::rotateEntity);

    mirrorEntityAction = new QAction (QIcon (":/icons/modify/mirror.png"),
                                      tr ("Mirror Entity"), this);
    mirrorEntityAction->setStatusTip (tr ("Mirror entity"));
    connect (mirrorEntityAction, &QAction::triggered, this,
             &MainWindow::mirrorEntity);

    removeEntityAction = new QAction (QIcon (":/icons/modify/remove.png"),
                                      tr ("Remove Entity"), this);
    removeEntityAction->setStatusTip (tr ("Remove entity"));
    connect (removeEntityAction, &QAction::triggered, this,
             &MainWindow::removeEntity);

    // view
    panDynamicAction = new QAction (QIcon (":/icons/view/panDynamic.png"),
                                    tr ("Dynamically Pan"), this);
    panDynamicAction->setStatusTip (tr ("Dynamically pan view"));
    connect (panDynamicAction, &QAction::triggered, this,
             &MainWindow::panDynamic);

    zoomDynamicAction = new QAction (QIcon (":/icons/view/zoomDynamic.png"),
                                     tr ("Dynamically Zoom"), this);
    zoomDynamicAction->setStatusTip (tr ("Dynamically zoom view"));
    connect (zoomDynamicAction, &QAction::triggered, this,
             &MainWindow::zoomDynamic);

    zoomInAction = new QAction (QIcon (":/icons/view/zoomIn.png"),
                                tr ("Zoom In"), this);
    zoomInAction->setStatusTip (tr ("Zoom in"));
    connect (zoomInAction, &QAction::triggered, this, &MainWindow::zoomIn);

    zoomOutAction = new QAction (QIcon (":/icons/view/zoomOut.png"),
                                 tr ("Zoom Out"), this);
    zoomOutAction->setStatusTip (tr ("Zoom out"));
    connect (zoomOutAction, &QAction::triggered, this, &MainWindow::zoomOut);

    zoomAllAction = new QAction (QIcon (":/icons/view/zoomAll.png"),
                                 tr ("Zoom All"), this);
    zoomAllAction->setStatusTip (tr ("Zoom all"));
    connect (zoomAllAction, &QAction::triggered, this, &MainWindow::zoomAll);

    // // layer
    // sendFrontAction = new QAction (QIcon (":/icons/layer/sendFront.png"),
    //                                tr ("Send to Fronter Layer"), this);
    // sendFrontAction->setStatusTip (tr ("Send to fronter layer"));
    // connect (sendFrontAction, &QAction::triggered, this,
    //          &MainWindow::sendFront);

    // sendBackAction = new QAction (QIcon (":/icons/layer/sendBack.png"),
    //                               tr ("Send to Backer Layer"), this);
    // sendBackAction->setStatusTip (tr ("Send to backer layer"));
    // connect (sendBackAction, &QAction::triggered, this,
    // &MainWindow::sendBack);

    // program
    quitProgramAction = new QAction (QIcon (":/icons/standard/quit.png"),
                                     tr ("&Quit QCAD"), this);
    quitProgramAction->setShortcut (QKeySequence::Quit);
    quitProgramAction->setStatusTip (tr ("Quit QCAD"));
    connect (quitProgramAction, &QAction::triggered, this,
             &MainWindow::quitProgram);

    aboutProgramAction = new QAction (tr ("About QCAD"), this);
    aboutProgramAction->setShortcut (tr ("F1"));
    connect (aboutProgramAction, &QAction::triggered, this,
             &MainWindow::aboutProgram);

    whatsnewProgramAction = new QAction (tr ("What's New"), this);
    connect (whatsnewProgramAction, &QAction::triggered, this,
             &MainWindow::whatsnewProgram);
}
