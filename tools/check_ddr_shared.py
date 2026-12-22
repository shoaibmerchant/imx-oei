#!/usr/bin/env python3
# SPDX-License-Identifier: BSD-3-Clause
#
# Copyright 2026 Mecha Systems
import re
import sys

PAIR = re.compile(
    r"\{\s*(0[xX][0-9a-fA-F]+|\d+)[uU]?\s*,\s*(0[xX][0-9a-fA-F]+|\d+)[uU]?\s*\}")


def trained_csr(path):
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ",
                  open(path, errors="replace").read(), flags=re.S)
    m = re.search(r"\bddr_ddrphy_trained_csr\s*\[\s*\]\s*=\s*\{", text)
    if m is None:
        return None

    start = m.end() - 1
    depth = 0
    for i in range(start, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return [(int(a, 0), int(b, 0))
                        for a, b in PAIR.findall(text[start + 1:i])]
    raise ValueError("unterminated ddr_ddrphy_trained_csr initializer")


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        return 2

    owner, new = trained_csr(sys.argv[1]), trained_csr(sys.argv[2])
    if owner is None or new is None:
        print("error: ddr_ddrphy_trained_csr missing from one file",
              file=sys.stderr)
        return 1

    if any(v != 0 for _, v in owner + new):
        print("error: ddr_ddrphy_trained_csr holds values, not just "
              "addresses; do not share it", file=sys.stderr)
        return 1

    if sorted(owner) != sorted(new):
        only_owner = set(r for r, _ in owner) - set(r for r, _ in new)
        only_new = set(r for r, _ in new) - set(r for r, _ in owner)
        print(f"error: register sets differ ({len(only_owner)} only in the "
              f"owner, {len(only_new)} only in the new file); this density "
              f"needs its own copy", file=sys.stderr)
        return 1

    order = "same order" if owner == new else "different order"
    print(f"OK: {len(owner)} entries, same set ({order}); this density can "
          f"share the owner's trained_csr")
    return 0


if __name__ == "__main__":
    sys.exit(main())
