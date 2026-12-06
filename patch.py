#!/usr/bin/env python3
"""Apply an experimental round-watch UI to Chromium's actual Android browser."""
import argparse
import difflib
from pathlib import Path
import re

REL = Path('chrome/android/java/src/org/chromium/chrome/browser/ChromeTabbedActivity.java')
MARK = '// BEGIN WRIST_CHROMIUM_V1'
HOOK = 'getWindow().getDecorView().post(this::installWristControls);'

def transform(source, snippet):
    if MARK in source:
        if HOOK not in source:
            raise ValueError('Incomplete existing patch; restore the original first.')
        return source
    entry = list(re.finditer(r'(?m)^    public void onResumeWithNative\(\)\s*\{', source))
    if len(entry) != 1:
        raise ValueError('Expected one onResumeWithNative method; checkout differs.')
    tail = source[entry[0].end():]
    end = re.search(r'(?m)^    \}', tail)
    if not end:
        raise ValueError('Cannot identify onResumeWithNative end.')
    body = tail[:end.start()]
    anchor = '        super.onResumeWithNative();'
    if body.count(anchor) != 1:
        raise ValueError('Expected one superclass call; checkout differs.')
    pos = entry[0].end() + body.index(anchor) + len(anchor)
    result = source[:pos] + '\n        ' + HOOK + source[pos:]
    last = re.search(r'(?m)^\}\s*\Z', result)
    if not last:
        raise ValueError('Cannot identify outer class ending.')
    return result[:last.start()] + '\n' + snippet.rstrip() + '\n' + result[last.start():]

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('src', type=Path)
    parser.add_argument('--dry-run', action='store_true')
    args = parser.parse_args()
    path = args.src / REL
    if not path.is_file(): parser.error(f'File not found: {path}')
    source = path.read_text(encoding='utf-8')
    snippet = Path(__file__).with_name('wear_ui.java.inc').read_text(encoding='utf-8')
    try: patched = transform(source, snippet)
    except ValueError as e: parser.error(str(e))
    if source == patched:
        print('Already patched.'); return
    if args.dry_run:
        print(''.join(difflib.unified_diff(source.splitlines(True), patched.splitlines(True), fromfile=str(path), tofile=str(path))))
    else:
        backup = path.with_suffix('.java.wrist-original')
        if backup.exists(): parser.error(f'Backup already exists: {backup}')
        backup.write_text(source, encoding='utf-8')
        path.write_text(patched, encoding='utf-8')
        print(f'Patched: {path}\nOriginal: {backup}')

if __name__ == '__main__': main()
