#!/usr/bin/env python3
"""Checks every relative link and #anchor in the Markdown files (external links are skipped)."""
import glob, os, re, sys

def slug(heading):
    h = re.sub(r'[^\w\- ]', '', heading.strip().lower())
    return h.replace(' ', '-')

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(root)
docs = glob.glob('*.md') + glob.glob('.github/**/*.md', recursive=True)
anchors = {f: {slug(h) for h in re.findall(r'^#+ (.*)$', open(f, encoding='utf-8').read(), re.M)} for f in docs}
bad = []
for f in docs:
    text = open(f, encoding='utf-8').read()
    for target in re.findall(r'\]\(([^)\s]+)\)', text):
        if re.match(r'[a-z]+:', target):
            continue
        path, _, anchor = target.partition('#')
        dest = os.path.normpath(os.path.join(os.path.dirname(f), path)) if path else f
        if path and not os.path.exists(dest):
            bad.append(f'{f}: missing file {target}')
        elif anchor and dest.endswith('.md') and anchor not in anchors.get(dest, set()):
            bad.append(f'{f}: missing anchor {target}')
print('\n'.join(bad) or f'{len(docs)} files, all links ok')
sys.exit(1 if bad else 0)
