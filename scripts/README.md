# QCAD Scripts / QCAD 脚本工具

Scripts collection for building, translating, and managing QCAD project.
QCAD 项目的构建、翻译和管理脚本集合。

---

## 📋 Scripts Overview / 脚本概览

### 🔨 Build Scripts / 构建脚本

#### `build_debug.sh`
Build QCAD in Debug mode with full debug symbols.
调试模式构建，包含完整调试符号。

```bash
./scripts/build_debug.sh              # Standard build
./scripts/build_debug.sh --clean      # Clean rebuild
./scripts/build_debug.sh --verbose    # Verbose output
```

#### `build_release.sh`
Build QCAD in Release mode with optimizations.
发布模式构建，完全优化。

```bash
./scripts/build_release.sh --clean    # Clean release build
```

---

### 🎨 Resource Management / 资源管理

#### `auto_qrc.sh`
Automatically generate Qt resource (.qrc) files from icons directories.
自动从图标目录生成 Qt 资源文件。

```bash
./scripts/auto_qrc.sh                 # Generate all .qrc files
./scripts/auto_qrc.sh --dry-run       # Preview without changes
./scripts/auto_qrc.sh --clean         # Clean and regenerate
```

**What it does:**
- Scans `resources/icons/` subdirectories
- Generates `.qrc` files (draw.qrc, file.qrc, modify.qrc, etc.)
- Automatically includes all PNG/SVG/ICO files

---

### 🌐 Translation Scripts / 翻译脚本

#### `update_translations.sh`
Extract translatable strings from source code to .ts files.
从源代码提取可翻译字符串到 .ts 文件。

```bash
./scripts/update_translations.sh      # Update all .ts files
```

#### `auto_translate.sh` (Bash)
Automatically translate .ts files using translate-shell.
使用 translate-shell 自动翻译 .ts 文件。

```bash
./scripts/auto_translate.sh --dry-run --verbose
```

#### `auto_translate.py` (Python) ⭐ Recommended
Advanced auto-translation with multiple engines and better XML handling.
高级自动翻译，支持多引擎和更好的 XML 处理。

```bash
./scripts/auto_translate.py --dry-run              # Preview
./scripts/auto_translate.py --verbose              # Translate with details
./scripts/auto_translate.py --engine google        # Use Google Translate
./scripts/auto_translate.py --target ja            # Translate to Japanese
```

**Features:**
- Supports translate-shell and Google Translate API
- Preserves finished translations
- Detailed statistics and progress
- Colored output

---

### 🧪 Testing Scripts / 测试脚本

#### `test_translations.sh`
Test QCAD with different translations.
测试不同语言的翻译。

```bash
./scripts/test_translations.sh        # Interactive mode
./scripts/test_translations.sh zh     # Test Chinese
./scripts/test_translations.sh en     # Test English
```

#### `test_language.sh`
Launch QCAD with specific language locale.
使用特定语言环境启动 QCAD。

```bash
./scripts/test_language.sh            # Interactive selection
./scripts/test_language.sh zh-cn      # Simplified Chinese
./scripts/test_language.sh zh-tw      # Traditional Chinese
./scripts/test_language.sh en         # English
```

---

## 🚀 Quick Start / 快速开始

### Complete Workflow / 完整工作流程

```bash
# 1. Add new icons
cp my_icon.png resources/icons/draw/

# 2. Generate resource files
./scripts/auto_qrc.sh

# 3. Update translations
./scripts/update_translations.sh

# 4. Auto-translate (optional)
./scripts/auto_translate.py --dry-run
./scripts/auto_translate.py

# 5. Build
./scripts/build_debug.sh --clean

# 6. Test
./scripts/test_language.sh zh-cn
```

---

## 📊 Common Tasks / 常见任务

### Adding New Features / 添加新功能

```bash
# 1. Create source file
touch src/qcad/mainWindow/newFeature.cpp

# 2. Add icons
cp icons/*.png resources/icons/draw/
./scripts/auto_qrc.sh

# 3. Build
./scripts/build_debug.sh --clean
```

### Managing Translations / 管理翻译

```bash
# Extract new strings
./scripts/update_translations.sh

# Auto-translate
./scripts/auto_translate.py --verbose

# Manual review
linguist translations/qcad_zh_CN.ts

# Test
./scripts/test_language.sh zh-cn
```

### Building for Release / 发布构建

```bash
# Release build
./scripts/build_release.sh --clean

# Test
./bin/release/qcad
```

---

## 🔧 Requirements / 依赖要求

