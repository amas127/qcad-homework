#pragma once

#include <QDir>
#include <QMainWindow>
#include <QPointF>
#include <QRectF>
#include <qcolor.h>
#include <qgraphicsitem.h>
#include <qmainwindow.h>
#include <qnamespace.h>
#include <qobjectdefs.h>
#include <qpoint.h>
#include <qstringliteral.h>
// #include "diagramItem.h"

// #include "diagram/item.h"

namespace InitConfig
{
inline constexpr auto unifiedStyleOnMac = true;
inline constexpr auto mainWindowHeight = 1200;
inline constexpr auto mainWindowWidth = 1600;
// inline constexpr auto mainWindowFont = "Roboto";
inline constexpr auto mainWindowView
    = QRectF (QPointF (-100, -100), QPointF (100, 100));
}

class QGraphicsScene;
class QAction;
class QToolBox;
class QComboBox;
class QFontComboBox;
class QButtonGroup;
class QGraphicsTextItem;
class QFont;
class QToolButton;
class QAbstractButton;
class QGraphicsView;
class QGraphicsItem;
class QGridLayout;
class QStatusBar;

class MainWindow : public QMainWindow
{
    Q_OBJECT

  public:
    MainWindow ();

  private:
    QString defaultNewFileName = tr ("Untitled");
    QString defaultNewFileSuffix = QStringLiteral (".qcad");
    QString defaultNewFileDir
        = QDir (QDir::homePath () + "/Documents").filePath ("");
    QString defaultNewFileFilter = tr ("QCAD Files (*") + defaultNewFileSuffix
                                   + tr (");;All Files (*)");
    QDataStream::Version defaultIOVersion = QDataStream::Version::Qt_6_7;

    QString currentFileName;

    QGraphicsScene *scene = nullptr;
    QGraphicsView *view = nullptr;

    /* ------ createActions ------- */
    void createActions ();

    // file
    QAction *newFileAction = nullptr;
    QAction *openFileAction = nullptr;
    QAction *saveFileAction = nullptr;
    QAction *saveAsFileAction = nullptr;

    Q_SLOT void newFile ();
    Q_SLOT void openFile ();
    Q_SLOT void saveFile ();
    Q_SLOT void saveAsFile ();

    static inline void serializeScene (QDataStream &ostream,
                                       QGraphicsScene *scene);
    static inline void deserializeScene (QDataStream &istream,
                                         QGraphicsScene *scene);

    static inline void serializeCommonItemProperties (QDataStream &ostream,
                                                      QGraphicsItem *item);
    static inline void serializeLineItem (QDataStream &ostream,
                                          QGraphicsLineItem *lineItem);
    static inline void serializeRectItem (QDataStream &ostream,
                                          QGraphicsRectItem *rectItem);
    static inline void
    serializeEllipseItem (QDataStream &ostream,
                          QGraphicsEllipseItem *ellipseItem);
    static inline void
    serializePolygonItem (QDataStream &ostream,
                          QGraphicsPolygonItem *polygonItem);
    static inline void serializeTextItem (QDataStream &ostream,
                                          QGraphicsTextItem *textItem);
    static inline void serializePathItem (QDataStream &ostream,
                                          QGraphicsPathItem *pathItem);
    static inline void
    deserializeCommonItemProperties (QGraphicsItem *item, QPointF pos,
                                     qreal rotation, qreal scale, qreal zValue,
                                     bool visible);
    static inline QGraphicsLineItem *
    deserializeLineItem (QDataStream &istream);
    static inline QGraphicsRectItem *
    deserializeRectItem (QDataStream &istream);
    static inline QGraphicsEllipseItem *
    deserializeEllipseItem (QDataStream &istream);
    static inline QGraphicsPolygonItem *
    deserializePolygonItem (QDataStream &istream);
    static inline QGraphicsTextItem *
    deserializeTextItem (QDataStream &istream);
    static inline QGraphicsPathItem *
    deserializePathItem (QDataStream &istream);

    // draw
    QAction *drawLineAction = nullptr;
    QAction *drawCircleAction = nullptr;
    QAction *drawArcAction = nullptr;
    QAction *drawRectAction = nullptr;
    QAction *drawEllipseAction = nullptr;
    QAction *drawPolygonAction = nullptr;
    QAction *drawTextAction = nullptr;

    Q_SLOT void drawLine ();
    Q_SLOT void drawCircle ();
    Q_SLOT void drawArc ();
    Q_SLOT void drawRect ();
    Q_SLOT void drawEllipse ();
    Q_SLOT void drawPolygon ();
    Q_SLOT void drawText ();

    // text
    QAction *textBoldAction = nullptr;
    QAction *textItalicAction = nullptr;
    QAction *textUnderlineAction = nullptr;

