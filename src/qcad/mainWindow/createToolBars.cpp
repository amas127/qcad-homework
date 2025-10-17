#include "mainWindow.h"

// #include <QColor>
// #include <QComboBox>
#include <QFontComboBox>
// #include <QIcon>
// #include <QList>
#include <QMenu>
#include <QPainter>
#include <QPixmap>
// #include <QRect>
#include <QToolBar>
#include <QToolButton>

void
MainWindow::createToolBars ()
{
    fileToolBar = addToolBar (tr ("file"));
    fileToolBar->addAction (newFileAction);
    fileToolBar->addAction (openFileAction);
    fileToolBar->addAction (saveFileAction);
    fileToolBar->addAction (saveAsFileAction);

    drawToolBar = addToolBar (tr ("draw"));
    drawToolBar->addAction (drawLineAction);
    drawToolBar->addAction (drawCircleAction);
    drawToolBar->addAction (drawArcAction);
    drawToolBar->addAction (drawRectAction);
    drawToolBar->addAction (drawEllipseAction);
    drawToolBar->addAction (drawPolygonAction);
    drawToolBar->addAction (drawTextAction);

    modifyToolBar = addToolBar (tr ("modify"));
    modifyToolBar->addAction (selectEntityAction);
    modifyToolBar->addAction (moveEntityAction);
    modifyToolBar->addAction (rotateEntityAction);
    modifyToolBar->addAction (mirrorEntityAction);
    modifyToolBar->addAction (removeEntityAction);

    viewToolBar = addToolBar (tr ("view"));
    viewToolBar->addAction (panDynamicAction);
    viewToolBar->addAction (zoomDynamicAction);
    viewToolBar->addAction (zoomInAction);
    viewToolBar->addAction (zoomOutAction);
    viewToolBar->addAction (zoomAllAction);

    attrToolBar = addToolBar (tr ("attribute"));
    connectAttrToolBarKids ();

    textToolBar = addToolBar (tr ("text"));
    connectTextToolBarKids ();
}

void
MainWindow::connectAttrToolBarKids ()
{
    QComboBox *lineTypeComboBox = new QComboBox (this);
    lineTypeComboBox->addItem (tr ("Solid Line"));
    lineTypeComboBox->addItem (tr ("Dashed Line"));
    lineTypeComboBox->addItem (tr ("Dash-Dot Line"));
    lineTypeComboBox->setCurrentIndex (0);
    connect (lineTypeComboBox, &QComboBox::currentTextChanged, this,
             &MainWindow::lineTypeChanged);
    attrToolBar->addWidget (lineTypeComboBox);

    QComboBox *lineWidthComboBox = new QComboBox (this);
    lineWidthComboBox->addItem (tr ("Width 1"));
    lineWidthComboBox->addItem (tr ("Width 2"));
    lineWidthComboBox->addItem (tr ("Width 3"));
    lineWidthComboBox->addItem (tr ("Width 4"));
    lineWidthComboBox->setCurrentIndex (0);
    connect (lineWidthComboBox, &QComboBox::currentTextChanged, this,
             &MainWindow::lineWidthChanged);
    attrToolBar->addWidget (lineWidthComboBox);

    QToolButton *lineColorToolButton = new QToolButton (this);
    lineColorToolButton->setPopupMode (
        QToolButton::ToolButtonPopupMode::MenuButtonPopup);
    lineColorToolButton->setMenu (createDefaultColorMenu (defaultLineColor));
    lineColorToolButton->setIcon (QIcon (createColorToolButtonPixmap (
        QString (":/icons/draw/linefill.png"), defaultLineColor)));
    for (QAction *action : lineColorToolButton->menu ()->actions ())
        {
            connect (action, &QAction::triggered, this,
                     &MainWindow::lineColorChanged);
        }
    attrToolBar->addWidget (lineColorToolButton);

    QToolButton *floodColorToolButton = new QToolButton (this);
    floodColorToolButton->setPopupMode (
        QToolButton::ToolButtonPopupMode::MenuButtonPopup);
    floodColorToolButton->setMenu (createDefaultColorMenu (defaultFloodColor));
    floodColorToolButton->setIcon (QIcon (createColorToolButtonPixmap (
        QString (":/icons/draw/floodfill.png"), defaultFloodColor)));
    for (QAction *action : floodColorToolButton->menu ()->actions ())
        {
            connect (action, &QAction::triggered, this,
                     &MainWindow::floodColorChanged);
        }
    attrToolBar->addWidget (floodColorToolButton);
}

void
MainWindow::connectTextToolBarKids ()
{
    QFontComboBox *textFontComboBox = new QFontComboBox (this);
    connect (textFontComboBox, &QFontComboBox::currentFontChanged, this,
             &MainWindow::textFontChanged);

    QComboBox *textSizeComboBox = new QComboBox (this);
    textSizeComboBox->setEditable (true);
    textSizeComboBox->addItems (createDefaultTextFonts ());
    QIntValidator *validator = new QIntValidator (2, 64, this);
    textSizeComboBox->setValidator (validator);
    connect (textSizeComboBox, &QComboBox::currentTextChanged, this,
             &MainWindow::textSizeChanged);

    QToolButton *textColorToolButton = new QToolButton (this);
    textColorToolButton->setPopupMode (
        QToolButton::ToolButtonPopupMode::MenuButtonPopup);
    textColorToolButton->setMenu (
        createDefaultColorMenu (Qt::GlobalColor::black));
    textColorToolButton->setIcon (QIcon (createColorToolButtonPixmap (
        ":/icons/text/color.png", Qt::GlobalColor::black)));
    textColorToolButton->setAutoFillBackground (true);
    for (QAction *action : textColorToolButton->menu ()->actions ())
        {
            connect (action, &QAction::triggered, this,
                     &MainWindow::textColorChanged);
        }

    textToolBar->addWidget (textFontComboBox);
    textToolBar->addWidget (textSizeComboBox);
    textToolBar->addWidget (textColorToolButton);
    textToolBar->addAction (textBoldAction);
    textToolBar->addAction (textItalicAction);
    textToolBar->addAction (textUnderlineAction);
}

QPixmap
MainWindow::createColorToolButtonPixmap (const QString &imageFile,
                                         const QColor &color)
{
    QPixmap pixmap (50, 80);
    pixmap.fill (Qt::GlobalColor::transparent);
    QPainter painter (&pixmap);
    painter.drawPixmap (QRect (0, 0, 50, 60), QPixmap (imageFile));
    painter.fillRect (QRect (0, 60, 50, 80), color);
    return pixmap;
}

QMenu *
MainWindow::createDefaultColorMenu (const QColor &defaultColor)
{
    QMenu *menu = new QMenu (this);
    for (auto color : defaultColorMenuOptions)
        {
            QAction *action = new QAction (std::get<1> (color), this);
            action->setData (std::get<0> (color));
            QPixmap pixmap (20, 20);
            pixmap.fill (std::get<0> (color));
            action->setIcon (QIcon (pixmap));
            menu->addAction (action);
            if (std::get<0> (color) == defaultColor)
                {
                    menu->setDefaultAction (action);
                }
        }
    return menu;
}

QStringList
MainWindow::createDefaultTextFonts ()
{
    QStringList qStringList;
    for (int i = 6; i < 30; i += 2)
        {
            qStringList.push_back (QString ().setNum (i));
        }
    return qStringList;
}
