#!/usr/bin/env python3

"""
auto_translate.py - Automatically translate Qt .ts files using translate-shell

This script parses Qt translation (.ts) files and automatically translates
unfinished entries using translate-shell or other translation services.

Usage:
    ./scripts/auto_translate.py [options]

Requirements:
    - Python 3.6+
    - translate-shell (trans command) - optional but recommended
    - googletrans (pip install googletrans==4.0.0-rc1) - fallback option

Example:
    ./scripts/auto_translate.py --dry-run
    ./scripts/auto_translate.py --force --verbose
    ./scripts/auto_translate.py --target ja --engine google
"""

import argparse
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path
from typing import Optional, Tuple
import time
import re


# Color codes for terminal output
class Colors:
    RED = "\033[0;31m"
    GREEN = "\033[0;32m"
    YELLOW = "\033[1;33m"
    BLUE = "\033[0;34m"
    CYAN = "\033[0;36m"
    MAGENTA = "\033[0;35m"
    NC = "\033[0m"  # No Color

    @staticmethod
    def colorize(text: str, color: str) -> str:
        return f"{color}{text}{Colors.NC}"


class TranslationStats:
    """Track translation statistics"""

    def __init__(self):
        self.total = 0
        self.translated = 0
        self.skipped = 0
        self.failed = 0
        self.already_finished = 0

    def print_summary(self):
        print("\n" + "=" * 50)
        print("Translation Statistics")
        print("=" * 50)
        print(f"Total entries:          {self.total}")
        print(
            f"Successfully translated: {Colors.colorize(str(self.translated), Colors.GREEN)}"
        )
        print(f"Skipped (finished):     {self.skipped}")
        print(
            f"Failed:                 {Colors.colorize(str(self.failed), Colors.RED)}"
        )
        print(f"Already finished:       {self.already_finished}")

        if self.total > 0:
            finished_total = self.already_finished + self.translated
            percentage = (finished_total * 100) // self.total
            print(f"\nCompletion: {Colors.colorize(f'{percentage}%', Colors.GREEN)}")


class Translator:
    """Handle translation using various backends"""

    def __init__(self, source_lang: str, target_lang: str, engine: str = "trans"):
        self.source_lang = source_lang
        self.target_lang = target_lang
        self.engine = engine
        self.google_translator = None

        if engine == "google":
            self._init_google_translator()

    def _init_google_translator(self):
        """Initialize Google Translate API"""
        try:
            from googletrans import Translator as GoogleTranslator

            self.google_translator = GoogleTranslator()
            print(Colors.colorize("[INFO] Using Google Translate API", Colors.BLUE))
        except ImportError:
            print(
                Colors.colorize(
                    "[WARNING] googletrans not installed, falling back to trans",
                    Colors.YELLOW,
                )
            )
            print("Install with: pip install googletrans==4.0.0-rc1")
            self.engine = "trans"

    def translate(self, text: str) -> Optional[str]:
        """Translate text using the configured engine"""
        if not text or text.strip() == "":
            return None

        if self.engine == "google" and self.google_translator:
            return self._translate_with_google(text)
        else:
            return self._translate_with_trans(text)

    def _translate_with_trans(self, text: str) -> Optional[str]:
        """Translate using translate-shell (trans command)"""
        try:
            # Check if trans is available
            result = subprocess.run(["which", "trans"], capture_output=True, text=True)

            if result.returncode != 0:
                print(Colors.colorize("[ERROR] 'trans' command not found!", Colors.RED))
                print("Install with: sudo dnf install translate-shell")
                return None

            # Run translation
            result = subprocess.run(
                ["trans", "-brief", "-no-warn", f":{self.target_lang}", text],
                capture_output=True,
                text=True,
                timeout=10,
            )

            if result.returncode == 0 and result.stdout.strip():
                translation = result.stdout.strip()
                # Remove any extra whitespace
                translation = re.sub(r"\s+", " ", translation)
                return translation

            # Retry without -brief if it failed
            result = subprocess.run(
                ["trans", f":{self.target_lang}", text],
                capture_output=True,
                text=True,
                timeout=10,
            )

            if result.returncode == 0 and result.stdout.strip():
                # Get first line of output
                translation = result.stdout.strip().split("\n")[0]
                translation = re.sub(r"\s+", " ", translation)
                return translation

            return None

        except subprocess.TimeoutExpired:
            print(
                Colors.colorize(
                    f"[WARNING] Translation timeout for: {text}", Colors.YELLOW
                )
            )
            return None
        except Exception as e:
            print(Colors.colorize(f"[ERROR] Translation failed: {e}", Colors.RED))
            return None

    def _translate_with_google(self, text: str) -> Optional[str]:
        """Translate using Google Translate API"""
        try:
            result = self.google_translator.translate(
                text, src=self.source_lang, dest=self.target_lang.replace("-", "_")
            )
            return result.text
        except Exception as e:
            print(
                Colors.colorize(f"[ERROR] Google translation failed: {e}", Colors.RED)
            )
            return None


