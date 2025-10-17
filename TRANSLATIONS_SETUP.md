# Qt 自动翻译设置完成 / Qt Translation Setup Complete

[中文](#中文说明) | [English](#english-documentation)

---

## 中文说明

### ✅ 已完成的配置

QCAD 项目现已完全支持 Qt 的自动翻译系统。所有配置已完成并测试通过。

### 📁 新增文件和目录

```
qcad/
├── translations/                          # 翻译文件目录
│   ├── qcad_zh_CN.ts                     # 简体中文翻译（源文件）
│   └── README.md                          # 翻译系统文档
├── scripts/
│   ├── update_translations.sh             # 更新翻译脚本
│   └── test_translations.sh               # 测试翻译脚本
└── TRANSLATIONS_SETUP.md                  # 本文档
```

### 🔧 修改的文件

1. **CMakeLists.txt**
   - 添加 `LinguistTools` 依赖
   - 配置 `qt_standard_project_setup` 的 i18n 参数
   - 设置源语言为英语，目标语言为简体中文

2. **src/CMakeLists.txt**
   - 添加 `qt_add_translations` 配置
   - 指定 .ts 文件路径
   - 配置资源前缀为 `/translations`

3. **src/qcad/mainWindow.cpp**
   - 在 `main()` 函数中添加翻译加载代码
   - 自动检测系统语言环境
   - 加载对应的翻译文件

### 📝 翻译统计

- **已翻译**: 79/79 (100%)
- **未翻译**: 0
- **支持语言**: 英语（默认）、简体中文

### 🚀 快速开始

#### 1. 重新编译项目

```bash
cd /home/amas/Projects/qcad
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

编译时会自动：
- 从 `.ts` 文件生成 `.qm` 文件
- 将翻译嵌入到应用程序资源中

#### 2. 运行中文版本

```bash
# 使用中文语言环境运行
LANG=zh_CN.UTF-8 ./bin/debug/qcad

# 或使用测试脚本
./scripts/test_translations.sh zh
```

#### 3. 运行英文版本

```bash
# 使用英文语言环境运行
LANG=en_US.UTF-8 ./bin/debug/qcad

# 或使用测试脚本
./scripts/test_translations.sh en
```

### 🔄 工作流程

#### 添加或修改可翻译字符串

1. 在源代码中使用 `tr()` 函数：

```cpp
// 示例
QString message = tr("Hello, World!");
QAction *action = new QAction(tr("&Open"), this);
```

2. 更新翻译文件：

```bash
./scripts/update_translations.sh
```

3. 编辑翻译（可选使用 Qt Linguist）：

```bash
# 使用 Qt Linguist GUI 编辑
linguist translations/qcad_zh_CN.ts

# 或直接编辑 .ts 文件（XML 格式）
```

4. 重新编译项目：

```bash
cd build && ninja
```

### 📊 翻译覆盖范围

当前已翻译的模块：

- ✅ 文件操作（新建、打开、保存、另存为）
- ✅ 绘图工具（直线、圆、圆弧、矩形、椭圆、多边形、文本）
- ✅ 文本格式（粗体、斜体、下划线）
- ✅ 实体操作（选择、移动、旋转、镜像、删除）
- ✅ 视图操作（平移、缩放、放大、缩小、全部显示）
- ✅ 程序信息（关于、新功能、退出）
- ✅ 菜单和工具栏
- ✅ 错误消息和状态提示
- ✅ 颜色名称（黑、白、红、蓝、绿、黄）

### 🛠️ 实用脚本

#### update_translations.sh
自动提取源代码中的所有可翻译字符串到 `.ts` 文件。

```bash
./scripts/update_translations.sh
```

功能：
- 扫描 `src/` 和 `include/` 目录
- 提取所有 `tr()` 调用
- 更新 `translations/qcad_zh_CN.ts`
- 移除已废弃的条目

#### test_translations.sh
交互式测试不同语言版本。

```bash
# 交互模式
./scripts/test_translations.sh

# 直接运行英文版
./scripts/test_translations.sh en

# 直接运行中文版
./scripts/test_translations.sh zh
```

### 🌐 添加新语言

1. 在 `CMakeLists.txt` 中添加新语言代码：

```cmake
qt_standard_project_setup(
    I18N_SOURCE_LANGUAGE "en"
    I18N_TRANSLATED_LANGUAGES "zh-CN" "ja" "de" "fr"  # 添加日语、德语、法语等
)
```

2. 在 `src/CMakeLists.txt` 中添加新的 .ts 文件：

```cmake
qt_add_translations(${EXECUTABLE_NAME}
    TS_FILES
        ${CMAKE_SOURCE_DIR}/translations/qcad_zh_CN.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_ja.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_de.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_fr.ts
    RESOURCE_PREFIX "/translations"
)
```

3. 生成新的翻译文件：

```bash
lupdate-qt6 -recursive src include -ts translations/qcad_ja.ts
```

4. 翻译并编译。

### 🐛 故障排除

**问题：翻译没有显示**

解决方案：
1. 检查编译输出，确认生成了 `.qm` 文件
2. 验证系统语言环境：`echo $LANG`
3. 检查 mainWindow.cpp 中的调试输出
4. 确保字符串使用了 `tr()` 函数

**问题：lupdate 命令未找到**

解决方案：
```bash
# Fedora/RHEL
sudo dnf install qt6-linguist

# Ubuntu/Debian
sudo apt install qt6-l10n-tools
```

**问题：编译时出现翻译相关错误**

解决方案：
1. 清理构建目录：`rm -rf build`
2. 重新配置：`cmake -B build -DCMAKE_BUILD_TYPE=Debug`
3. 重新编译：`cmake --build build`

### 📚 相关文档

- 翻译系统详细说明：`translations/README.md`
- Qt 国际化文档：https://doc.qt.io/qt-6/internationalization.html
- Qt Linguist 手册：https://doc.qt.io/qt-6/qtlinguist-index.html

---

## English Documentation

### ✅ Completed Configuration

The QCAD project now fully supports Qt's automatic translation system. All configurations have been completed and tested.

### 📁 New Files and Directories

```
qcad/
├── translations/                          # Translation files directory
│   ├── qcad_zh_CN.ts                     # Simplified Chinese translation (source)
│   └── README.md                          # Translation system documentation
├── scripts/
│   ├── update_translations.sh             # Update translations script
│   └── test_translations.sh               # Test translations script
└── TRANSLATIONS_SETUP.md                  # This document
```

### 🔧 Modified Files

1. **CMakeLists.txt**
   - Added `LinguistTools` dependency
   - Configured `qt_standard_project_setup` i18n parameters
   - Set source language to English, target language to Simplified Chinese

2. **src/CMakeLists.txt**
   - Added `qt_add_translations` configuration
   - Specified .ts file paths
   - Configured resource prefix as `/translations`

3. **src/qcad/mainWindow.cpp**
   - Added translation loading code in `main()` function
   - Automatic system locale detection
   - Loads corresponding translation files

### 📝 Translation Statistics

- **Translated**: 79/79 (100%)
- **Untranslated**: 0
- **Supported Languages**: English (default), Simplified Chinese

### 🚀 Quick Start

#### 1. Rebuild the Project

```bash
cd /home/amas/Projects/qcad
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

During compilation:
- `.qm` files are automatically generated from `.ts` files
- Translations are embedded into application resources

#### 2. Run Chinese Version

```bash
# Run with Chinese locale
LANG=zh_CN.UTF-8 ./bin/debug/qcad

# Or use test script
./scripts/test_translations.sh zh
```

#### 3. Run English Version

```bash
# Run with English locale
LANG=en_US.UTF-8 ./bin/debug/qcad

# Or use test script
./scripts/test_translations.sh en
```

### 🔄 Workflow

#### Adding or Modifying Translatable Strings

1. Use `tr()` function in source code:

```cpp
// Example
QString message = tr("Hello, World!");
QAction *action = new QAction(tr("&Open"), this);
```

2. Update translation files:

```bash
./scripts/update_translations.sh
```

3. Edit translations (optionally use Qt Linguist):

```bash
# Edit with Qt Linguist GUI
linguist translations/qcad_zh_CN.ts

# Or directly edit .ts file (XML format)
```

4. Rebuild the project:

```bash
cd build && ninja
```

### 📊 Translation Coverage

Currently translated modules:

- ✅ File operations (New, Open, Save, Save As)
- ✅ Drawing tools (Line, Circle, Arc, Rectangle, Ellipse, Polygon, Text)
- ✅ Text formatting (Bold, Italic, Underline)
- ✅ Entity operations (Select, Move, Rotate, Mirror, Remove)
- ✅ View operations (Pan, Zoom, Zoom In, Zoom Out, Zoom All)
- ✅ Program information (About, What's New, Quit)
- ✅ Menus and toolbars
- ✅ Error messages and status tips
- ✅ Color names (Black, White, Red, Blue, Green, Yellow)

### 🛠️ Utility Scripts

#### update_translations.sh
Automatically extracts all translatable strings from source code to `.ts` files.

```bash
./scripts/update_translations.sh
```

Features:
- Scans `src/` and `include/` directories
- Extracts all `tr()` calls
- Updates `translations/qcad_zh_CN.ts`
- Removes obsolete entries

#### test_translations.sh
Interactive testing of different language versions.

```bash
# Interactive mode
./scripts/test_translations.sh

# Run English version directly
./scripts/test_translations.sh en

# Run Chinese version directly
./scripts/test_translations.sh zh
```

### 🌐 Adding New Languages

1. Add new language code in `CMakeLists.txt`:

```cmake
qt_standard_project_setup(
    I18N_SOURCE_LANGUAGE "en"
    I18N_TRANSLATED_LANGUAGES "zh-CN" "ja" "de" "fr"  # Add Japanese, German, French, etc.
)
```

2. Add new .ts file in `src/CMakeLists.txt`:

```cmake
qt_add_translations(${EXECUTABLE_NAME}
    TS_FILES
        ${CMAKE_SOURCE_DIR}/translations/qcad_zh_CN.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_ja.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_de.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_fr.ts
    RESOURCE_PREFIX "/translations"
)
```

3. Generate new translation file:

```bash
lupdate-qt6 -recursive src include -ts translations/qcad_ja.ts
```

4. Translate and build.

### 🐛 Troubleshooting

**Issue: Translations not showing**

Solutions:
1. Check build output to confirm `.qm` files were generated
2. Verify system locale: `echo $LANG`
3. Check debug output in mainWindow.cpp
4. Ensure strings use `tr()` function

**Issue: lupdate command not found**

Solutions:
```bash
# Fedora/RHEL
sudo dnf install qt6-linguist

# Ubuntu/Debian
sudo apt install qt6-l10n-tools
```

**Issue: Translation-related errors during compilation**

Solutions:
1. Clean build directory: `rm -rf build`
2. Reconfigure: `cmake -B build -DCMAKE_BUILD_TYPE=Debug`
3. Rebuild: `cmake --build build`

### 📚 Related Documentation

- Detailed translation system: `translations/README.md`
- Qt Internationalization: https://doc.qt.io/qt-6/internationalization.html
- Qt Linguist Manual: https://doc.qt.io/qt-6/qtlinguist-index.html

---

## Summary

✅ **Translation system fully configured and operational**
✅ **79 strings translated to Chinese (100% coverage)**
✅ **Automatic locale detection implemented**
✅ **Utility scripts provided for maintenance**
✅ **Documentation complete**

**Next Steps:**
1. Test the application in both languages
2. Add translations as you add new features
3. Consider adding more languages (Japanese, German, etc.)
4. Periodically run `update_translations.sh` to keep translations in sync

**Quick Test:**
```bash
# Chinese
LANG=zh_CN.UTF-8 ./bin/debug/qcad

# English
LANG=en_US.UTF-8 ./bin/debug/qcad
```
