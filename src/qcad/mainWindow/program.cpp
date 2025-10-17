#include "mainWindow.h"

#include <QApplication>
#include <QDebug>
#include <QMessageBox>

void
MainWindow::quitProgram ()
{
    qDebug () << "Quit Program command triggered";
    QApplication::quit ();
}

void
MainWindow::aboutProgram ()
{
    qDebug () << "About Program command triggered";
    QMessageBox::about (
        this, tr ("About QCAD"),
        tr ("<p><b>Small 2D Graphics System - HUST CAD Center</b></p>"
            "<h2>QCAD</h2>"
            "<p>A Computer-Aided Design (CAD) application built with Qt.</p>"
            "<p>Version: 0.1.0</p>"
            "<p>Copyright © 2024</p>"));
}

void
MainWindow::whatsnewProgram ()
{
    qDebug () << "What's New command triggered";
    QMessageBox::information (
        this, tr ("What's New"),
        tr ("<p>GitHub: <a href='https://github.com/amas127/qcad-homework'>"
            "github.com/amas127/qcad-homework</a></p>"
            "<h2>What's New in QCAD</h2>"
            "<p><b>Version 0.1.0 - Major Refactoring Release</b></p>"
            "<h3>Project Refactoring Highlights:</h3>"
            "<ul>"
            "<li><b>CMake Build System:</b> Restructured the entire project "
            "with a modern CMake-based build framework</li>"
            "<li><b>Code Cleanup:</b> Removed isolated and deprecated "
            "implementations for better maintainability</li>"
            "<li><b>Cross-Platform Compatibility:</b> Enhanced support for "
            "Windows, macOS, and Linux platforms</li>"
            "<li><b>Multi-Language Support:</b> Implemented internationalization "
            "with support for English, Simplified Chinese, Traditional Chinese, "
            "and Japanese</li>"
            "<li><b>Memory Management:</b> Fixed multiple memory leak issues "
            "for improved stability</li>"
            "</ul>"
            "<h3>Core Features:</h3>"
            "<ul>"
            "<li>Basic drawing tools: Line, Circle, Arc, Rectangle, Ellipse, "
            "Polygon, Text</li>"
            "<li>Entity modification: Select, Move, Rotate, Mirror, Remove</li>"
            "<li>File operations: Save/Load with serialization support</li>"
            "<li>View manipulation: Dynamic Pan/Zoom, Zoom In/Out, Zoom All</li>"
            "</ul>"));
}