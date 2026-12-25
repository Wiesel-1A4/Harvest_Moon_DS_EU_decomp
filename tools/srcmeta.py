"""Per-source-file metadata shared by configure.py and fmatch.py.

A source file may start with a directive selecting another compiler version and/or extra flags:

    // mwcc: 1.2/sp3 -O4,s

(The SDK libraries were prebuilt by Nintendo, possibly with a different compiler than the game.)

Functions are tied to original addresses with a comment on a line above the definition:

    // 0x020af95c
    u8 Npc::AddFriendship(int amount) { ... }
"""
import re
from pathlib import Path

DIRECTIVE = re.compile(r"^\s*//\s*mwcc:\s*(\S+)(.*)$")
ADDR_COMMENT = re.compile(r"^\s*//\s*(?:func_)?(0x)?([0-9a-fA-F]{8})\b")
IF0 = re.compile(r"^\s*#\s*if\s+0\b")
IF_ANY = re.compile(r"^\s*#\s*if(n?def)?\b")
ELSE = re.compile(r"^\s*#\s*(else|elif)\b")
ENDIF = re.compile(r"^\s*#\s*endif\b")


def compiler_override(src: Path):
    """Return (version or None, extra flags str) from a `// mwcc:` directive in the first lines."""
    with open(src, encoding="utf-8", errors="replace") as f:
        for _, line in zip(range(10), f):
            m = DIRECTIVE.match(line)
            if m:
                return m.group(1), m.group(2).strip()
    return None, ""


def address_annotations(src: Path) -> list[tuple[int, int]]:
    """[(line number, address)] for every `// 0xADDRESS` comment line outside `#if 0` blocks
    (drafts kept there are not compiled, so their markers must not count)."""
    out = []
    off = 0  # nesting depth inside an `#if 0` block (0 = live code)
    with open(src, encoding="utf-8", errors="replace") as f:
        for i, line in enumerate(f, 1):
            if off:
                if IF_ANY.match(line):
                    off += 1
                elif ENDIF.match(line) or (off == 1 and ELSE.match(line)):
                    off -= 1
                continue
            if IF0.match(line):
                off = 1
                continue
            m = ADDR_COMMENT.match(line)
            if m:
                out.append((i, int(m.group(2), 16)))
    return out
