import re

INPUT_FILE = r"E:\The Good Stuff\Current Projects\Unturned\Item Data - py\items.txt"

types = set()

with open(INPUT_FILE, "r", encoding="utf-8") as f:
    for line in f:
        match = re.search(r'Type:([^},\r\n]+)', line)
        if match:
            types.add(match.group(1).strip())

for t in sorted(types):
    print(t)

print(f"\nTotal unique types: {len(types)}")