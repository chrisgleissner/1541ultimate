"""Builds the Ecru website into a folder: the hand-written home page, plus one page
per guide in .github/docs, so each guide is written once and reads the same on
GitHub and on the site.

usage: python3 build.py <output-folder>
needs markdown-it-py and mdit-py-plugins, which follow CommonMark like GitHub does
"""
import html
import pathlib
import re
import shutil
import sys

from markdown_it import MarkdownIt
from mdit_py_plugins.anchors import anchors_plugin

SITE = pathlib.Path(__file__).resolve().parent
GITHUB = SITE.parent
OUT = pathlib.Path(sys.argv[1]).resolve()

PAGE = """<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>{title} · Ecru</title>
  <meta name="description" content="{description}">
  <meta name="color-scheme" content="dark light">
  <meta name="theme-color" content="#14120F">
  <meta property="og:title" content="{title} · Ecru">
  <meta property="og:description" content="{description}">
  <meta property="og:image" content="https://chrisgleissner.github.io/ecru/assets/ecru-social.png">
  <link rel="icon" href="assets/ecru-mark.svg" type="image/svg+xml">
  <link rel="stylesheet" href="style.css">
</head>
<body class="guide">
  <nav class="topnav">
    <a class="home" href="./"><img src="assets/ecru-mark.svg" alt="" width="28" height="28"> ecru</a>
    <span><a href="firmware.html">Firmware choices</a> · <a href="recovery.html">Recovery guide</a></span>
  </nav>
  <main>
{body}
  </main>
  <footer>
    <img src="assets/ecru-mark.svg" alt="" width="40" height="40">
    <p><a href="./">Ecru home</a> ·
      <a href="https://github.com/chrisgleissner/ecru/releases/latest">Latest build</a> ·
      <a href="https://github.com/chrisgleissner/ecru/blob/ecru/.github/docs/{name}.md">This page on GitHub</a></p>
    <p class="fine">Ecru is unofficial and comes without warranty; please read
      <a href="./#before-you-install">Before you install</a>. This site sets no cookies, runs no
      scripts and loads nothing from other sites.</p>
  </footer>
</body>
</html>
"""


# GitHub's heading anchors: lower case, punctuation dropped, spaces as hyphens.
MD = (MarkdownIt("commonmark", {"html": True, "typographer": False})
      .enable("table")
      .use(anchors_plugin, min_level=1, max_level=4,
           slug_func=lambda s: re.sub(r"[^\w\- ]", "", s.strip().lower()).replace(" ", "-")))


def guide(path):
    text = path.read_text(encoding="utf-8")
    # Links between guides point at .md files on GitHub and at .html pages here.
    text = re.sub(r"\]\((\w[\w-]*)\.md(#[\w-]+)?\)", r"](\1.html\2)", text)
    text = text.replace("](../README.md", "](./")
    title = re.search(r"^# (.+)$", text, re.M).group(1)
    first = re.search(r"^(?!#|<|\s*$)(.+?)$", text, re.M).group(1)
    body = MD.render(text)
    description = re.sub(r"[*_`\[\]]|\(.*?\)", "", first)
    return PAGE.format(title=html.escape(title), description=html.escape(description, quote=True),
                       body=body, name=path.stem)


if OUT.exists():
    shutil.rmtree(OUT)
shutil.copytree(SITE, OUT, ignore=shutil.ignore_patterns("build.py", "__pycache__"))
shutil.copytree(GITHUB / "assets", OUT / "assets")
for path in sorted((GITHUB / "docs").glob("*.md")):
    (OUT / f"{path.stem}.html").write_text(guide(path), encoding="utf-8")
    images = GITHUB / "docs" / "images"
    if images.is_dir() and not (OUT / "images").exists():
        shutil.copytree(images, OUT / "images")
print(f"site written to {OUT}")
