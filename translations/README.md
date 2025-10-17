# QCAD 翻译系统 / QCAD Translation System

[中文](#中文) | [English](#english)

---

## 中文

### 概述

QCAD 使用 Qt 的国际化（i18n）系统来支持多语言界面。目前支持的语言：
- 英语（默认）
- 简体中文（zh_CN）

### 文件结构

```
translations/
├── README.md                 # 本文档
├── qcad_zh_CN.ts            # 简体中文翻译文件（源文件）
└── (qcad_zh_CN.qm)          # 编译后的翻译文件（构建时生成）
```

### 工作流程

#### 1. 提取可翻译字符串

在源代码中使用 `tr()` 函数标记需要翻译的字符串：

```cpp
// 示例
QAction *action = new QAction(tr("&Open"), this);
action->setStatusTip(tr("Open file"));
```

#### 2. 更新翻译文件

运行更新脚本来从源代码中提取所有可翻译字符串：

```bash
cd /path/to/qcad
./scripts/update_translations.sh
```

或手动运行 lupdate：

```bash
lupdate -recursive src include -ts translations/qcad_zh_CN.ts -no-obsolete
```

#### 3. 翻译字符串

使用 Qt Linguist 打开并编辑翻译文件：

```bash
linguist translations/qcad_zh_CN.ts
```

在 Qt Linguist 中：
- 选择未翻译的条目
- 在"翻译"栏输入中文翻译
- 按 Ctrl+Enter 标记为完成
- 保存文件（Ctrl+S）

#### 4. 编译项目

CMake 会自动将 `.ts` 文件编译为 `.qm` 文件：

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

#### 5. 测试翻译

运行应用程序并指定中文语言环境：

```bash
LANG=zh_CN.UTF-8 ./bin/debug/qcad
```

### 添加新语言

1. 在 `CMakeLists.txt` 中添加新语言代码：

```cmake
qt_standard_project_setup(
    I18N_SOURCE_LANGUAGE "en"
    I18N_TRANSLATED_LANGUAGES "zh-CN" "ja" "de"  # 添加日语、德语等
)
```

2. 在 `src/CMakeLists.txt` 中添加新的 .ts 文件：

```cmake
qt_add_translations(${EXECUTABLE_NAME}
    TS_FILES
        ${CMAKE_SOURCE_DIR}/translations/qcad_zh_CN.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_ja.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_de.ts
    RESOURCE_PREFIX "/translations"
)
```

3. 创建新的翻译文件：

```bash
lupdate -recursive src include -ts translations/qcad_ja.ts
```

### 翻译指南

- **保持简洁**：界面文本应该简短明了
- **一致性**：相同的术语使用相同的翻译
- **快捷键**：保留 `&` 符号用于快捷键（如 `&Open` → `打开(&O)`）
- **占位符**：保留格式化占位符（如 `%1`, `%2`）
- **HTML 标签**：保留 HTML 标签结构

### 常见术语对照

| English | 中文 |
|---------|------|
| File | 文件 |
| Open | 打开 |
| Save | 保存 |
| New | 新建 |
| Line | 直线 |
| Circle | 圆 |
| Arc | 圆弧 |
| Rectangle | 矩形 |
| Ellipse | 椭圆 |
| Polygon | 多边形 |
| Move | 移动 |
| Rotate | 旋转 |
| Mirror | 镜像 |
| Zoom | 缩放 |
| Pan | 平移 |

---

## English

### Overview

QCAD uses Qt's internationalization (i18n) system to support multilingual interfaces. Currently supported languages:
- English (default)
- Simplified Chinese (zh_CN)

### File Structure

```
translations/
├── README.md                 # This document
├── qcad_zh_CN.ts            # Simplified Chinese translation file (source)
└── (qcad_zh_CN.qm)          # Compiled translation file (generated at build time)
```

### Workflow

#### 1. Mark Translatable Strings

Use the `tr()` function in source code to mark strings for translation:

```cpp
// Example
QAction *action = new QAction(tr("&Open"), this);
action->setStatusTip(tr("Open file"));
```

#### 2. Update Translation Files

Run the update script to extract all translatable strings from source code:

```bash
cd /path/to/qcad
./scripts/update_translations.sh
```

Or manually run lupdate:

```bash
lupdate -recursive src include -ts translations/qcad_zh_CN.ts -no-obsolete
```

#### 3. Translate Strings

Open and edit the translation file using Qt Linguist:

```bash
linguist translations/qcad_zh_CN.ts
```

In Qt Linguist:
- Select untranslated entries
- Enter translation in the "Translation" field
- Press Ctrl+Enter to mark as finished
- Save the file (Ctrl+S)

#### 4. Build the Project

CMake will automatically compile `.ts` files to `.qm` files:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

#### 5. Test Translations

Run the application with a specific locale:

```bash
LANG=zh_CN.UTF-8 ./bin/debug/qcad
```

### Adding New Languages

1. Add the new language code in `CMakeLists.txt`:

```cmake
qt_standard_project_setup(
    I18N_SOURCE_LANGUAGE "en"
    I18N_TRANSLATED_LANGUAGES "zh-CN" "ja" "de"  # Add Japanese, German, etc.
)
```

2. Add the new .ts file in `src/CMakeLists.txt`:

```cmake
qt_add_translations(${EXECUTABLE_NAME}
    TS_FILES
        ${CMAKE_SOURCE_DIR}/translations/qcad_zh_CN.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_ja.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_de.ts
    RESOURCE_PREFIX "/translations"
)
```

3. Create the new translation file:

```bash
lupdate -recursive src include -ts translations/qcad_ja.ts
```

### Translation Guidelines

- **Keep it concise**: Interface text should be short and clear
- **Consistency**: Use the same translation for the same terms
- **Shortcuts**: Keep the `&` symbol for keyboard shortcuts (e.g., `&Open` → `打开(&O)`)
- **Placeholders**: Preserve format placeholders (e.g., `%1`, `%2`)
- **HTML tags**: Preserve HTML tag structure

### Technical Details

- Translation files are embedded as Qt resources with prefix `/translations`
- The application automatically loads translations based on system locale
- Fallback to English if translation is not available
- Translation loading is handled in `mainWindow.cpp` main function

### Troubleshooting

**Translations not showing:**
1. Verify the .qm file was generated in the build directory
2. Check system locale: `echo $LANG`
3. Enable debug output to see which translation file is loaded
4. Ensure translation strings are marked with `tr()` in source code

**lupdate not found:**
```bash
# Install Qt Linguist Tools
sudo dnf install qt6-linguist  # Fedora/RHEL
sudo apt install qt6-l10n-tools  # Ubuntu/Debian
```

**Translation file is empty after lupdate:**
- Verify source files contain `tr()` calls
- Check lupdate command includes correct source directories
- Ensure Qt MOC is processing the files correctly

### Resources

- [Qt Linguist Manual](https://doc.qt.io/qt-6/qtlinguist-index.html)
- [Qt Internationalization](https://doc.qt.io/qt-6/internationalization.html)
- [Qt Translation Tutorial](https://doc.qt.io/qt-6/linguist-translators.html)