class TSFileProcessor:
    """Process Qt .ts translation files"""

    def __init__(
        self,
        ts_file: Path,
        translator: Translator,
        force: bool = False,
        dry_run: bool = False,
        verbose: bool = False,
    ):
        self.ts_file = ts_file
        self.translator = translator
        self.force = force
        self.dry_run = dry_run
        self.verbose = verbose
        self.stats = TranslationStats()

    def process(self) -> bool:
        """Process the translation file"""
        try:
            # Parse XML
            tree = ET.parse(self.ts_file)
            root = tree.getroot()

            # Find all messages
            contexts = root.findall(".//context")

            for context in contexts:
                context_name = context.find("name")
                if context_name is not None:
                    print(
                        f"\n{Colors.colorize(f'Processing context: {context_name.text}', Colors.CYAN)}"
                    )

                messages = context.findall("message")

                for message in messages:
                    self._process_message(message)

            # Save if not dry-run
            if not self.dry_run:
                # Preserve XML declaration and formatting
                tree.write(self.ts_file, encoding="utf-8", xml_declaration=True)
                print(
                    f"\n{Colors.colorize('[SUCCESS] Translation file updated', Colors.GREEN)}"
                )
            else:
                print(
                    f"\n{Colors.colorize('[INFO] Dry-run mode: No files modified', Colors.BLUE)}"
                )

            return True

        except ET.ParseError as e:
            print(Colors.colorize(f"[ERROR] XML parsing error: {e}", Colors.RED))
            return False
        except Exception as e:
            print(Colors.colorize(f"[ERROR] Processing failed: {e}", Colors.RED))
            return False

    def _process_message(self, message: ET.Element):
        """Process a single message element"""
        source_elem = message.find("source")
        translation_elem = message.find("translation")

        if source_elem is None or translation_elem is None:
            return

        source_text = source_elem.text
        if not source_text:
            return

        self.stats.total += 1

        # Check if translation is unfinished
        translation_type = translation_elem.get("type", "")
        translation_text = translation_elem.text or ""

        is_unfinished = translation_type == "unfinished"
        is_empty = translation_text.strip() == ""

        # Determine if we should translate
        should_translate = False

        if self.force:
            should_translate = True
        elif is_unfinished or is_empty:
            should_translate = True
        else:
            self.stats.already_finished += 1
            if self.verbose:
                print(f"  {Colors.colorize('SKIP', Colors.YELLOW)}: {source_text}")
            return

        if not should_translate:
            self.stats.skipped += 1
            return

        # Perform translation
        print(f"  {Colors.colorize('SRC', Colors.BLUE)}: {source_text}")

        translated = self.translator.translate(source_text)

        if translated:
            print(f"  {Colors.colorize('TGT', Colors.GREEN)}: {translated}")

            if not self.dry_run:
                translation_elem.text = translated
                # Remove 'type' attribute to mark as finished
                if "type" in translation_elem.attrib:
                    del translation_elem.attrib["type"]

            self.stats.translated += 1

            # Small delay to avoid rate limiting
            time.sleep(0.5)
        else:
            print(f"  {Colors.colorize('FAIL', Colors.RED)}: Translation failed")
            self.stats.failed += 1


def main():
    parser = argparse.ArgumentParser(
        description="Automatically translate Qt .ts files",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  %(prog)s --dry-run                    # Preview translations
  %(prog)s --force --verbose            # Re-translate all with details
  %(prog)s --target ja                  # Translate to Japanese
  %(prog)s --engine google              # Use Google Translate

Translation engines:
  trans  - translate-shell (default, offline-capable)
  google - Google Translate API (requires googletrans package)
        """,
    )

    parser.add_argument(
        "--ts-file",
        type=Path,
        help="Path to .ts file (default: translations/qcad_zh_CN.ts)",
    )

    parser.add_argument(
        "-d",
        "--dry-run",
        action="store_true",
        help="Preview translations without modifying files",
    )

    parser.add_argument(
        "-f",
        "--force",
        action="store_true",
        help="Re-translate all entries, including finished ones",
    )

    parser.add_argument(
        "-s", "--source", default="en", help="Source language code (default: en)"
    )

    parser.add_argument(
        "-t", "--target", default="zh-CN", help="Target language code (default: zh-CN)"
    )

    parser.add_argument(
        "-e",
        "--engine",
        choices=["trans", "google"],
        default="trans",
        help="Translation engine to use (default: trans)",
    )

    parser.add_argument(
        "-v",
        "--verbose",
        action="store_true",
        help="Show detailed processing information",
    )

    args = parser.parse_args()

    # Determine .ts file path
    if args.ts_file:
        ts_file = args.ts_file
    else:
        script_dir = Path(__file__).parent
        project_root = script_dir.parent
        ts_file = project_root / "translations" / "qcad_zh_CN.ts"

    # Validate file exists
    if not ts_file.exists():
        print(
            Colors.colorize(
                f"[ERROR] Translation file not found: {ts_file}", Colors.RED
            )
        )
        return 1

    # Print header
    print("=" * 50)
    print("Qt Translation Auto-Translator (Python)")
    print("=" * 50)
    print()

    if args.dry_run:
        print(
            Colors.colorize(
                "[INFO] DRY-RUN MODE: No files will be modified", Colors.YELLOW
            )
        )
        print()

    print(f"Translation file: {ts_file}")
    print(f"Source language:  {args.source}")
    print(f"Target language:  {args.target}")
    print(f"Translation engine: {args.engine}")
    print(f"Force re-translate: {args.force}")
    print()

    # Create translator
    translator = Translator(args.source, args.target, args.engine)

    # Create processor
    processor = TSFileProcessor(
        ts_file,
        translator,
        force=args.force,
        dry_run=args.dry_run,
        verbose=args.verbose,
    )

    # Process file
    success = processor.process()

    # Print statistics
    processor.stats.print_summary()

    # Print next steps
    if not args.dry_run and success:
        print("\n" + "=" * 50)
        print("Next steps:")
        print("1. Review translations: linguist " + str(ts_file))
        print("2. Rebuild project: ./scripts/build_debug.sh")
        print("3. Test: LANG=zh_CN.UTF-8 ./bin/debug/qcad")
        print("=" * 50)

    return 0 if success else 1


if __name__ == "__main__":
    sys.exit(main())