### Required / 必需
- CMake 3.19+
- Ninja build system
- Qt 6.7+
- C++17 compiler

### Optional / 可选
- `translate-shell` (for auto-translation)
  ```bash
  sudo dnf install translate-shell     # Fedora/RHEL
  sudo apt install translate-shell     # Ubuntu/Debian
  ```
- `linguist` (Qt Linguist for manual translation editing)
- Python 3.6+ (for auto_translate.py)

---

## 📖 Script Details / 脚本详情

### Build Scripts Options / 构建脚本选项

```bash
-c, --clean      Clean build directory before building
-v, --verbose    Show detailed compilation commands
-h, --help       Show help message
```

### auto_qrc.sh Options

```bash
-d, --dry-run    Preview without generating files
-c, --clean      Remove existing .qrc files first
-v, --verbose    Show detailed processing
-h, --help       Show help message
```

### auto_translate.py Options

```bash
--ts-file PATH           Specify .ts file path
-d, --dry-run           Preview translations
-f, --force             Re-translate all entries
-s, --source LANG       Source language (default: en)
-t, --target LANG       Target language (default: zh-CN)
-e, --engine ENGINE     Translation engine: trans, google
-v, --verbose           Show detailed progress
-h, --help              Show help message
```

---

## 🌍 Supported Languages / 支持的语言

Current translations / 当前翻译：
- 🇺🇸 English (en) - Default
- 🇨🇳 简体中文 (zh-CN) - Simplified Chinese
- 🇹🇼 繁體中文 (zh-TW) - Traditional Chinese

Add more languages:
```bash
# Create new translation
lupdate-qt6 -recursive src include -ts translations/qcad_ja.ts

# Auto-translate
./scripts/auto_translate.py --ts-file translations/qcad_ja.ts --target ja

# Update CMakeLists.txt to include new language
```

---

## 📁 Generated Files / 生成的文件

### Resource Files / 资源文件
```
resources/icons/
├── draw.qrc        # Auto-generated by auto_qrc.sh
├── file.qrc
├── modify.qrc
├── view.qrc
└── ...
```

### Translation Files / 翻译文件
```
translations/
├── qcad_zh_CN.ts   # Simplified Chinese (source)
├── qcad_zh_TW.ts   # Traditional Chinese (source)
└── ...

build/src/
├── qcad_zh_CN.qm   # Compiled translation (binary)
├── qcad_zh_TW.qm
└── ...
```

### Build Outputs / 构建输出
```
bin/
├── debug/
│   └── qcad        # Debug build
└── release/
    └── qcad        # Release build

build/
├── compile_commands.json  # For IDE/clangd
└── ...
```

---

## 🐛 Troubleshooting / 故障排除

### Scripts not executable / 脚本无法执行
```bash
chmod +x scripts/*.sh scripts/*.py
```

### Build fails / 构建失败
```bash
./scripts/build_debug.sh --clean --verbose
```

### Translations not working / 翻译不生效
```bash
# Regenerate translations
./scripts/update_translations.sh
./scripts/build_debug.sh --clean

# Check locale
echo $LANG

# Test with explicit locale
LANG=zh_CN.UTF-8 ./bin/debug/qcad
```

### Missing dependencies / 缺少依赖
```bash
# Fedora/RHEL
sudo dnf install cmake ninja-build qt6-qtbase-devel translate-shell

# Ubuntu/Debian
sudo apt install cmake ninja-build qt6-base-dev translate-shell
```

---

## 📚 Related Documentation / 相关文档

- Project root `README.md` - Project overview
- `translations/README.md` - Translation system details
- `TRANSLATIONS_SETUP.md` - Translation configuration
- `CMAKE_STRUCTURE.md` - CMake project structure
- `TRADITIONAL_CHINESE_TRANSLATION.md` - Traditional Chinese translation report

---

## 💡 Tips / 提示

1. **Always use --dry-run first** / 总是先使用 --dry-run
   ```bash
   ./scripts/auto_qrc.sh --dry-run
   ./scripts/auto_translate.py --dry-run
   ```

2. **Clean build when adding files** / 添加文件时清理构建
   ```bash
   ./scripts/build_debug.sh --clean
   ```

3. **Review auto-translations** / 审核自动翻译
   ```bash
   linguist translations/qcad_zh_CN.ts
   ```

4. **Use test scripts** / 使用测试脚本
   ```bash
   ./scripts/test_language.sh
   ```

---

**Last Updated:** 2025-10-17
**QCAD Version:** 0.1.0
**Scripts Version:** 1.0
