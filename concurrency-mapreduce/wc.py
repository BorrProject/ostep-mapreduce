#!/usr/bin/env python3

import sys
import re
from collections import defaultdict

if len(sys.argv) < 2:
    sys.exit(0)

counts = defaultdict(int)

for filename in sys.argv[1:]:
    try:
        with open(filename, "r") as f:
            for line in f:
                # Match sequences of non-whitespace characters
                for word in re.findall(r"\S+", line):
                    counts[word] += 1
    except OSError as e:
        print(f"error: cannot open {filename}", file=sys.stderr)
        sys.exit(1)

for word in sorted(counts):
    print(f"{word} {counts[word]}")

