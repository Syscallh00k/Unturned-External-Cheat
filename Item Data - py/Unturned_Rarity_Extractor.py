import re

INPUT_FILE = r"E:\The Good Stuff\Current Projects\Unturned\Item Data - py\items.txt"

rarities = set()

with open(INPUT_FILE, "r", encoding="utf-8") as f:
    for line in f:
        match = re.search(r'Rarity:([^},\r\n]+)', line)
        if match:
            rarities.add(match.group(1).strip())

for r in sorted(rarities):
    print(r)

print(f"\nTotal unique rarities: {len(rarities)}")