    Q_SLOT void textBold ();
    Q_SLOT void textItalic ();
    Q_SLOT void textUnderline ();

    // modify
    QAction *selectEntityAction = nullptr;
    QAction *moveEntityAction = nullptr;
    QAction *rotateEntityAction = nullptr;
    QAction *mirrorEntityAction = nullptr;
    QAction *removeEntityAction = nullptr;

    Q_SLOT void selectEntity ();
    Q_SLOT void moveEntity ();
    Q_SLOT void rotateEntity ();
    Q_SLOT void mirrorEntity ();
    Q_SLOT void removeEntity ();

    // view
    QAction *panDynamicAction = nullptr;
    QAction *zoomDynamicAction = nullptr;
    QAction *zoomInAction = nullptr;
    QAction *zoomOutAction = nullptr;
    QAction *zoomAllAction = nullptr;

    Q_SLOT void panDynamic ();
    Q_SLOT void zoomDynamic ();
    Q_SLOT void zoomIn ();
    Q_SLOT void zoomOut ();
    Q_SLOT void zoomAll ();

    // // layer
    // QAction *sendFrontAction = nullptr;
    // QAction *sendBackAction = nullptr;

    // Q_SLOT void sendFront ();
    // Q_SLOT void sendBack ();

    // program
    QAction *quitProgramAction = nullptr;
    QAction *aboutProgramAction = nullptr;
    QAction *whatsnewProgramAction = nullptr;

    Q_SLOT void quitProgram ();
    Q_SLOT void aboutProgram ();
    Q_SLOT void whatsnewProgram ();
    /* ------ createActions ------- */

    /* ------ createMenus ------ */
    void createMenus ();
    QMenu *fileMenu = nullptr;
    QMenu *helpMenu = nullptr;
    /* ------ createMenus ------ */

    /* ------ createToolBars ------ */
    void createToolBars ();
    QMenu *createDefaultColorMenu (const QColor &defaultColor);
    QPixmap createColorToolButtonPixmap (const QString &imageFile,
                                         const QColor &color);
    QStringList createDefaultTextFonts ();

    QToolBar *fileToolBar = nullptr;
    QToolBar *drawToolBar = nullptr;
    QToolBar *modifyToolBar = nullptr;
    QToolBar *viewToolBar = nullptr;
    QToolBar *attrToolBar = nullptr;
    QToolBar *textToolBar = nullptr;

    // attrToolBar
    void connectAttrToolBarKids ();

    Q_SLOT void lineTypeChanged (const QString &sType);
    Q_SLOT void lineWidthChanged (const QString &sType);
    Q_SLOT void lineColorChanged ();
    Q_SLOT void floodColorChanged ();

    QList<std::pair<QColor, QString>> defaultColorMenuOptions{ {
        { Qt::GlobalColor::black, tr ("black") },
        { Qt::GlobalColor::white, tr ("white") },
        { Qt::GlobalColor::red, tr ("red") },
        { Qt::GlobalColor::blue, tr ("blue") },
        { Qt::GlobalColor::green, tr ("green") },
        { Qt::GlobalColor::yellow, tr ("yellow") },
        { Qt::GlobalColor::transparent, tr("transparent") },
    } };
    QColor defaultLineColor = Qt::GlobalColor::black;
    QColor defaultFloodColor = Qt::GlobalColor::transparent;

    // textToolBar
    void connectTextToolBarKids ();

    Q_SLOT void textFontChanged (const QFont &font);
    Q_SLOT void textSizeChanged (const QString &size);
    Q_SLOT void textColorChanged ();
    /* ------ createToolBars ------ */

    // void unCheckAllCommand ();
    // QWidget *createBackgroundCellWidget (const QString &text,
    //                                      const QString &image);

    // QMenu *createColorMenu (const char *slot, QColor defaultColor);
    // QIcon createColorToolButtonIcon (const QString &image, QColor color);
    // QIcon createColorIcon (QColor color);

    // private slots:
    // void bgButtonGroupClicked (QAbstractButton *button);
    //
    // void deleteItem ();
    // void pointerGroupClicked (int id);

    // void itemInserted (DiagramItem *item);
    // void textInserted (QGraphicsTextItem *item);
    // void currentFontChanged (const QFont &font);
    // void fontSizeChanged (const QString &size);
    // void sceneScaleChanged (const QString &scale);
    // void textColorChanged ();
    // void itemColorChanged ();
    // void lineColorChanged ();
    // void textButtonTriggered ();
    // void fillButtonTriggered ();
    // void lineButtonTriggered ();
    // void handleFontChange ();
    // void itemSelected (QGraphicsItem *item);
    // void about ();
};

// extern MainWindow *pMainWindow;

// void Prompt (QString sInfo);
