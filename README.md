# QCAD

A cross-platform Computer-Aided Design (CAD) application built with Qt.

## About

This project is a reimagined version of a classic Win32-based CAD application, modernized for cross-platform compatibility. Originally developed as a coursework assignment, it demonstrates fundamental CAD principles through a Qt-based implementation that runs on Windows, Linux, and macOS.

**Status:** 🚧 Active Development - Expect bugs and incomplete features

## Design Philosophy

CAD software embodies a simple yet profound philosophy: **precision through abstraction**. Every complex drawing begins with basic primitives—lines, circles, arcs. Every transformation is a composition of elementary operations. Every design is a conversation between intent and geometry.

This implementation embraces:

- **Command Pattern Architecture**: Every user action is encapsulated as a reversible command, enabling undo/redo and macro recording
- **Entity Abstraction**: Geometric primitives as first-class objects with inherent properties and behaviors
- **Interactive Feedback**: Real-time visual feedback during creation and modification operations
- **Separation of Concerns**: Clean separation between geometric logic, rendering, and user interaction

## Features

### Drawing Tools
- **Primitives**: Line, Circle, Arc, Ellipse, Rectangle, Polygon
- **Text**: Annotations and labels
- **Selection**: Pick and modify existing entities

### Modification Tools
- Move, Rotate, Mirror
- Zoom and Pan navigation
- Layer management

### Architecture
- Qt Graphics View Framework for rendering
- Command pattern for all operations
- Entity-based object model
- Scene graph organization

## Platform Compatibility

Built with modern CMake and Qt5/Qt6, supporting:
- Linux (primary development platform)
- Windows
- macOS

## Build Requirements

- CMake 3.16+
- C++17 compiler
- Qt5 (≥5.15) or Qt6

---

*"In CAD, as in life, every masterpiece begins with a single point."*
